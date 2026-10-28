#pragma once

#include <medusa/medusa.h>
#include <medusa/graphics_fwd.h>
#include <medusa/renderer_fwd.h>

#include <medusa/renderer/render_pass.h>

namespace medusa
{
    // Binds its resource sets, then renders its renderers, both in the order they were added
    class RenderPass : public IRenderPass
    {
    public:
        RenderPass();
        virtual ~RenderPass();

        bool addRenderer(std::shared_ptr<IRenderer> renderer);
        bool addResourceSet(std::shared_ptr<IResourceSet> resourceSet);

        bool render() override;

    private:
        std::vector<std::shared_ptr<IRenderer>> _renderers;
        std::vector<std::shared_ptr<IResourceSet>> _resourceSets;
    };
}
