#include "text_buffer.h"

#include <medusa/engine/context.h>
#include <medusa/graphics/font.h>
#include <medusa/graphics/vertex_input.h>
#include <medusa/graphics/containers.h>

using namespace medusa;


//
TextBuffer::TextBuffer(std::shared_ptr<IContext> context, std::shared_ptr<IFont> font)
    : _context(context)
    , _font(font)
{
    if (!_font)
        throw MedusaError("Invalid Font");

    _texts = context->createArray<TextGPU>(BufferType::ShaderStorage, BufferUsage::DynamicDraw);
    _characters = context->createArray<CharacterGPU>(BufferType::ShaderStorage, BufferUsage::DynamicDraw);
}


//
TextBuffer::~TextBuffer()
{
}


//
std::shared_ptr<IVertexInput> TextBuffer::createVertexInput()
{
    auto context = _context.lock();

    return context->createVertexInput();
}


//
uint32_t TextBuffer::append(const std::string& s, const glm::mat4& transform, const glm::vec4& colour)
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

    return text;
}


//
bool TextBuffer::reset()
{
    _texts->reset();
    _characters->reset();

    return true;
}


//
bool TextBuffer::sync()
{
    // NOTE: GenericArray::insert() has already synced most of this data; only the last insert is missing from the GPU.
    //  This full sync is redundant for everything else, and should be removed once GenericArray supports deferred syncing.
    _texts->sync();
    _characters->sync();

    return true;
}



//
DynamicText::DynamicText(std::shared_ptr<IContext> context, std::shared_ptr<IFont> font)
    : TextBuffer(context, font)
{
}


//
DynamicText::~DynamicText()
{
}


//
bool DynamicText::drawText(const std::string& s, const glm::mat4& transform, const glm::vec4& colour)
{
    append(s, transform, colour);

    return true;
}


//
bool DynamicText::drawText(const std::string& s, float x, float y, const glm::vec4& colour, float size)
{
    glm::mat4 transform = glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(x, y, 0.0f)), glm::vec3(size, size, 1.0f));

    return drawText(s, transform, colour);
}


//
bool DynamicText::clear()
{
    return reset();
}


//
bool DynamicText::update()
{
    return sync();
}



//
StaticText::StaticText(std::shared_ptr<IContext> context, std::shared_ptr<IFont> font)
    : TextBuffer(context, font)
{
}


//
StaticText::~StaticText()
{
}


//
size_t StaticText::addText(const std::string& s, const glm::mat4& transform, const glm::vec4& colour)
{
    size_t id = _nextId++;

    _entries.insert({
        id, { s, transform, colour }
    });
    _dirty = true;

    return id;
}


//
size_t StaticText::addText(const std::string& s, float x, float y, const glm::vec4& colour, float size)
{
    glm::mat4 transform = glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(x, y, 0.0f)), glm::vec3(size, size, 1.0f));

    return addText(s, transform, colour);
}


//
bool StaticText::removeText(size_t id)
{
    if (_entries.erase(id) == 0)
        return false;

    _dirty = true;

    return true;
}


//
bool StaticText::update()
{
    if (!_dirty)
        return true;

    // Rebuild everything, keeping the text indices dense
    reset();

    for (auto& [id, entry] : _entries)
        append(entry.text, entry.transform, entry.colour);

    sync();

    _dirty = false;

    return true;
}
