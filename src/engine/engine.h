#pragma once

#include <medusa/medusa.h>
#include <medusa/engine/engine.h>
#include <medusa/engine_fwd.h>
#include <medusa/game_fwd.h>

#include <engine/resources/asset_manager.h>  // TODO: This shouldn't be here -- need to add some register functions to the assets interface

namespace medusa
{
    // Forward Declarations
    class MedusaConfig;

    class Events;

    class Keyboard;
    class Mouse;

    class Platform;

    /// <summary>
    ///
    /// </summary>
    class Engine : public IEngine
    {
    public:
        Engine();
        virtual ~Engine();

        void run(std::shared_ptr<IApplication> application) override;
        void quit() override;

        const inline std::shared_ptr<IWindow>& window() override { return _window; }
        const inline std::shared_ptr<IContext>& context() override { return _context; }

        const inline std::shared_ptr<ITiming>& timing() override { return _timing; }
        // Core cache: assets loaded here live as long as the engine
        const inline std::shared_ptr<IAssets>& assets() override { return _assets; }

        // Uncached loads. Scene caches load through this, so level assets don't stay in the core cache
        const inline std::shared_ptr<AssetManager>& assetManager() { return _assetManager; }

        // TODO: Input. Would be beneficial to abstract input to an action handler.
        //  Multiple action handles can be registered, each once has customisable "behaviours" and configurable on a per-os basis.
        //  The Actions however remap the OS events into Game specific events
        //  For easier tracking
        inline std::shared_ptr<Mouse>& mouse() { return _mouse; }
        inline std::shared_ptr<Keyboard>& keyboard() { return _keyboard; }

        // Asset Management. A relative path is relative to the executable's directory, not the working directory
        bool registerDirectory(const std::string& path);


        // Scene management : Maybe this needs to be somewhere else
        bool addScene(std::shared_ptr<IScene> scene);
        bool removeScene(std::shared_ptr<IScene> scene);


    private:
        std::string resolvePath(const std::string& path) const;

    private:
        bool _running = false;

        std::shared_ptr<IConfig> _config;

        std::shared_ptr<ITiming> _timing;

        std::shared_ptr<Platform> _platform;  // Abstraction? -- Should probably be only used internally by Engine anyway
        std::shared_ptr<Events> _events;
        std::shared_ptr<IWindow> _window;
        std::shared_ptr<IContext> _context;
        std::shared_ptr<AssetManager> _assetManager;
        std::shared_ptr<IAssets> _assets;

        // Input :: Could be an array, as some of these are optional depending on the platform
        std::shared_ptr<Mouse> _mouse;
        std::shared_ptr<Keyboard> _keyboard;

        std::shared_ptr<IApplication> _application;
        std::vector<std::shared_ptr<IScene>> _scenes;
    };
}
