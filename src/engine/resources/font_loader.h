#pragma once

#include <medusa/medusa.h>
#include <medusa/engine_fwd.h>
#include <medusa/graphics_fwd.h>

#include <engine/resources/asset_manager.h>


namespace medusa
{
    /// <summary>
    /// Data struct to load model info
    /// </summary>
    struct FontInfo
    {
        inline static const std::string type = "fonts";

        std::string filename;
    };


    /// <summary>
    /// Template specialization for reading model info
    /// </summary>
    /// <param name="assetName"></param>
    /// <param name="info"></param>
    /// <returns></returns>
    template<>
    bool IAssetReader::getInfo(const std::string& assetName, FontInfo& info);


    /// <summary>
    /// Template specialisation for loading models
    /// </summary>
    /// <param name="context"></param>
    /// <param name="info"></param>
    /// <param name="reader"></param>
    /// <returns></returns>
    template<>
    std::shared_ptr<IFont> AssetManager::load(std::shared_ptr<IContext> context, const FontInfo& info, std::shared_ptr<IAssetReader> reader);
}
