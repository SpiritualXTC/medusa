#include "font_loader.h"

#include <msdfgen.h>
#include <msdfgen-ext.h>
#include <msdfgen/msdfgen.h>
//#include <freetype/freetype.h>

#include <hb.h>
#include <hb-ft.h>

#include <medusa/engine/config.h>
#include <medusa/engine/context.h>
#include <medusa/graphics/texture.h>

#include <core/utilities/logging.h>

#include <engine/graphics/font.h>
#include <engine/resources/fonts/freetype_lib.h>

using namespace medusa;


//
template<>
bool IAssetReader::getInfo(const std::string& assetName, FontInfo& info)
{
    auto config = getConfig();
    auto& node = config->node(assetName);

    info.filename = node.get<std::string>("filename", "");

    return true;
}

//
template<>
std::shared_ptr<IFont> AssetManager::load(std::shared_ptr<IContext> context, const FontInfo& info, std::shared_ptr<IAssetReader> reader)
{
    using namespace msdfgen;


    msdfgen::FreetypeHandle* ft = msdfgen::initializeFreetype();

    // Load the file from the reader
    std::vector<uint8_t> file = reader->readBinary(info.filename);

    // Load font through msdf
    msdfgen::FontHandle* fontFace = msdfgen::loadFontData(ft, file.data(), file.size());
    if (!fontFace)
    {
        logging::error(fmt::format("Unable to load font: {}", info.filename));
        return nullptr;
    }

    // Create the font
    std::shared_ptr<Font> fontObj = std::make_shared<Font>(context);

    // Get font metrics
    msdfgen::FontMetrics metrics;
    getFontMetrics(metrics, fontFace, msdfgen::FONT_SCALING_EM_NORMALIZED);

    //Line Gap = height - ascender + descender
    //Total Line Spacing = ascender - descender + linegap
    logging::debug(fmt::format("Em Size: {}", metrics.emSize));
    logging::debug(fmt::format("Ascender={}, Descender={}", metrics.ascenderY, metrics.descenderY));
    logging::debug(fmt::format("lineHeight: {}", metrics.lineHeight));
    logging::debug(fmt::format("Underline: {}, {}", metrics.underlineY, metrics.underlineThickness));

    std::vector<char> preload;

    preload.push_back('\0'); // Error
    // Symbols
    for (char ch = 32; ch <= 47; ++ch)
        preload.push_back(ch);
    for (char ch = 58; ch <= 64; ++ch)
        preload.push_back(ch);
    for (char ch = 91; ch <= 96; ++ch)
        preload.push_back(ch);
    for (char ch = 123; ch <= 126; ++ch)
        preload.push_back(ch);

    // A-Z, a-z, 0-9
    for (char ch = 'A'; ch <= 'Z'; ++ch)
        preload.push_back(ch);
    for (char ch = 'a'; ch <= 'z'; ++ch)
        preload.push_back(ch);
    for (char ch = '0'; ch <= '9'; ++ch)
        preload.push_back(ch);


    for (char loading : preload)
    {
        double advance;
        msdfgen::Shape shape;

        if (loadGlyph(shape, fontFace, loading, msdfgen::FONT_SCALING_EM_NORMALIZED, &advance))
        {
            shape.inverseYAxis = true;
            msdfgen::Shape::Bounds bounds = shape.getBounds();

            float horiBearingX = bounds.l; // offset before character starts
            float horiBearingY = bounds.t; // "height" of character above "baseline"
            float width = bounds.r - bounds.l; // ?
            float height = bounds.t - bounds.b; // ?

            logging::debug(fmt::format("Bounds: ({}, {}), ({}, {}). Advance={}", bounds.l, bounds.t, bounds.r, bounds.b, advance));

            shape.normalize();

            edgeColoringByDistance(shape, 3.0);

            int padding = 4;

            int size = 64;
            float range = 0.125f;

            float emSize = size;
            int w = size;
            int h = size;

            msdfgen::Bitmap<float, 4> mtsdf(w, h);

            // Setup the projection for generating the glpyh rendered
            msdfgen::Vector2 scale(emSize, emSize);
            msdfgen::Vector2 translation(padding / emSize - bounds.l, padding / emSize - bounds.b);
            msdfgen::Projection projection(scale, translation);

            generateMTSDF(mtsdf, shape, projection, range);

            // Copy MSDF/SDF to texture data
            std::vector<uint8_t> data(w * h * 4);
            uint32_t channel = 0;
            for (int row = 0; row < h; ++row)
            {
                for (int col = 0; col < w; ++col)
                {
                    const float* mtsdfPixel = mtsdf(col, row);

                    data[channel++] = msdfgen::pixelFloatToByte(mtsdfPixel[0]);
                    data[channel++] = msdfgen::pixelFloatToByte(mtsdfPixel[1]);
                    data[channel++] = msdfgen::pixelFloatToByte(mtsdfPixel[2]);
                    data[channel++] = msdfgen::pixelFloatToByte(mtsdfPixel[3]);
                }
            }

            // Create texture
            std::shared_ptr<ITexture> texture = context->createTexture();
            texture->create(data.data(), w, h, TextureFormat::RGBA8);

            // Add the glyph to the font
            FontGlyph fontGlyph = FontGlyph().setDimensions(bounds.r - bounds.l, bounds.t - bounds.b).setBearing(bounds.l, bounds.t).setAdvance(advance);

            fontObj->addCharacter((uint16_t)loading, fontGlyph, texture);

            // Debugging
            //savePng(msdf, fmt::format("../test/dump/output_msdf_{}.png", loading).c_str());
            //savePng(sdf, fmt::format("../test/dump/output_sdf_{}.png", loading).c_str());
        }
    }

    // Destroy the font
    destroyFont(fontFace);

    return fontObj;
}
