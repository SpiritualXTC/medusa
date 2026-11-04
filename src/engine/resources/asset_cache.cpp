#include "asset_cache.h"

#include <fmt/format.h>

using namespace medusa;


// Return the cached asset, or load it and keep it. Failed loads are not cached
template <typename ASSET, typename LOAD>
static std::shared_ptr<ASSET> cached(std::unordered_map<std::string, std::shared_ptr<ASSET>>& cache, const std::string& key, LOAD load)
{
    auto it = cache.find(key);
    if (it != cache.end())
        return it->second;

    std::shared_ptr<ASSET> asset = load();

    if (asset)
        cache.insert({ key, asset });

    return asset;
}


//
AssetCache::AssetCache(std::shared_ptr<IAssets> source)
    : _source(source)
{
}


//
AssetCache::~AssetCache()
{
}


//
std::shared_ptr<IShader> AssetCache::loadShader(const std::string& name)
{
    return cached(_shaders, name, [&]() { return _source->loadShader(name); });
}


//
std::shared_ptr<ITexture> AssetCache::loadTexture(const std::string& name)
{
    return cached(_textures, name, [&]() { return _source->loadTexture(name); });
}


//
std::shared_ptr<IModel> AssetCache::loadModel(const std::string& name)
{
    return cached(_models, name, [&]() { return _source->loadModel(name); });
}


//
std::shared_ptr<IFont> AssetCache::loadFont(const std::string& name, uint32_t size, FontTechnique technique)
{
    // The same font at a different size or technique is a different asset
    std::string key = fmt::format("{}@{}:{}", name, size, static_cast<int>(technique));

    return cached(_fonts, key, [&]() { return _source->loadFont(name, size, technique); });
}
