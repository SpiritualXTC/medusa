#pragma once

#include <medusa/engine_fwd.h>
#include <medusa/engine/context.h>

namespace medusa
{
    class Window;

    class Context : public IContext
    {
    public:
        virtual uint32_t setup() = 0;
        virtual bool create(const std::shared_ptr<IConfig>& config, const std::shared_ptr<Window>& window) = 0;
    };

}
