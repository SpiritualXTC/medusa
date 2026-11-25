#include "font_loader.h"

#include <algorithm>

#include <medusa/engine/config.h>
#include <medusa/engine/context.h>

#include <engine/graphics/font.h>
#include <engine/resources/fonts/glyph_generator.h>
#include <engine/utilities/logging.h>

using namespace medusa;


//
static std::vector<uint32_t> defaultCharset()
{
    std::vector<uint32_t> charset;

    charset.push_back(0); // Fallback (.notdef)

    // Printable ASCII
    for (uint32_t ch = 32; ch <= 126; ++ch)
        charset.push_back(ch);

    return charset;
}


//
template <>
bool IAssetReader::getInfo(const std::string& assetName, FontInfo& info)
{
    auto config = getConfig();
    auto& node = config->node(assetName);

    info.name = assetName.substr(assetName.find_last_of('.') + 1);
    info.filename = node.get<std::string>("filename", "");

    return true;
}


//
template <>
std::shared_ptr<IFont> AssetManager::load(std::shared_ptr<IContext> context, const FontInfo& info, const FontOptions& options, std::shared_ptr<IAssetReader> reader)
{
    std::unique_ptr<IGlyphGenerator> generator = IGlyphGenerator::create(options.technique);
    if (!generator)
        return nullptr;

    GlyphGeneratorSettings settings;
    settings.pixelsPerEm = options.size;
    settings.padding = std::max(1u, options.size / 16);
    settings.distanceRange = settings.padding * 2.0f;

    if (!generator->open(reader->readBinary(info.filename), settings))
    {
        logging::error(fmt::format("Unable to load font: {}", info.filename));
        return nullptr;
    }

    const FontMetrics& metrics = generator->metrics();
    logging::debug(fmt::format("Font `{}` ({}): ascender={}, descender={}, lineHeight={}", info.name, toString(options.technique), metrics.ascender, metrics.descender, metrics.lineHeight));

    // Generate all glyphs up front so they can be packed tallest first
    std::vector<GlyphBitmap> bitmaps;
    for (uint32_t codepoint : defaultCharset())
    {
        GlyphBitmap bitmap;
        if (generator->generate(codepoint, bitmap))
            bitmaps.push_back(std::move(bitmap));
        else
            logging::debug(fmt::format("Font `{}` does not provide U+{:04X}", info.name, codepoint));
    }

    std::stable_sort(bitmaps.begin(), bitmaps.end(), [](const GlyphBitmap& a, const GlyphBitmap& b) { return a.height > b.height; });

    std::shared_ptr<Font> font = std::make_shared<Font>(context, info.name, options.technique, metrics);

    for (const GlyphBitmap& bitmap : bitmaps)
        font->addGlyph(bitmap);

    font->upload();

    return font;
}
