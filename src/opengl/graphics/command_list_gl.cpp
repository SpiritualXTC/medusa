#include "command_list_gl.h"

#include <medusa/graphics/memory.h>
#include <medusa/graphics/vertex_input.h>

#include <opengl/graphics/graphics_pipeline_gl.h>
#include <opengl/graphics/pipeline_state_stack_gl.h>
#include <opengl/graphics/resource_set_gl.h>
#include <opengl/graphics/shader_gl.h>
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
    // TODO: Item 13, render targets (FBOs)
    for (auto& colour : target.colour)
        if (colour.texture)
            throw MedusaError("Render targets other than the backbuffer are not supported yet");

    if (target.depth && target.depth->texture)
        throw MedusaError("Render targets other than the backbuffer are not supported yet");

    if (target.colour.size() > 1)
        throw MedusaError("The backbuffer has one colour attachment");

    // Scissor is always on inside a pass, so the clear stays inside the render area.
    // The write masks are at their defaults here, restored by endRendering()
    glEnable(GL_SCISSOR_TEST);
    glScissor(area.x, area.y, area.width, area.height);

    GLbitfield mask = 0;

    if (!target.colour.empty() && target.colour[0].load == LoadOp::Clear)
    {
        auto& c = target.colour[0].colour;
        glClearColor(c.r, c.g, c.b, c.a);
        mask |= GL_COLOR_BUFFER_BIT;
    }

    if (target.depth && target.depth->load == LoadOp::Clear)
    {
        glClearDepth(target.depth->depth);
        glClearStencil((GLint)target.depth->stencil);
        mask |= GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT;
    }

    if (mask)
        glClear(mask);

    getCheckError("CommandListGL::beginRendering");
}


//
void CommandListGL::endRendering()
{
    // Store ops are ignored: invalidating the backbuffer would discard the other views.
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
