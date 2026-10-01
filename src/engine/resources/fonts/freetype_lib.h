#pragma once

#include <medusa/medusa.h>

#include <freetype/freetype.h>

namespace medusa
{
    class FreeTypeLibrary
    {
    public:

        FreeTypeLibrary();
        virtual ~FreeTypeLibrary();

        inline FT_Library lib() { return _lib; }


        /// <summary>
        /// Loads a font directly from file
        /// </summary>
        /// <param name="filename"></param>
        /// <returns></returns>
        FT_Face loadFontFace(const std::string& filename);


        /// <summary>
        /// Loads a font from buffer
        /// </summary>
        /// <param name="data"></param>
        /// <returns></returns>
        FT_Face loadFontFace(const std::vector<uint8_t> buffer);

    private:
        FT_Library _lib = nullptr;
        FT_Face _face = nullptr;
    };
}
