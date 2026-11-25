#pragma once

#include <medusa/medusa.h>
#include <medusa/graphics_fwd.h>
#include <medusa/renderer_fwd.h>

#include <medusa/graphics/graphics_pipeline.h>

namespace medusa
{
    // Resource sets and renderers recorded inside a pass that is already begun: binds its sets, then renders its renderers,
    // both in the order they were added. Renderers are prepared against the group's formats when added
    class RenderGroup
    {
    public:
        RenderGroup(const TargetFormat& format);
        virtual ~RenderGroup();

        bool addRenderer(std::shared_ptr<IRenderer> renderer);
        bool addResourceSet(std::shared_ptr<IResourceSet> resourceSet);

        const TargetFormat& format() const { return _format; }

        bool render(const std::shared_ptr<ICommandList>& commands, const ViewContext& view);

    private:
        TargetFormat _format;

        std::vector<std::shared_ptr<IRenderer>> _renderers;
        std::vector<std::shared_ptr<IResourceSet>> _resourceSets;
    };
}
