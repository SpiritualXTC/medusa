#pragma once

#include <fmt/format.h>

#include <medusa/engine_fwd.h>

#include <medusa/engine/assets.h>

namespace medusa
{
    class IAssetLocation : public IAssetReader
    {
    public:
        IAssetLocation() {}
        virtual ~IAssetLocation() {}

        std::shared_ptr<IConfig> getConfig() override { return _config; }

        bool findAssets(std::list<std::string>& assets) override;

    private:
        std::shared_ptr<IConfig> _config;
    };



    /// <summary>
    /// Default options for assets that take no user options when loading
    /// </summary>
    struct NoAssetOptions
    {
    };


    /// <summary>
    /// Registry key suffix for load options. Assets without options are keyed by name alone
    /// </summary>
    inline std::string assetKey(const NoAssetOptions&) { return ""; }



    class AssetManager : public IAssets
    {
    public:
        AssetManager(std::shared_ptr<IContext> context);
        virtual ~AssetManager();


        /// <summary>
        /// Register a directory as a location of assets
        /// </summary>
        /// <param name="path"></param>
        /// <returns></returns>
        bool registerDirectory(const std::string& path);


        /// <summary>
        /// Register a packaged file as a location of assets
        /// </summary>
        /// <param name="path"></param>
        /// <returns></returns>
        bool registerData(const std::string& path);


        /// <summary>
        /// Generic register
        /// </summary>
        /// <param name="reader"></param>
        /// <returns></returns>
        bool registerReader(std::shared_ptr<IAssetReader> reader);


        /// <summary>
        /// Loads a Shader by it's registered name
        /// </summary>
        /// <param name="name"></param>
        /// <returns></returns>
        std::shared_ptr<IShader> loadShader(const std::string& name) override;


        /// <summary>
        /// Loads a Texture by it's registered name
        /// </summary>
        /// <param name="name"></param>
        /// <returns></returns>
        std::shared_ptr<ITexture> loadTexture(const std::string& name) override;


        /// <summary>
        /// Loads a Model by it's registered name
        /// </summary>
        std::shared_ptr<IModel> loadModel(const std::string& name) override;


        /// <summary>
        /// Loads a Font by it's registered name
        /// </summary>
        std::shared_ptr<IFont> loadFont(const std::string& name, uint32_t size = 64, FontTechnique technique = FontTechnique::MSDF) override;

    private:
        std::weak_ptr<IContext> _context;

        std::shared_ptr<IContext> getContext() { return _context.lock(); }
        std::shared_ptr<IAssetReader> getReader(const std::string& name);

        std::vector<std::shared_ptr<IAssetReader>> _locations;
        std::unordered_map<std::string, std::weak_ptr<IAssetReader>> _assets;

        // Everything loaded that is still alive somewhere. The manager never keeps an asset alive itself
        std::unordered_map<std::string, std::weak_ptr<void>> _loaded;


        template <typename ASSET, typename INFO, typename OPTIONS = NoAssetOptions>
        std::shared_ptr<ASSET> loadAsset(const std::string& name, const OPTIONS& options = OPTIONS())
        {
            // TODO: The textures part also needs to be abstract
            std::string assetName = fmt::format("resources.{}.{}", INFO::type, name);

            // Get the location from the asset map
            std::shared_ptr<IAssetReader> reader = getReader(assetName);
            if (!reader)
                return nullptr;

            return loadAssetFrom<ASSET, INFO, OPTIONS>(reader, name, options);
        }


        // Load from a specific location. Assets referenced by another asset resolve in the location it came from
        template <typename ASSET, typename INFO, typename OPTIONS = NoAssetOptions>
        std::shared_ptr<ASSET> loadAssetFrom(std::shared_ptr<IAssetReader> reader, const std::string& name, const OPTIONS& options = OPTIONS())
        {
            std::string assetName = fmt::format("resources.{}.{}", INFO::type, name);
            std::string key = fmt::format("{}|{}{}", reader->filepath(), assetName, assetKey(options));

            // Already loaded, and still alive
            auto it = _loaded.find(key);
            if (it != _loaded.end())
            {
                if (auto existing = it->second.lock())
                    return std::static_pointer_cast<ASSET>(existing);
            }

            // Extract info from config
            INFO info = INFO();
            if (!reader->getInfo<INFO>(assetName, info))
                return nullptr;

            // Pass to specialisation loader
            std::shared_ptr<ASSET> asset = load<ASSET, INFO, OPTIONS>(getContext(), info, options, reader);

            if (asset)
                _loaded[key] = asset;

            return asset;
        }


        template <typename ASSET, typename INFO, typename OPTIONS = NoAssetOptions>
        std::shared_ptr<ASSET> load(std::shared_ptr<IContext> context, const INFO& info, const OPTIONS& options, std::shared_ptr<IAssetReader> reader)
        {
            return nullptr;
        }
    };
}
