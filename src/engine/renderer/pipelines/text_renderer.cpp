#include "text_renderer.h"
#include "text_buffer.h"

#include <medusa/engine/context.h>
#include <medusa/graphics/binding.h>
#include <medusa/graphics/command_list.h>
#include <medusa/graphics/font.h>
#include <medusa/graphics/graphics_pipeline.h>
#include <medusa/graphics/resource_set.h>
#include <medusa/graphics/shader.h>
#include <medusa/graphics/vertex_input.h>
#include <medusa/graphics/containers.h>

using namespace medusa;


//
// Alpha blended over the scene, without depth testing
static PipelineState textState()
{
    PipelineState state;

    state.enable(Capability::Blend);
    state.blendFunc(BlendFunction::SourceAlpha, BlendFunction::OneMinusSourceAlpha);

    return state;
}


//
TextRenderer::TextRenderer(std::shared_ptr<IContext> context, std::shared_ptr<IShader> shader, std::shared_ptr<TextBuffer> text)
    : Renderer(context, shader, textState())
    , _text(text)
{
    if (!_text)
        throw MedusaError("Invalid Text Buffer");

    auto font = _text->font();

    _resourceSet = context->createResourceSet();
    _resourceSet->setBuffer(binding::Glyphs, ShaderStage::Vertex, font->getGlyphs()->memory());
    _resourceSet->setBuffer(binding::Texts, ShaderStage::Vertex, _text->texts()->memory());
    _resourceSet->setBuffer(binding::Characters, ShaderStage::Vertex, _text->characters()->memory());

    _vertexInput = _text->createVertexInput();

    setVertexInput(_vertexInput, PrimitiveType::Triangles);
}


//
TextRenderer::~TextRenderer()
{
}


//
bool TextRenderer::render(const std::shared_ptr<ICommandList>& commands, const ViewContext& view)
{
    auto characters = _text->characters()->elements();

    if (characters == 0)
        return true;

    commands->bindPipeline(pipeline());

    commands->bindResourceSet(_resourceSet);

    // One call to render them all (6 vertices per character)
    commands->draw((uint32_t)characters * 6);

    return true;
}
