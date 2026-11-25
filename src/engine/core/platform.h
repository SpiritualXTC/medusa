#pragma once

#include <medusa/medusa.h>
#include <medusa/engine_fwd.h>

namespace medusa
{
    // Forward Declarations
    class Context;


    enum class PlatformBackend
    {
        OpenGL,
        Vulkan,
        Metal,
    };

    class Platform
    {
    public:
        Platform(PlatformBackend backend);
        virtual ~Platform();

        std::tuple<std::shared_ptr<IWindow>, std::shared_ptr<IContext>> createContext(const std::shared_ptr<IConfig>& config);

        // The directory holding the executable (macOS .app bundle: Contents/Resources/), with a trailing separator.
        // Relative paths resolve from here, not the working directory
        inline const std::string& basePath() const { return _basePath; }

        // Finds (and creates, if missing) the per-user writable directory for this organisation/application:
        // %APPDATA%\<org>\<app>\ on Windows, ~/Library/Application Support/<org>/<app>/ on macOS. Returns false if SDL can't provide one
        bool initialisePrefPath(const std::string& organisation, const std::string& application);

        // The per-user writable directory, with a trailing separator. Empty until initialisePrefPath() succeeds
        inline const std::string& prefPath() const { return _prefPath; }


        // TODO: Enumerate Input Devices

    private:
        std::shared_ptr<Context> contextFactory();

    private:
        const PlatformBackend _backend;

        std::string _basePath;
        std::string _prefPath;
    };
}
