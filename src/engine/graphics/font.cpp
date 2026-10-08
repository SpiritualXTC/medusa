#include "font.h"

#include <filesystem>

#include <medusa/engine/context.h>
#include <medusa/graphics/texture.h>
#include <medusa/graphics/descriptor.h>

#include <core/utilities/logging.h>

using namespace medusa;


//
Font::Font(std::shared_ptr<IContext> context, const std::string& name, FontTechnique technique, const FontMetrics& metrics, uint32_t atlasPageSize)
    : _context(context)
    , _name(name)
    , _technique(technique)
    , _metrics(metrics)
    , _atlas(atlasPageSize)
{
    _glyphBuffer = context->createArray<GlyphGPU>(BufferType::ShaderStorage, BufferUsage::StaticDraw);
    _pageBuffer = context->createArray<uint64_t>(BufferType::ShaderStorage, BufferUsage::StaticDraw);

    _characters = std::make_shared<GenericArray<GlyphVertex>>(_context->createMemory(BufferType::Array, BufferUsage::DynamicDraw));

    _descriptor = _context->createDescriptor();

    _descriptor->bind();

    _characters->bind();

    _descriptor->addDescription(types::FloatV2, _characters->stride(), AttributeLocation(0));
    _descriptor->addDescription(types::FloatV1, _characters->stride(), AttributeLocation(1));
    _descriptor->addDescription(types::Int, _characters->stride(), AttributeLocation(2));

    _descriptor->unbind();

    _characters->unbind();
}


//
Font::~Font()
{

}


//
bool Font::addGlyph(const GlyphBitmap& bitmap)
{
    Glyph glyph;
    glyph.metrics = bitmap.metrics;

    if (!_atlas.insert(bitmap, glyph.region))
        return false;

    _glyphs.insert_or_assign(bitmap.codepoint, glyph);

    return true;
}


//
bool Font::upload()
{
    if (!_atlas.upload(_context))
        return false;

    // Page textures
    std::vector<uint64_t> pages;
    pages.reserve(_atlas.pageCount());

    for (size_t i = 0; i < _atlas.pageCount(); ++i)
        pages.push_back(_atlas.page(i).texture->handle());

    _pageBuffer->allocate(pages);

    // Glyphs
    const float pageSize = (float)_atlas.pageSize();

    std::vector<GlyphGPU> glyphs;
    glyphs.reserve(_glyphs.size());

    for (auto& [codepoint, glyph] : _glyphs)
    {
        GlyphGPU gpu = {};
        gpu.advance = glyph.metrics.advance;

        // Glyphs without an image (whitespace) keep a zero size and are skipped by the geometry shader
        if (!glyph.region.empty())
        {
            gpu.size = glyph.metrics.size;
            gpu.bearing = glyph.metrics.bearing;
            gpu.uvMin = glm::vec2(glyph.region.x, glyph.region.y) / pageSize;
            gpu.uvMax = glm::vec2(glyph.region.x + glyph.region.width, glyph.region.y + glyph.region.height) / pageSize;
            gpu.unitRange = _metrics.distanceRange * (gpu.uvMax - gpu.uvMin) / gpu.size;
            gpu.page = glyph.region.page;
        }

        glyph.index = (uint32_t)glyphs.size();
        glyphs.push_back(gpu);
    }

    _glyphBuffer->allocate(glyphs);

    return true;
}


//
bool Font::hasGlyph(uint32_t codepoint) const
{
    return _glyphs.contains(codepoint);
}


//
const Font::Glyph& Font::find(uint32_t codepoint) const
{
    static const Glyph empty;

    // Requested glyph, then .notdef (codepoint 0), then '?'
    for (uint32_t cp : { codepoint, 0u, (uint32_t)'?' })
    {
        auto it = _glyphs.find(cp);
        if (it != _glyphs.end())
            return it->second;
    }

    return empty;
}


//
const GlyphMetrics& Font::glyph(uint32_t codepoint) const
{
    return find(codepoint).metrics;
}


//
uint32_t Font::glyphIndex(uint32_t codepoint) const
{
    return find(codepoint).index;
}


//
bool Font::dump(const std::string& directory) const
{
    namespace fs = std::filesystem;

    const fs::path root = fs::path(directory) / fmt::format("{}_{}", _name, toString(_technique));
    const fs::path glyphDir = root / "glyphs";

    std::error_code ec;
    fs::create_directories(glyphDir, ec);
    if (ec)
    {
        logging::error(fmt::format("Font: Unable to create dump directory `{}`: {}", glyphDir.string(), ec.message()));
        return false;
    }

    bool result = true;

    // Atlas pages
    for (size_t i = 0; i < _atlas.pageCount(); ++i)
        result &= _atlas.savePage(i, (root / fmt::format("atlas_{}.png", i)).string());

    // Individual glyphs, cropped from the atlas
    for (const auto& [codepoint, glyph] : _glyphs)
    {
        if (!glyph.region.empty())
            result &= _atlas.saveRegion(glyph.region, (glyphDir / fmt::format("U+{:04X}.png", codepoint)).string());
    }

    logging::info(fmt::format("Font: Dumped `{}` ({} glyphs, {} atlas pages) to `{}`", _name, _glyphs.size(), _atlas.pageCount(), root.string()));

    return result;
}


//
bool Font::drawText(const std::string& s, float x, float y, float size)
{
    // TODO: This is the naive, string by string renderer ...
    std::vector<GlyphVertex> vertices;
    vertices.reserve(s.size());

    float penX = x;
    float penY = y;

    // TODO: UTF-8 decoding
    for (unsigned char ch : s)
    {
        if (ch == '\n')
        {
            penX = x;
            penY += _metrics.lineHeight * size;
            continue;
        }

        const Glyph& glyph = find(ch);

        if (!glyph.region.empty())
            vertices.push_back({ glm::vec2(penX, penY), size, glyph.index });

        penX += glyph.metrics.advance * size;
    }

    if (vertices.empty())
        return true;

    _characters->allocate(vertices);

    _descriptor->bind();

    _descriptor->render(PrimitiveType::Points, (uint32_t)vertices.size(), 0, 1);

    _descriptor->unbind();

    return true;
}
