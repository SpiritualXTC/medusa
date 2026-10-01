#pragma once

#include <engine/resources/fonts/glyph_generator.h>

typedef struct _TTF_Font TTF_Font;


namespace medusa
{
    /// <summary>
    /// Rasterises glyphs to a fixed size coverage bitmap using SDL_ttf.
    /// Output is white RGB with coverage in the alpha channel.
    /// </summary>
    class BitmapGlyphGenerator : public IGlyphGenerator
    {
    public:
        BitmapGlyphGenerator();
        virtual ~BitmapGlyphGenerator();

        inline FontTechnique technique() const override { return FontTechnique::Bitmap; }

        bool open(std::vector<uint8_t>&& buffer, const GlyphGeneratorSettings& settings) override;

        inline const FontMetrics& metrics() const override { return _metrics; }

        bool generate(uint32_t codepoint, GlyphBitmap& output) override;

    private:
        void close();

        std::vector<uint8_t> _buffer;
        GlyphGeneratorSettings _settings;
        FontMetrics _metrics;

        TTF_Font* _font = nullptr;
    };
}
