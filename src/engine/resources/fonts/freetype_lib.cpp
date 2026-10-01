#include "freetype_lib.h"

#include <ft2build.h>
#include FT_FREETYPE_H

#include <core/utilities/logging.h>

using namespace medusa;


/*

*/
FreeTypeLibrary::FreeTypeLibrary()
{
    FT_Error libError = FT_Init_FreeType(&_lib);
    if (libError)
        logging::error("Error initialising FreeType Library");
}


/*

*/
FreeTypeLibrary::~FreeTypeLibrary()
{
    // Cleanup the current face
    if (_face)
        FT_Done_Face(_face);
    _face = nullptr;

    // Cleanup the library
    if (_lib)
        FT_Done_FreeType(_lib);
    _lib = nullptr;
}


/*

*/
FT_Face FreeTypeLibrary::loadFontFace(const std::string& filename)
{
    // Clean existing
    if (_face)
        FT_Done_Face(_face);

    // Load new
    FT_Error error = FT_New_Face(_lib, filename.c_str(), 0, &_face);
    if (error != 0)
        logging::error(fmt::format("Error loading font from file `{}`", filename));

    return _face;
}


/*

*/
FT_Face FreeTypeLibrary::loadFontFace(const std::vector<uint8_t> buffer)
{
    // Clean existing
    if (_face)
        FT_Done_Face(_face);

    // Load new
    FT_Error error = FT_New_Memory_Face(_lib, buffer.data(), buffer.size(), 0, &_face);
    if (error != 0)
        logging::error("Error loading font from buffer");

    return _face;
}
