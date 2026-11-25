#pragma once

#include <medusa/medusa.h>
#include <medusa/engine_fwd.h>
#include <medusa/graphics_fwd.h>

#include <medusa/graphics/font.h>

#include <engine/resources/asset_manager.h>


namespace medusa
{
    /// <summary>
    /// Data struct to load font info
    /// </summary>
    struct FontInfo
    {
        inline static const std::string type = "fonts";

        std::string name;
        std::string filename;
    };


    /// <summary>
    /// User options controlling how the font is generated
    /// </summary>
    struct FontOptions
    {
        FontTechnique technique = FontTechnique::MSDF;
        uint32_t size = 64;     // Pixels per em of the generated glyphs
    };


    /// <summary>
    /// Registry key suffix: the same font at a different size or technique is a different asset
    /// </summary>
    inline std::string assetKey(const FontOptions& options) { return fmt::format("@{}:{}", options.size, static_cast<int>(options.technique)); }


    /// <summary>
    /// Template specialization for reading font info
    /// </summary>
    /// <param name="assetName"></param>
    /// <param name="info"></param>
    /// <returns></returns>
    template <>
    bool IAssetReader::getInfo(const std::string& assetName, FontInfo& info);


    /// <summary>
    /// Template specialisation for loading fonts
    /// </summary>
    /// <param name="context"></param>
    /// <param name="info"></param>
    /// <param name="options"></param>
    /// <param name="reader"></param>
    /// <returns></returns>
    template <>
    std::shared_ptr<IFont> AssetManager::load(std::shared_ptr<IContext> context, const FontInfo& info, const FontOptions& options, std::shared_ptr<IAssetReader> reader);
}
