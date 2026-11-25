#include "bitmap_generator.h"

#include <cstring>

#include <SDL.h>
#include <SDL_ttf.h>

#include <engine/utilities/logging.h>

using namespace medusa;


//
BitmapGlyphGenerator::BitmapGlyphGenerator()
{
}


//
BitmapGlyphGenerator::~BitmapGlyphGenerator()
{
    close();
}


//
void BitmapGlyphGenerator::close()
{
    if (_font)
        TTF_CloseFont(_font);
    _font = nullptr;
}


//
bool BitmapGlyphGenerator::open(std::vector<uint8_t>&& buffer, const GlyphGeneratorSettings& settings)
{
    close();

    _buffer = std::move(buffer);
    _settings = settings;

    // The RWops is owned (and freed) by SDL_ttf, the buffer it references is owned by this generator
    SDL_RWops* rw = SDL_RWFromConstMem(_buffer.data(), (int)_buffer.size());
    if (!rw)
    {
        logging::error(fmt::format("BitmapGlyphGenerator: SDL_RWFromConstMem failed: {}", SDL_GetError()));
        return false;
    }

    // At 72 DPI the point size is equal to the pixel size of 1em
    _font = TTF_OpenFontIndexDPIRW(rw, 1, (int)_settings.pixelsPerEm, 0, 72, 72);
    if (!_font)
    {
        logging::error(fmt::format("BitmapGlyphGenerator: Unable to open font: {}", TTF_GetError()));
        return false;
    }

    const float em = (float)_settings.pixelsPerEm;

    _metrics = FontMetrics();
    _metrics.ascender = TTF_FontAscent(_font) / em;
    _metrics.descender = TTF_FontDescent(_font) / em;
    _metrics.lineHeight = TTF_FontLineSkip(_font) / em;

    return true;
}


//
bool BitmapGlyphGenerator::generate(uint32_t codepoint, GlyphBitmap& output)
{
    output = GlyphBitmap();
    output.codepoint = codepoint;

    if (!_font || !TTF_GlyphIsProvided32(_font, codepoint))
        return false;

    int minx, maxx, miny, maxy, advance;
    if (TTF_GlyphMetrics32(_font, codepoint, &minx, &maxx, &miny, &maxy, &advance) != 0)
        return false;

    const float em = (float)_settings.pixelsPerEm;
    const int pad = (int)_settings.padding;

    output.metrics.advance = advance / em;

    // Whitespace
    if (maxx <= minx || maxy <= miny)
        return true;

    SDL_Surface* raw = TTF_RenderGlyph32_Blended(_font, codepoint, SDL_Color{ 255, 255, 255, 255 });
    if (!raw)
    {
        logging::error(fmt::format("BitmapGlyphGenerator: Unable to render U+{:04X}: {}", codepoint, TTF_GetError()));
        return false;
    }

    SDL_Surface* rgba = SDL_ConvertSurfaceFormat(raw, SDL_PIXELFORMAT_RGBA32, 0);
    SDL_FreeSurface(raw);
    if (!rgba)
    {
        logging::error(fmt::format("BitmapGlyphGenerator: Surface conversion failed: {}", SDL_GetError()));
        return false;
    }

    // SDL_ttf renders the glyph into a full line height cell, crop to the inked area
    const uint8_t* pixels = (const uint8_t*)rgba->pixels;
    int left = rgba->w, right = -1, top = rgba->h, bottom = -1;

    for (int y = 0; y < rgba->h; ++y)
    {
        const uint8_t* row = pixels + y * rgba->pitch;
        for (int x = 0; x < rgba->w; ++x)
        {
            if (row[x * 4 + 3] != 0)
            {
                left = std::min(left, x);
                right = std::max(right, x);
                top = std::min(top, y);
                bottom = std::max(bottom, y);
            }
        }
    }

    if (right >= left && bottom >= top)
    {
        const int inkW = right - left + 1;
        const int inkH = bottom - top + 1;

        output.width = (uint32_t)(inkW + pad * 2);
        output.height = (uint32_t)(inkH + pad * 2);
        output.pixels.assign((size_t)output.width * output.height * 4, 0);

        for (int y = 0; y < inkH; ++y)
        {
            const uint8_t* src = pixels + (top + y) * rgba->pitch + left * 4;
            uint8_t* dst = output.pixels.data() + ((size_t)(y + pad) * output.width + pad) * 4;
            std::memcpy(dst, src, (size_t)inkW * 4);
        }

        // The ink box is positioned using the glyph metrics, expanded by the padding
        output.metrics.size = glm::vec2(output.width, output.height) / em;
        output.metrics.bearing = glm::vec2(minx - pad, maxy + pad) / em;
    }

    SDL_FreeSurface(rgba);

    return true;
}
