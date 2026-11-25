#include "command_list_gl.h"

#include <medusa/graphics/memory.h>
#include <medusa/graphics/vertex_input.h>

#include <engine/utilities/logging.h>

#include <opengl/graphics/graphics_pipeline_gl.h>
#include <opengl/graphics/pipeline_state_stack_gl.h>
#include <opengl/graphics/resource_set_gl.h>
#include <opengl/graphics/shader_gl.h>
#include <opengl/graphics/texture_gl.h>
#include <opengl/graphics/vertex_input_gl.h>

using namespace medusa;
using namespace medusa::opengl;


//
CommandListGL::CommandListGL(std::shared_ptr<PipelineStateStackGL> pipelineStateStack)
    : _pipelineStateStack(pipelineStateStack)
{
    if (!_pipelineStateStack)
        throw MedusaError("Invalid Pipeline State Stack");
}


//
CommandListGL::~CommandListGL()
{
}


//
void CommandListGL::beginRendering(const RenderTarget& target, const Rect& area)
{
    bool offscreen = false;

    for (auto& colour : target.colour)
        offscreen |= colour.texture != nullptr;

    if (target.depth && target.depth->texture)
        offscreen = true;

    if (!offscreen && target.colour.size() > 1)
        throw MedusaError("The backbuffer has one colour attachment");

    _target = target;
    _framebuffer = offscreen ? createFramebuffer(target) : 0;

    glBindFramebuffer(GL_FRAMEBUFFER, _framebuffer);

    // Scissor is always on inside a pass, so the clear stays inside the render area.
    // The write masks are at their defaults here, restored by endRendering()
    glEnable(GL_SCISSOR_TEST);
    glScissor(area.x, area.y, area.width, area.height);

    // Cleared per attachment: glClear has only one clear colour
    for (size_t i = 0; i < target.colour.size(); ++i)
    {
        auto& colour = target.colour[i];

        if (colour.load == LoadOp::Clear)
            glClearNamedFramebufferfv(_framebuffer, GL_COLOR, (GLint)i, &colour.colour[0]);
    }

    if (target.depth && target.depth->load == LoadOp::Clear)
    {
        auto& depth = *target.depth;

        // The backbuffer has a stencil buffer (ContextGL::setup)
        bool stencil = depth.texture ? hasStencil(depth.texture->format()) : true;

        if (stencil)
            glClearNamedFramebufferfi(_framebuffer, GL_DEPTH_STENCIL, 0, depth.depth, (GLint)depth.stencil);
        else
            glClearNamedFramebufferfv(_framebuffer, GL_DEPTH, 0, &depth.depth);
    }

    getCheckError("CommandListGL::beginRendering");
}


//
GLHandle CommandListGL::createFramebuffer(const RenderTarget& target)
{
    // Transient: Vulkan (dynamic rendering) and Metal have no framebuffer objects either
    GLHandle framebuffer = 0;
    glCreateFramebuffers(1, &framebuffer);

    std::vector<GLenum> drawBuffers;

    for (size_t i = 0; i < target.colour.size(); ++i)
    {
        auto texture = std::static_pointer_cast<TextureGL>(target.colour[i].texture);

        if (!texture)
            throw MedusaError("A render target can't mix the backbuffer with textures");

        GLenum attachment = GL_COLOR_ATTACHMENT0 + (GLenum)i;

        glNamedFramebufferTexture(framebuffer, attachment, texture->texture(), 0);
        drawBuffers.push_back(attachment);
    }

    if (target.depth)
    {
        auto texture = std::static_pointer_cast<TextureGL>(target.depth->texture);

        if (!texture)
            throw MedusaError("A render target can't mix the backbuffer with textures");

        GLenum attachment = hasStencil(texture->format()) ? GL_DEPTH_STENCIL_ATTACHMENT : GL_DEPTH_ATTACHMENT;

        glNamedFramebufferTexture(framebuffer, attachment, texture->texture(), 0);
    }

    if (drawBuffers.empty())
        glNamedFramebufferDrawBuffer(framebuffer, GL_NONE);
    else
        glNamedFramebufferDrawBuffers(framebuffer, (GLsizei)drawBuffers.size(), drawBuffers.data());

    GLenum status = glCheckNamedFramebufferStatus(framebuffer, GL_FRAMEBUFFER);

    if (status != GL_FRAMEBUFFER_COMPLETE)
    {
        glDeleteFramebuffers(1, &framebuffer);
        throw MedusaError(fmt::format("Incomplete framebuffer: 0x{:x}", status));
    }

    return framebuffer;
}


