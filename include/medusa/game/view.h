#pragma once

#include <medusa/medusa.h>
#include <medusa/graphics_fwd.h>

namespace medusa
{
    class IView
    {
    public:
        IView() {}
        virtual ~IView() {}

        virtual bool resize(uint32_t width, uint32_t height) = 0;

        virtual bool render(const std::shared_ptr<ICommandList>& commands) = 0;
    };
}
