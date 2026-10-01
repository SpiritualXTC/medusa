#include "glyph_generator.h"

#include <engine/resources/fonts/bitmap_generator.h>
#include <engine/resources/fonts/msdf_generator.h>

using namespace medusa;


//
std::unique_ptr<IGlyphGenerator> IGlyphGenerator::create(FontTechnique technique)
{
    switch (technique)
    {
    case FontTechnique::Bitmap:
        return std::make_unique<BitmapGlyphGenerator>();
    case FontTechnique::MSDF:
        return std::make_unique<MsdfGlyphGenerator>();
    }

    return nullptr;
}
