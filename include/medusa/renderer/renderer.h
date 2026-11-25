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

        // Builds the pipeline(s) against the formats of the pass the renderer draws in
        virtual bool prepare(const TargetFormat& format) = 0;

        virtual bool render(const std::shared_ptr<ICommandList>& commands, const ViewContext& view) = 0;
    };
}
