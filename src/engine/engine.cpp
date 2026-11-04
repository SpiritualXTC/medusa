#include "engine.h"

#include <medusa/app.h>
#include <medusa/game/scene.h>
#include <medusa/engine/window.h>
#include <medusa/engine/context.h>

#include <core/utilities/config_yaml.h>
#include <core/utilities/logging.h>

#include <engine/core/platform.h>
#include <engine/resources/asset_cache.h>

#include <engine/events.h>
#include <engine/input/mouse.h>
#include <engine/input/keyboard.h>
#include <engine/utilities/timing.h>


using namespace medusa;


//
Engine::Engine()
{
    logging::info("Launch Application");

    // Config
    _config = ConfigYAML::loadFromFile("../config/medusa.config.yaml");

    // Events
    _events = std::make_shared<Events>();

    // Platform
    // TODO: Better Selector. Load from config, and/or select best
    _platform = std::make_shared<Platform>(PlatformBackend::OpenGL);

    // Timing
    auto timing = std::make_shared<Timing>();
    _timing = timing;

    // Window & Graphics context
    auto [window, context] = _platform->createContext(_config);
    _window = window;
    _context = context;

    // Create Resource Database, and the core cache on top of it
    _assetManager = std::make_shared<AssetManager>(_context);
    _assets = std::make_shared<AssetCache>(_assetManager);

    // Input Devices
    // TODO: Enumerate via Platform
    _keyboard = std::make_shared<Keyboard>();
    _mouse = std::make_shared<Mouse>();

    // Register system event handlers
    _events->registerHandler(_window);

    // Register input event handlers
    _events->registerHandler(_keyboard);
    _events->registerHandler(_mouse);


    // Register Window Events
    _window->onClose.connect([this](CloseEvent&) { this->quit(); });

    // The context resizes first, so views see the updated backbuffer
    _window->onResize.connect([this](ResizeEvent& e) { _context->resize(e.width, e.height); }, boost::signals2::at_front);

    // Register timing events [temp]
    // TODO: Replace with ITiming subscribe/unsubscribe once the interface exposes it
    timing->onSecond.connect([](int fps) { logging::debug("FPS: {0}", fps); });
}


//
Engine::~Engine()
{
    logging::info("Quit Application");
}


//
bool Engine::registerDirectory(const std::string& path)
{
    assert(_assetManager != nullptr);
    return _assetManager->registerDirectory(path);
}


//
void Engine::run(std::shared_ptr<IApplication> application)
{
    _application = application;

    this->_running = true;
    while (this->_running)
    {
        if (_events->poll() == false)
            break;

        // Update the timing
        static_cast<Timing*>(_timing.get())->update();

        // Begin the frame
        auto commands = _context->next();

        // Update the application :: This is NOT how it's supposed to look
        _application->update();
        _application->render();

        for (auto& scene : _scenes)
        {
            scene->update((float)_timing->frametime());
        }


        for (auto& scene : _scenes)
        {
            scene->render(commands);
        }


        _context->present();
    }
}

void Engine::quit()
{
    logging::info("event quitting");
    this->_running = false;
}



bool Engine::addScene(std::shared_ptr<IScene> scene)
{
    _scenes.push_back(scene);
    return true;
}

bool Engine::removeScene(std::shared_ptr<IScene> scene)
{
    auto it = std::find(_scenes.begin(), _scenes.end(), scene);

    if (it == _scenes.end())
        return false;

    _scenes.erase(it);

    return true;
}
