#include "text_renderer.h"
#include "text_buffer.h"

#include <medusa/graphics/font.h>
#include <medusa/graphics/graphics_pipeline.h>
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

    shader->bindBuffer("Glyphs", font->getGlyphs());
    shader->bindBuffer("Texts", _text->texts());
    shader->bindBuffer("Characters", _text->characters());

    _vertexInput = _text->createVertexInput();

    createPipeline(_vertexInput, PrimitiveType::Triangles);
}


//
TextRenderer::~TextRenderer()
{
}


//
bool TextRenderer::render()
{
    auto characters = _text->characters()->elements();

    if (characters == 0)
        return true;

    auto p = pipeline();

    p->bind();

    // One call to render them all (6 vertices per character)
    _vertexInput->render(p->topology(), characters * 6);

    p->unbind();

    return true;
}
