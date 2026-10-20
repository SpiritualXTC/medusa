#include "text_pass.h"
#include "text_buffer.h"

#include <medusa/graphics/font.h>
#include <medusa/graphics/shader.h>
#include <medusa/graphics/vertex_input.h>
#include <medusa/graphics/containers.h>

using namespace medusa;


//
TextPass::TextPass(std::shared_ptr<IShader> shader, std::shared_ptr<TextBuffer> text)
    : Pass(shader)
    , _text(text)
{
    if (!_text)
        throw MedusaError("Invalid Text Buffer");

    auto font = _text->font();

    shader->bindBuffer("Glyphs", font->getGlyphs());
    shader->bindBuffer("Pages", font->getPages());
    shader->bindBuffer("Texts", _text->texts());
    shader->bindBuffer("Characters", _text->characters());

    _vertexInput = _text->createVertexInput();
}


//
TextPass::~TextPass()
{
}


//
bool TextPass::render()
{
    auto characters = _text->characters()->elements();

    if (characters == 0)
        return true;

    auto s = shader();

    s->bind();

    // One call to render them all (6 vertices per character)
    _vertexInput->render(PrimitiveType::Triangles, characters * 6);

    s->unbind();

    return true;
}
