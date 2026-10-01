#pragma once

#include <medusa/engine_fwd.h>

#include <medusa/graphics/font.h>

#include <engine/resources/fonts/font_atlas.h>


namespace medusa
{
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
        /// Uploads any atlas changes to the GPU
        /// </summary>
        bool upload();

        inline const std::string& name() const override { return _name; }
        inline FontTechnique technique() const override { return _technique; }
        inline const FontMetrics& metrics() const override { return _metrics; }

        bool hasGlyph(uint32_t codepoint) const override;
        const GlyphMetrics& glyph(uint32_t codepoint) const override;

        bool dump(const std::string& directory) const override;

        bool drawText(const std::string& s, float x, float y, float size) override;

        inline const FontAtlas& atlas() const { return _atlas; }

    private:
        struct Glyph
        {
            GlyphMetrics metrics;
            AtlasRegion region;
        };

        const Glyph& find(uint32_t codepoint) const;

        std::shared_ptr<IContext> _context;

        std::string _name;
        FontTechnique _technique;
        FontMetrics _metrics;

        FontAtlas _atlas;

        // Codepoint -> glyph
        std::unordered_map<uint32_t, Glyph> _glyphs;
    };
}
