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


        // TODO: Enumerate Input Devices

    private:
        std::shared_ptr<Context> contextFactory();

    private:
        const PlatformBackend _backend;
    };
}
