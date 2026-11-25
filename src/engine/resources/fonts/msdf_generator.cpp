#include "msdf_generator.h"

#include <cmath>

#include <msdfgen.h>
#include <msdfgen-ext.h>

#include <engine/utilities/logging.h>

using namespace medusa;


//
MsdfGlyphGenerator::MsdfGlyphGenerator()
{
}


//
MsdfGlyphGenerator::~MsdfGlyphGenerator()
{
    close();
}


//
void MsdfGlyphGenerator::close()
{
    if (_font)
        msdfgen::destroyFont(_font);
    _font = nullptr;

    if (_freetype)
        msdfgen::deinitializeFreetype(_freetype);
    _freetype = nullptr;
}


//
bool MsdfGlyphGenerator::open(std::vector<uint8_t>&& buffer, const GlyphGeneratorSettings& settings)
{
    close();

    _buffer = std::move(buffer);
    _settings = settings;

    _freetype = msdfgen::initializeFreetype();
    if (!_freetype)
    {
        logging::error("MsdfGlyphGenerator: Unable to initialise msdfgen");
        return false;
    }

    // The face reads from the buffer lazily, so the buffer is owned by this generator
    _font = msdfgen::loadFontData(_freetype, _buffer.data(), (int)_buffer.size());
    if (!_font)
    {
        logging::error("MsdfGlyphGenerator: Unable to load font data");
        return false;
    }

    msdfgen::FontMetrics fm;
    msdfgen::getFontMetrics(fm, _font, msdfgen::FONT_SCALING_EM_NORMALIZED);

    _metrics = FontMetrics();
    _metrics.ascender = (float)fm.ascenderY;
    _metrics.descender = (float)fm.descenderY;
    _metrics.lineHeight = (float)fm.lineHeight;
    _metrics.underlineY = (float)fm.underlineY;
    _metrics.underlineThickness = (float)fm.underlineThickness;
    _metrics.distanceRange = _settings.distanceRange / (float)_settings.pixelsPerEm;

    return true;
}


//
bool MsdfGlyphGenerator::generate(uint32_t codepoint, GlyphBitmap& output)
{
    output = GlyphBitmap();
    output.codepoint = codepoint;

    if (!_font)
        return false;

    // Codepoint 0 resolves to glyph index 0 (.notdef), which is used as the fallback glyph
    msdfgen::GlyphIndex glyphIndex;
    if (!msdfgen::getGlyphIndex(glyphIndex, _font, codepoint) && codepoint != 0)
        return false;

    msdfgen::Shape shape;
    double advance = 0.0;
    if (!msdfgen::loadGlyph(shape, _font, glyphIndex, msdfgen::FONT_SCALING_EM_NORMALIZED, &advance))
        return false;

    output.metrics.advance = (float)advance;

    // Whitespace
    if (shape.contours.empty())
        return true;

    shape.normalize();
    msdfgen::edgeColoringByDistance(shape, 3.0);

    const msdfgen::Shape::Bounds bounds = shape.getBounds();

    const double em = (double)_settings.pixelsPerEm;
    const double pad = (double)_settings.padding;

    const uint32_t w = (uint32_t)std::ceil((bounds.r - bounds.l) * em + pad * 2.0);
    const uint32_t h = (uint32_t)std::ceil((bounds.t - bounds.b) * em + pad * 2.0);

    // Shape units are em, map them so the glyph sits `pad` pixels from the bottom-left
    msdfgen::Projection projection(msdfgen::Vector2(em, em), msdfgen::Vector2(pad / em - bounds.l, pad / em - bounds.b));
    msdfgen::Range range(_settings.distanceRange / em);

    msdfgen::Bitmap<float, 4> mtsdf(w, h);
    msdfgen::generateMTSDF(mtsdf, shape, projection, range);

    // msdfgen bitmaps are bottom-up, flip to top-left origin
    output.width = w;
    output.height = h;
    output.pixels.resize((size_t)w * h * 4);

    uint8_t* dst = output.pixels.data();
    for (uint32_t row = 0; row < h; ++row)
    {
        for (uint32_t col = 0; col < w; ++col)
        {
            const float* px = mtsdf(col, h - 1 - row);

            *dst++ = msdfgen::pixelFloatToByte(px[0]);
            *dst++ = msdfgen::pixelFloatToByte(px[1]);
            *dst++ = msdfgen::pixelFloatToByte(px[2]);
            *dst++ = msdfgen::pixelFloatToByte(px[3]);
        }
    }

    // The quad covers the whole image, including padding
    output.metrics.size = glm::vec2((float)(w / em), (float)(h / em));
    output.metrics.bearing = glm::vec2((float)(bounds.l - pad / em), (float)(bounds.b - pad / em + h / em));

    return true;
}
