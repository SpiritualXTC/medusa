#include "shader_loader.h"

#include <medusa/engine/context.h>
#include <medusa/engine/config.h>

#include <core/utilities/logging.h>

using namespace medusa;
using namespace medusa::loaders;


//
template <>
bool IAssetReader::getInfo<ShaderInfo>(const std::string& assetName, ShaderInfo& info)
{
    // Load a new Shader. No References!
    std::unordered_map<ShaderType, std::string> keys{
        { ShaderType::VertexShader,   "vertex"   },
        { ShaderType::FragmentShader, "fragment" },
        { ShaderType::GeometryShader, "geometry" },
    };

    // Retrieve the filenames from the resource reference
    for (auto it = keys.begin(); it != keys.end(); ++it)
    {
        std::string resourceKey = std::format("{}.{}", assetName, it->second);

        std::string s = getConfig()->value<std::string>(resourceKey, "");
        if (s != "")
        {
            // Make the path relative to the data directory
            std::string filepath = "../data/" + s;
            info.paths.insert({ it->first, filepath });
        }
    }

    return true;
}


//
template <>
std::shared_ptr<IShader> AssetManager::load(std::shared_ptr<IContext> context, const ShaderInfo& info, const NoAssetOptions& options, std::shared_ptr<IAssetReader> reader)
{
    auto shader = context->createShader();

    for (const auto& [type, filename] : info.paths)
    {
        std::string contents = reader->readFile(filename);

        shader->attachShaderFromSource(type, contents);
    }

    shader->linkShader();

    return shader;
}


//
std::shared_ptr<IShader> ShaderLoader::loadShader(std::shared_ptr<IContext> context, const std::unordered_map<ShaderType, std::string>& shaderFilenames)
{
    auto shader = context->createShader();

    for (const auto& [type, filename] : shaderFilenames)
    {
        shader->attachShader(type, filename);
    }

    shader->linkShader();

    return shader;
}
