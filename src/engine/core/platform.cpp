#include "platform.h"

#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>

#include <engine/core/window.h>
#include <engine/utilities/logging.h>

using namespace medusa;


#if MEDUSA_OPENGL_SUPPORT == 1
#include <opengl/context_gl.h>
#else
#define MEDUSA_OPENGL_SUPPORT 0
#endif


//
Platform::Platform(PlatformBackend backend)
    : _backend(backend)
{
    // Initialise SDL
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0)
        throw MedusaError("Unable to Initialise SDL");
    logging::info("SDL Initialised");

    // The executable's directory (for a macOS .app bundle, its Contents/Resources/), so paths don't depend on the working directory
    if (char* basePath = SDL_GetBasePath())
    {
        _basePath = basePath;
        SDL_free(basePath);
    }
    else
    {
        throw MedusaError(fmt::format("Unable to get the base path: {}", SDL_GetError()));
    }
    logging::info(fmt::format("Base path: {}", _basePath));

    // Initialise SDL Image
    uint32_t imageFlags = IMG_INIT_PNG | IMG_INIT_JPG;
    uint32_t imageFlagsLoaded = 0;
    if ((imageFlagsLoaded = IMG_Init(imageFlags)) == 0)
        throw MedusaError("Unable to Initialise SDLImage");
    else if (imageFlagsLoaded != imageFlags)
    {
        logging::error(fmt::format("Unable to initialise all Image formats for SDL Image Loader. expected={}, loaded={}", imageFlags, imageFlagsLoaded));
    }

    // Initialise SDL TTF
    if (TTF_Init() != 0)
    {
        std::string err = fmt::format("Unable to Initialise SDL TTF: {}", TTF_GetError());
        logging::error(err);
        throw MedusaError(err);
    }
    logging::info("SDL TTF Initialised");
}


//
Platform::~Platform()
{
    TTF_Quit();
    IMG_Quit();

    // Terminate SDL
    SDL_Quit();
}


//
bool Platform::initialisePrefPath(const std::string& organisation, const std::string& application)
{
    if (char* prefPath = SDL_GetPrefPath(organisation.c_str(), application.c_str()))
    {
        _prefPath = prefPath;
        SDL_free(prefPath);
    }
    else
    {
        logging::error(fmt::format("Unable to get the pref path: {}", SDL_GetError()));
        return false;
    }
    logging::info(fmt::format("Pref path: {}", _prefPath));

    return true;
}


//
std::tuple<std::shared_ptr<IWindow>, std::shared_ptr<IContext>> Platform::createContext(const std::shared_ptr<IConfig>& config)
{
    std::shared_ptr<Window> window = nullptr;
    std::shared_ptr<Context> context = nullptr;

    context = contextFactory();
    if (!context)
        throw MedusaError("No backend available");

    auto sdlFlag = context->setup();

    window = std::make_shared<Window>(config, sdlFlag);

    context->create(config, window);

    return { window, context };
}


//
std::shared_ptr<Context> Platform::contextFactory()
{
#if MEDUSA_OPENGL_SUPPORT == 1
    if (_backend == PlatformBackend::OpenGL)
        return std::make_shared<opengl::ContextGL>();
#endif

    return nullptr;
}
