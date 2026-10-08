#pragma once

#include <medusa/medusa.h>

#include <medusa/engine_fwd.h>
#include <medusa/graphics_fwd.h>


namespace medusa
{
    /// <summary>
    /// The method used to generate the glyph images stored in the atlas
    /// </summary>
    enum class FontTechnique
    {
        Bitmap,     // Pre-rasterised coverage (alpha) at a fixed pixel size
        MSDF,       // Multi-channel signed distance field (RGB = MSDF, A = true SDF)
    };


    /// <summary>
    /// Font wide metrics. All values are normalised to the em size (1.0 = 1em), Y-up from the baseline.
    /// </summary>
    struct FontMetrics
    {
        float ascender = 0.0f;              // Distance from the baseline to the top of the tallest glyph
        float descender = 0.0f;             // Distance from the baseline to the bottom of the lowest glyph (typically negative)
        float lineHeight = 0.0f;            // Distance between consecutive baselines
        float underlineY = 0.0f;
        float underlineThickness = 0.0f;

        float distanceRange = 0.0f;         // Width of the distance field around glyph edges, 0 for non distance field techniques
    };


    /// <summary>
    /// Per-glyph layout metrics. All values are normalised to the em size, Y-up from the baseline.
    /// The quad (bearing/size) covers the full glyph image, including any padding baked into it.
    /// </summary>
    struct GlyphMetrics
    {
        glm::vec2 size = { 0.0f, 0.0f };    // Width/height of the glyph quad
        glm::vec2 bearing = { 0.0f, 0.0f }; // Offset from the pen position to the top-left corner of the quad
        float advance = 0.0f;               // Horizontal distance to move the pen after this glyph
    };


    /// <summary>
    /// A font is a set of glyphs, independent of how those glyphs were generated or stored.
    ///
    /// TODO: The IFont should be "standalone" and responsible for its own rendering -- including shaders.
    /// </summary>
    class IFont
    {
    public:
        IFont() {}
        virtual ~IFont() {}

        /// <summary>
        /// Name of the font (asset name)
        /// </summary>
        virtual const std::string& name() const = 0;

        /// <summary>
        /// Method used to generate the glyphs
        /// </summary>
        virtual FontTechnique technique() const = 0;

        /// <summary>
        /// Font wide metrics
        /// </summary>
        virtual const FontMetrics& metrics() const = 0;

        /// <summary>
        /// Determine whether the font contains a glyph for the codepoint
        /// </summary>
        virtual bool hasGlyph(uint32_t codepoint) const = 0;

        /// <summary>
        /// Gets the metrics for the codepoint, or those of the fallback glyph if it is not present
        /// </summary>
        virtual const GlyphMetrics& glyph(uint32_t codepoint) const = 0;

        /// <summary>
        /// Gets the index into the "Glyphs" buffer for the codepoint, or that of the fallback glyph if it is not present
        /// </summary>
        virtual uint32_t glyphIndex(uint32_t codepoint) const = 0;

        /// <summary>
        /// Writes the font's generated images (and each individual glyph) to PNG files within the directory. Debugging only.
        /// </summary>
        virtual bool dump(const std::string& directory) const = 0;

        /// <summary>
        /// GPU buffer of glyph data (bind as "Glyphs"). TODO: Temporary until the font owns its shader.
        /// </summary>
        virtual std::shared_ptr<MemoryView> getGlyphs() = 0;

        /// <summary>
        /// GPU buffer of page texture bindless handles (bind as "Pages"). TODO: Temporary until the font owns its shader.
        /// </summary>
        virtual std::shared_ptr<MemoryView> getPages() = 0;

        /// <summary>
        /// Draws text at (x, y) (baseline of the first line, screen pixels) with `size` pixels per em.
        /// Expects a shader matching technique() to be bound, with the glyph and page buffers bound to it.
        /// </summary>
        virtual bool drawText(const std::string& s, float x, float y, float size) = 0;
    };


    /// <summary>
    /// Readable name of the technique
    /// </summary>
    inline const char* toString(FontTechnique technique)
    {
        switch (technique)
        {
        case FontTechnique::Bitmap: return "bitmap";
        case FontTechnique::MSDF: return "msdf";
        }
        return "unknown";
    }
}
