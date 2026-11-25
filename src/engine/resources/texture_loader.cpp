#include "texture_loader.h"

#include <SDL_image.h>

#include <medusa/engine/config.h>
#include <medusa/engine/context.h>
#include <medusa/graphics/texture.h>

#include <engine/utilities/logging.h>

using namespace medusa;


//
static SDL_Surface* toRGBA(SDL_Surface* surface)
{
    // SDL_PIXELFORMAT_RGBA32 is always RGBA byte-order regardless of endianness
    if (surface->format->format == SDL_PIXELFORMAT_RGBA32)
        return surface; // Already correct, no conversion needed

    SDL_Surface* converted = SDL_ConvertSurfaceFormat(surface, SDL_PIXELFORMAT_RGBA32, 0);
    if (!converted)
    {
        logging::error(fmt::format("TextureLoader: SDL format conversion failed: {}", SDL_GetError()));
    }

    return converted;
}


//
template <>
bool IAssetReader::getInfo<TextureInfo>(const std::string& assetName, TextureInfo& info)
{
    auto config = getConfig();

    auto& node = config->node(assetName);

    info.filename = node.get<std::string>("filename", "");

    return true;
}


//
template <>
std::shared_ptr<ITexture> AssetManager::load(std::shared_ptr<IContext> context, const TextureInfo& info, const NoAssetOptions& options, std::shared_ptr<IAssetReader> reader)
{
    std::vector<uint8_t> buffer = reader->readBinary(info.filename);

    // Wrap the raw memory buffer as an SDL I/O stream
    SDL_RWops* rw = SDL_RWFromMem((void*)buffer.data(), (int)buffer.size());
    if (!rw)
    {
        SDL_Log("SDL_RWFromMem error: %s", SDL_GetError());
        return nullptr;
    }

    //
    SDL_Surface* raw = IMG_Load_RW(rw, 0);
    if (!raw)
    {
        SDL_Log("IMG_Load_RW error: %s", IMG_GetError());
        return nullptr;
    }

    // Convert to RGBA
    SDL_Surface* rgba = toRGBA(raw);
    if (!rgba)
    {
        SDL_FreeSurface(raw);
        throw MedusaError("Failed to convert image format");
    }

    uint32_t width = static_cast<uint32_t>(rgba->w);
    uint32_t height = static_cast<uint32_t>(rgba->h);

    // Create the texture
    std::shared_ptr<ITexture> texture = context->createTexture(rgba->pixels, width, height, TextureFormat::RGBA8);
    if (!texture)
    {
        logging::error(fmt::format("TextureLoader: IContext::createTexture() failed from RAW binary"));
    }

    // Free the converted surface if it's a separate allocation
    if (rgba != raw)
        SDL_FreeSurface(rgba);

    SDL_FreeSurface(raw);

    return texture;
}
