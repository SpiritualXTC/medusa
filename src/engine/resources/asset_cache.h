#pragma once

#include <medusa/medusa.h>
#include <medusa/engine_fwd.h>
#include <medusa/graphics_fwd.h>

#include <medusa/engine/assets.h>

namespace medusa
{
    /// <summary>
    /// Keeps everything loaded through it alive until the cache is destroyed.
    /// A load either returns the cached asset, or loads it from the source and keeps the result
    /// </summary>
    class AssetCache : public IAssets
    {
    public:
        AssetCache(std::shared_ptr<IAssets> source);
        virtual ~AssetCache();

        std::shared_ptr<IShader> loadShader(const std::string& name) override;
        std::shared_ptr<ITexture> loadTexture(const std::string& name) override;
        std::shared_ptr<IModel> loadModel(const std::string& name) override;
        std::shared_ptr<IFont> loadFont(const std::string& name, uint32_t size = 64, FontTechnique technique = FontTechnique::MSDF) override;

    private:
        std::shared_ptr<IAssets> _source;

        std::unordered_map<std::string, std::shared_ptr<IShader>> _shaders;
        std::unordered_map<std::string, std::shared_ptr<ITexture>> _textures;
        std::unordered_map<std::string, std::shared_ptr<IModel>> _models;
        std::unordered_map<std::string, std::shared_ptr<IFont>> _fonts;
    };
}
