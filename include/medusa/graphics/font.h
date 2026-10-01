#pragma once

#include <medusa/medusa.h>

#include <medusa/graphics_fwd.h>
#include <medusa/containers_fwd.h>


namespace medusa
{
    class FontGlyph
    {
    public:
        FontGlyph() {}
        ~FontGlyph() {}

        FontGlyph& setTexture(uint64_t handle) { _glyphTexture = handle; return *this; }

        FontGlyph& setDimensions(float w, float h) { _dimension.x = w; _dimension.y = h; return *this; }
        FontGlyph& setBearing(float x, float y) { _bearing.x = x; _bearing.y = y; return *this; }
        FontGlyph& setAdvance(float advance) { _advance = advance; return *this; }

        float advance() { return _advance; }

    private:
        glm::vec2 _dimension;
        glm::vec2 _bearing;
        float _advance;

        uint64_t _glyphTexture = -1;
    };


    // TODO: The IFont should be "standalone" it should NOT depend on other classes for rendering or construction.
    // Ergo, an implementation MUST contain all of it's resources internally -- including shaders.


    ///
    class IFont
    {
    public:
        IFont() {}
        virtual ~IFont() {}



        // This should NOT part of the interface
        virtual std::shared_ptr<GenericArray<FontGlyph>> getGlyphs() = 0;


        virtual bool drawText(const std::string& s, float x, float y, float size) = 0;
    };
}
