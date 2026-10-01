#pragma once

#include <medusa/engine_fwd.h>

#include <medusa/graphics/font.h>


namespace medusa
{
    struct GlyphVertex
    {
        glm::vec2 position;
        float scale;
        uint32_t glyphIndex;
    };


    /// <summary>
    ///
    /// </summary>
    class Font : public IFont
    {
    public:
        Font(std::shared_ptr<IContext> context);
        virtual ~Font();

        bool addCharacter(uint16_t charCode, FontGlyph glyph, std::shared_ptr<ITexture> texture); // TODO: Needs to include all the glpyh data

        inline std::shared_ptr<GenericArray<FontGlyph>> getGlyphs() override { return _glyphs; }

        bool drawText(const std::string& s, float x, float y, float size) override;

    private:

        std::shared_ptr<IContext> _context;

        std::vector<std::shared_ptr<ITexture>> _textures;

        // Vertex Data
        std::shared_ptr<GenericArray<GlyphVertex>> _characters;
        std::shared_ptr<medusa::IDescriptor> _descriptor;

        // Glyph data SSBO
        std::shared_ptr<GenericArray<FontGlyph>> _glyphs;

        // Character map. Maps a character to a GlyphIndex
        std::unordered_map<uint16_t, size_t> _charMap;
    };
}
