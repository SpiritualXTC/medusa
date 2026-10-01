#include "font_atlas.h"

#include <cstring>

#include <SDL.h>
#include <SDL_image.h>

#include <medusa/engine/context.h>
#include <medusa/graphics/texture.h>

#include <core/utilities/logging.h>

using namespace medusa;


//
static bool savePNG(const uint8_t* pixels, uint32_t width, uint32_t height, uint32_t pitch, const std::string& filename)
{
    SDL_Surface* surface = SDL_CreateRGBSurfaceWithFormatFrom((void*)pixels, (int)width, (int)height, 32, (int)pitch, SDL_PIXELFORMAT_RGBA32);
    if (!surface)
    {
        logging::error(fmt::format("FontAtlas: Unable to create surface for `{}`: {}", filename, SDL_GetError()));
        return false;
    }

    bool result = IMG_SavePNG(surface, filename.c_str()) == 0;
    if (!result)
        logging::error(fmt::format("FontAtlas: Unable to save `{}`: {}", filename, IMG_GetError()));

    SDL_FreeSurface(surface);

    return result;
}


//
FontAtlas::FontAtlas(uint32_t pageSize, uint32_t spacing)
    : _pageSize(pageSize)
    , _spacing(spacing)
{

}


//
FontAtlas::~FontAtlas()
{

}


//
FontAtlasPage& FontAtlas::addPage()
{
    FontAtlasPage& page = _pages.emplace_back();
    page.size = _pageSize;
    page.pixels.resize((size_t)_pageSize * _pageSize * Channels, 0);

    _cursorX = _spacing;
    _cursorY = _spacing;
    _shelfHeight = 0;

    return page;
}


//
bool FontAtlas::insert(const GlyphBitmap& bitmap, AtlasRegion& region)
{
    region = AtlasRegion();

    // Whitespace etc. take no space in the atlas
    if (bitmap.empty())
        return true;

    if (bitmap.pixels.size() < (size_t)bitmap.width * bitmap.height * Channels)
    {
        logging::error(fmt::format("FontAtlas: Glyph U+{:04X} has insufficient pixel data", bitmap.codepoint));
        return false;
    }

    if (bitmap.width + _spacing * 2 > _pageSize || bitmap.height + _spacing * 2 > _pageSize)
    {
        logging::error(fmt::format("FontAtlas: Glyph U+{:04X} ({}x{}) does not fit within a {}x{} page", bitmap.codepoint, bitmap.width, bitmap.height, _pageSize, _pageSize));
        return false;
    }

    if (_pages.empty())
        addPage();

    // Start a new shelf when the current one is out of horizontal space
    if (_cursorX + bitmap.width + _spacing > _pageSize)
    {
        _cursorX = _spacing;
        _cursorY += _shelfHeight + _spacing;
        _shelfHeight = 0;
    }

    // Start a new page when out of vertical space
    if (_cursorY + bitmap.height + _spacing > _pageSize)
        addPage();

    FontAtlasPage& page = _pages.back();

    region.page = (uint32_t)(_pages.size() - 1);
    region.x = _cursorX;
    region.y = _cursorY;
    region.width = bitmap.width;
    region.height = bitmap.height;

    // Copy row by row into the page
    const size_t srcPitch = (size_t)bitmap.width * Channels;
    const size_t dstPitch = (size_t)_pageSize * Channels;

    for (uint32_t row = 0; row < bitmap.height; ++row)
    {
        const uint8_t* src = bitmap.pixels.data() + row * srcPitch;
        uint8_t* dst = page.pixels.data() + (region.y + row) * dstPitch + (size_t)region.x * Channels;
        std::memcpy(dst, src, srcPitch);
    }

    page.dirty = true;

    _cursorX += bitmap.width + _spacing;
    _shelfHeight = std::max(_shelfHeight, bitmap.height);

    return true;
}


//
bool FontAtlas::upload(std::shared_ptr<IContext> context)
{
    for (auto& page : _pages)
    {
        if (!page.dirty)
            continue;

        if (!page.texture)
        {
            page.texture = context->createTexture();
            if (!page.texture->create(page.pixels.data(), page.size, page.size, TextureFormat::RGBA8))
            {
                logging::error("FontAtlas: Unable to create page texture");
                return false;
            }

            page.texture->setWrapS(TextureWrapMode::ClampToEdge);
            page.texture->setWrapT(TextureWrapMode::ClampToEdge);
            page.texture->setMinFilter(TextureMinFilter::Linear);
            page.texture->setMagFilter(TextureMagFilter::Linear);
        }
        else
        {
            page.texture->update(page.pixels.data(), 0, 0, page.size, page.size);
        }

        page.dirty = false;
    }

    return true;
}


//
bool FontAtlas::savePage(size_t index, const std::string& filename) const
{
    if (index >= _pages.size())
        return false;

    const FontAtlasPage& page = _pages[index];
    return savePNG(page.pixels.data(), page.size, page.size, page.size * Channels, filename);
}


//
bool FontAtlas::saveRegion(const AtlasRegion& region, const std::string& filename) const
{
    if (region.empty() || region.page >= _pages.size())
        return false;

    const FontAtlasPage& page = _pages[region.page];
    const size_t pitch = (size_t)page.size * Channels;
    const uint8_t* origin = page.pixels.data() + region.y * pitch + (size_t)region.x * Channels;

    // The surface references the region directly using the page pitch
    return savePNG(origin, region.width, region.height, (uint32_t)pitch, filename);
}