//
void CommandListGL::endRendering()
{
    if (_framebuffer)
    {

        // Discard what the store ops don't keep. The backbuffer ignores them: invalidating it would discard the other views
        std::vector<GLenum> discard;

        for (size_t i = 0; i < _target.colour.size(); ++i)
            if (_target.colour[i].store == StoreOp::DontCare)
                discard.push_back(GL_COLOR_ATTACHMENT0 + (GLenum)i);

        if (_target.depth && _target.depth->store == StoreOp::DontCare)
            discard.push_back(hasStencil(_target.depth->texture->format()) ? GL_DEPTH_STENCIL_ATTACHMENT : GL_DEPTH_ATTACHMENT);

        if (!discard.empty())
            glInvalidateNamedFramebufferData(_framebuffer, (GLsizei)discard.size(), discard.data());

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glDeleteFramebuffers(1, &_framebuffer);
    }

    _framebuffer = 0;
    _target = RenderTarget();

    // Back to the default state, so the next pass starts (and clears) from it
    _pipelineStateStack->apply(PipelineState());

    glUseProgram(0);
    glBindVertexArray(0);

    glDisable(GL_SCISSOR_TEST);

    _pipeline = nullptr;
}


//
void CommandListGL::setViewport(const Rect& rect)
{
    glViewport(rect.x, rect.y, rect.width, rect.height);
}


//
void CommandListGL::setScissor(const Rect& rect)
{
    glScissor(rect.x, rect.y, rect.width, rect.height);
}


//
void CommandListGL::bindPipeline(const std::shared_ptr<IGraphicsPipeline>& pipeline)
{
    _pipeline = std::static_pointer_cast<GraphicsPipelineGL>(pipeline);

    if (!_pipeline)
        throw MedusaError("Invalid Graphics Pipeline");

    _pipeline->shaderGL()->bind();

    _pipelineStateStack->apply(_pipeline->state());

    glBindVertexArray(_pipeline->vertexInputGL()->vao());
}


//
void CommandListGL::bindResourceSet(const std::shared_ptr<IResourceSet>& resourceSet)
{
    // Valid outside a pass too (compute)
    std::static_pointer_cast<ResourceSetGL>(resourceSet)->bind();
}


//
void CommandListGL::draw(uint32_t vertexCount, uint32_t instanceCount, uint32_t firstVertex, uint32_t firstInstance)
{
    glDrawArraysInstancedBaseInstance(topology(), firstVertex, vertexCount, instanceCount, firstInstance);
}


//
void CommandListGL::drawIndexed(uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex, int32_t baseVertex, uint32_t firstInstance)
{
    const void* offset = (const void*)(uintptr_t)(firstIndex * sizeof(uint32_t));

    glDrawElementsInstancedBaseVertexBaseInstance(topology(), indexCount, GL_UNSIGNED_INT, offset, instanceCount, baseVertex, firstInstance);
}


//
void CommandListGL::drawIndexedIndirect(const std::shared_ptr<IMemory>& buffer, uint32_t drawCount, size_t offset)
{
    GLenum pt = topology();

    buffer->bind();

    glMultiDrawElementsIndirect(pt, GL_UNSIGNED_INT, (const void*)(uintptr_t)offset, drawCount, sizeof(Indirect));

    buffer->unbind();
}


//
GLenum CommandListGL::topology() const
{
    if (!_pipeline)
        throw MedusaError("No graphics pipeline bound");

    return mapEnum(_pipeline->topology());
}
