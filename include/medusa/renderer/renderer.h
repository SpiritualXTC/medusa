#pragma once

#include <medusa/medusa.h>
#include <medusa/graphics_fwd.h>
#include <medusa/renderer_fwd.h>

namespace medusa
{
    class IRenderer
    {
    public:
        IRenderer() {}

        virtual ~IRenderer() {}

        virtual const inline std::shared_ptr<IGraphicsPipeline> pipeline() = 0;

        virtual bool render(const std::shared_ptr<ICommandList>& commands, const ViewContext& view) = 0;
    };
}
