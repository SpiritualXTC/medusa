#pragma once

#include <medusa/medusa.h>
#include <medusa/graphics_fwd.h>

#include <medusa/renderer/renderable.h>

namespace medusa
{
    class IRenderer
    {
    public:
        IRenderer() {}

        virtual ~IRenderer() {}

        virtual const inline std::shared_ptr<IGraphicsPipeline> pipeline() = 0;

        virtual bool render() = 0;
    };
}
