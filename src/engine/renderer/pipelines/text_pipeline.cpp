#include "text_pipeline.h"

#include <medusa/math.h>
#include <medusa/engine/context.h>
#include <medusa/graphics/font.h>
#include <medusa/graphics/shader.h>
#include <medusa/graphics/descriptor.h>
#include <medusa/graphics/containers.h>
#include <medusa/renderer/pass.h>

using namespace medusa;


//
TextPipeline::TextPipeline(std::shared_ptr<IContext> context, std::shared_ptr<IFont> font, std::shared_ptr<MemoryView> camera, std::shared_ptr<IPass> pass)
    : _font(font)
    , _camera(camera)
{
    if (!_font)
        throw MedusaError("Invalid Font");

    _texts = context->createArray<TextGPU>(BufferType::ShaderStorage, BufferUsage::DynamicDraw);
    _characters = context->createArray<CharacterGPU>(BufferType::ShaderStorage, BufferUsage::DynamicDraw);

    // Attribute-less, characters are read from the SSBO by gl_VertexID
    _descriptor = context->createDescriptor();

    if (!addPass(pass))
        throw MedusaError("Invalid Pass");
}


//
TextPipeline::~TextPipeline()
{

}


//
bool TextPipeline::addPass(std::shared_ptr<IPass> pass)
{
    if (!pass)
        return false;

    auto shader = pass->shader();

    shader->bindBuffer("Camera", _camera);
    shader->bindBuffer("Glyphs", _font->getGlyphs());
    shader->bindBuffer("Pages", _font->getPages());
    shader->bindBuffer("Texts", _texts);
    shader->bindBuffer("Characters", _characters);

    _passes.push_back(pass);

    return true;
}


//
bool TextPipeline::drawText(const std::string& s, const glm::mat4& transform, const glm::vec4& colour)
{
    uint32_t text = (uint32_t)_texts->insert({ transform, colour });

    _layout.clear();

    glm::vec2 pen = { 0.0f, 0.0f };

    // TODO: UTF-8 decoding
    for (unsigned char ch : s)
    {
        if (ch == '\n')
        {
            pen.x = 0.0f;
            pen.y += _font->metrics().lineHeight;
            continue;
        }

        const GlyphMetrics& glyph = _font->glyph(ch);

        if (glyph.size.x > 0.0f && glyph.size.y > 0.0f)
            _layout.push_back({ pen, _font->glyphIndex(ch), text });

        pen.x += glyph.advance;
    }

    if (!_layout.empty())
        _characters->insert(_layout);

    return true;
}


//
bool TextPipeline::drawText(const std::string& s, float x, float y, const glm::vec4& colour, float size)
{
    glm::mat4 transform = glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(x, y, 0.0f)), glm::vec3(size, size, 1.0f));

    return drawText(s, transform, colour);
}


//
bool TextPipeline::render()
{
    if (_characters->elements() == 0)
    {
        _texts->reset();
        _characters->reset();
        return true;
    }

    // NOTE: GenericArray::insert() has already synced most of this data; only the last insert is missing from the GPU.
    //  This full sync is redundant for everything else, and should be removed once GenericArray supports deferred syncing.
    _texts->sync();
    _characters->sync();

    // One call per pass to render them all
    for (auto& pass : _passes)
    {
        auto shader = pass->shader();

        shader->bind();

        _descriptor->render(PrimitiveType::Points, _characters->elements());

        shader->unbind();
    }

    _texts->reset();
    _characters->reset();

    return true;
}
