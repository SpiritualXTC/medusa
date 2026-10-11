#pragma once

#include <medusa/medusa.h>
#include <medusa/engine_fwd.h>
#include <medusa/graphics_fwd.h>

#include <medusa/graphics/font.h>


namespace medusa
{
    /// <summary>
    /// Location of a glyph image within the atlas, in pixels (top-left origin)
    /// </summary>
    struct AtlasRegion
    {
        static constexpr uint32_t NoPage = UINT32_MAX;

        uint32_t page = NoPage;     // Atlas page (texture) index
        uint32_t x = 0;
        uint32_t y = 0;
        uint32_t width = 0;
        uint32_t height = 0;

        inline bool empty() const { return page == NoPage || width == 0 || height == 0; }
    };


    /// <summary>
    /// A generated glyph image (RGBA8, top-left origin) ready to be inserted into an atlas.
    /// Produced by a glyph generator, the atlas has no knowledge of how the pixels were made.
    /// </summary>
    struct GlyphBitmap
    {
        uint32_t codepoint = 0;
        GlyphMetrics metrics;

        uint32_t width = 0;
        uint32_t height = 0;
        std::vector<uint8_t> pixels; // width * height * 4

        inline bool empty() const { return width == 0 || height == 0; }
    };


    /// <summary>
    /// A single atlas page. The CPU side copy is retained for dumping and future dynamic glyph insertion.
    /// </summary>
    struct FontAtlasPage
    {
        uint32_t size = 0;
        std::vector<uint8_t> pixels; // size * size * 4
        std::shared_ptr<ITexture> texture;

        bool dirty = false;
    };


    /// <summary>
    /// Packs glyph images into one or more square RGBA8 pages using shelf packing.
    /// A new page is started whenever the current page is full, so there is no hard limit on the glyph count.
    /// </summary>
    class FontAtlas
    {
    public:
        static constexpr uint32_t Channels = 4;

        FontAtlas(uint32_t pageSize = 1024, uint32_t spacing = 1);
        virtual ~FontAtlas();

        /// <summary>
        /// Copies the glyph image into the atlas and returns where it was placed. Empty bitmaps return an empty region.
        /// </summary>
        bool insert(const GlyphBitmap& bitmap, AtlasRegion& region);

        /// <summary>
        /// Creates/updates the textures for any pages that have changed
        /// </summary>
        bool upload(std::shared_ptr<IContext> context);

        inline uint32_t pageSize() const { return _pageSize; }
        inline size_t pageCount() const { return _pages.size(); }
        inline const FontAtlasPage& page(size_t index) const { return _pages[index]; }

        /// <summary>
        /// Writes a page to a PNG file
        /// </summary>
        bool savePage(size_t index, const std::string& filename) const;

        /// <summary>
        /// Writes a single region to a PNG file
        /// </summary>
        bool saveRegion(const AtlasRegion& region, const std::string& filename) const;

    private:
        FontAtlasPage& addPage();

        uint32_t _pageSize = 0;
        uint32_t _spacing = 0;

        std::vector<FontAtlasPage> _pages;

        // Shelf packing cursor (current page only)
        uint32_t _cursorX = 0;
        uint32_t _cursorY = 0;
        uint32_t _shelfHeight = 0;
    };
}
