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

        // Per-frame updates and uploads, then the view's offscreen passes. Recorded outside any render pass
        virtual bool prepare(const std::shared_ptr<ICommandList>& commands) = 0;

        // Records the view's on-screen renderers, inside the backbuffer pass the scene has begun
        virtual bool render(const std::shared_ptr<ICommandList>& commands) = 0;
    };
}
