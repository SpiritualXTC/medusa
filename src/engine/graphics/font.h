#pragma once

#include <medusa/engine_fwd.h>

#include <medusa/graphics/font.h>
#include <medusa/graphics/containers.h>

#include <engine/resources/fonts/font_atlas.h>


namespace medusa
{
    /// <summary>
    /// Per-glyph data uploaded to the "Glyphs" SSBO (std430)
    /// </summary>
    struct GlyphGPU
    {
        glm::vec2 size;         // Quad size (em)
        glm::vec2 bearing;      // Pen -> top-left of quad (em, Y-up)
        glm::vec2 uvMin;        // Top-left UV within the page
        glm::vec2 uvMax;        // Bottom-right UV within the page
        glm::vec2 unitRange;    // Distance field range in UV units of the page (0 for non distance field techniques)
        float advance;          // (em)
        uint32_t page;          // Index into the "Pages" SSBO
    };


    /// <summary>
    /// Vertex per character, expanded into a quad by the geometry shader
    /// </summary>
    struct GlyphVertex
    {
        glm::vec2 position;     // Pen position (screen pixels)
        float scale;            // Pixels per em
        uint32_t glyphIndex;    // Index into the "Glyphs" SSBO
    };


    /// <summary>
    /// Font implementation. Glyph images are stored in a FontAtlas regardless of the technique used to generate them.
    /// </summary>
    class Font : public IFont
    {
    public:
        Font(std::shared_ptr<IContext> context, const std::string& name, FontTechnique technique, const FontMetrics& metrics, uint32_t atlasPageSize = 1024);
        virtual ~Font();

        /// <summary>
        /// Adds a generated glyph to the font, placing its image in the atlas
        /// </summary>
        bool addGlyph(const GlyphBitmap& bitmap);

        /// <summary>
        /// Uploads any atlas changes, along with the glyph and page buffers, to the GPU
        /// </summary>
        bool upload();

        inline const std::string& name() const override { return _name; }
        inline FontTechnique technique() const override { return _technique; }
        inline const FontMetrics& metrics() const override { return _metrics; }

        bool hasGlyph(uint32_t codepoint) const override;
        const GlyphMetrics& glyph(uint32_t codepoint) const override;
        uint32_t glyphIndex(uint32_t codepoint) const override;

        bool dump(const std::string& directory) const override;

        inline std::shared_ptr<MemoryView> getGlyphs() override { return _glyphBuffer; }
        inline std::shared_ptr<MemoryView> getPages() override { return _pageBuffer; }

        bool drawText(const std::string& s, float x, float y, float size) override;

        inline const FontAtlas& atlas() const { return _atlas; }

    private:
        struct Glyph
        {
            GlyphMetrics metrics;
            AtlasRegion region;
            uint32_t index = 0;     // Index into the glyph buffer
        };

        const Glyph& find(uint32_t codepoint) const;

        std::shared_ptr<IContext> _context;

        std::string _name;
        FontTechnique _technique;
        FontMetrics _metrics;

        FontAtlas _atlas;

        // Codepoint -> glyph
        std::unordered_map<uint32_t, Glyph> _glyphs;

        // GPU Data
        std::shared_ptr<GenericArray<GlyphGPU>> _glyphBuffer;
        std::shared_ptr<GenericArray<uint64_t>> _pageBuffer;

        // Vertex Data
        std::shared_ptr<GenericArray<GlyphVertex>> _characters;
        std::shared_ptr<IDescriptor> _descriptor;
    };
}
