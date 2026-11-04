#pragma once

#include <medusa/medusa.h>
#include <medusa/graphics_fwd.h>
#include <medusa/renderer_fwd.h>

#include <medusa/renderer/render_pass.h>

namespace medusa
{
    // Begins rendering into its target, binds its resource sets, then renders its renderers, both in the order they were added
    class RenderPass : public IRenderPass
    {
    public:
        RenderPass(const RenderTarget& target);
        virtual ~RenderPass();

        bool addRenderer(std::shared_ptr<IRenderer> renderer);
        bool addResourceSet(std::shared_ptr<IResourceSet> resourceSet);

        const RenderTarget& target() const override { return _target; }

        bool render(const std::shared_ptr<ICommandList>& commands, const ViewContext& view) override;

    private:
        RenderTarget _target;

        std::vector<std::shared_ptr<IRenderer>> _renderers;
        std::vector<std::shared_ptr<IResourceSet>> _resourceSets;
    };
}
