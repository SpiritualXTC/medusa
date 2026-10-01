#pragma once

#include <engine/resources/fonts/glyph_generator.h>

namespace msdfgen
{
    class FreetypeHandle;
    class FontHandle;
}


namespace medusa
{
    /// <summary>
    /// Generates multi-channel signed distance fields from the glyph outlines using msdfgen.
    /// Output is RGB = MSDF, A = true SDF (MTSDF).
    ///
    /// NOTE: SDL_ttf does not expose glyph outlines, so the outlines are read through msdfgen-ext (FreeType internally).
    /// </summary>
    class MsdfGlyphGenerator : public IGlyphGenerator
    {
    public:
        MsdfGlyphGenerator();
        virtual ~MsdfGlyphGenerator();

        inline FontTechnique technique() const override { return FontTechnique::MSDF; }

        bool open(std::vector<uint8_t>&& buffer, const GlyphGeneratorSettings& settings) override;

        inline const FontMetrics& metrics() const override { return _metrics; }

        bool generate(uint32_t codepoint, GlyphBitmap& output) override;

    private:
        void close();

        std::vector<uint8_t> _buffer;
        GlyphGeneratorSettings _settings;
        FontMetrics _metrics;

        msdfgen::FreetypeHandle* _freetype = nullptr;
        msdfgen::FontHandle* _font = nullptr;
    };
}
