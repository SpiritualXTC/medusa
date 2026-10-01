#include "font.h"

#include <filesystem>

#include <medusa/engine/context.h>
#include <medusa/graphics/texture.h>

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
    return _atlas.upload(_context);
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
    // TODO: Requires the font to own a shader that samples glyph regions from the atlas pages
    return false;
}
