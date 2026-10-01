#pragma once

#include <medusa/medusa.h>

#include <medusa/graphics/font.h>

#include <engine/resources/fonts/font_atlas.h>


namespace medusa
{
    /// <summary>
    /// Settings shared by all glyph generators
    /// </summary>
    struct GlyphGeneratorSettings
    {
        uint32_t pixelsPerEm = 64;      // Pixel size of 1em in the generated image
        uint32_t padding = 4;           // Pixels of padding around each glyph image
        float distanceRange = 8.0f;     // Distance field range in pixels (distance field techniques only)
    };


    /// <summary>
    /// Produces glyph images for a single technique. The resulting bitmaps are placed in a FontAtlas,
    /// which has no knowledge of the technique used.
    /// </summary>
    class IGlyphGenerator
    {
    public:
        IGlyphGenerator() {}
        virtual ~IGlyphGenerator() {}

        /// <summary>
        /// Technique used by this generator
        /// </summary>
        virtual FontTechnique technique() const = 0;

        /// <summary>
        /// Opens the font from the file contents. The generator takes ownership of the buffer as the font is read lazily.
        /// </summary>
        virtual bool open(std::vector<uint8_t>&& buffer, const GlyphGeneratorSettings& settings) = 0;

        /// <summary>
        /// Font wide metrics (em normalised)
        /// </summary>
        virtual const FontMetrics& metrics() const = 0;

        /// <summary>
        /// Generates the image and metrics for a codepoint. Whitespace produces an empty bitmap.
        /// Returns false if the font does not provide the codepoint.
        /// </summary>
        virtual bool generate(uint32_t codepoint, GlyphBitmap& output) = 0;


        /// <summary>
        /// Factory
        /// </summary>
        static std::unique_ptr<IGlyphGenerator> create(FontTechnique technique);
    };
}
