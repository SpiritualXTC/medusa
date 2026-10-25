#pragma once

#include <medusa/medusa.h>
#include <medusa/renderer_fwd.h>

#include <medusa/renderer/render_pass.h>

namespace medusa
{
    // Renders its renderers in the order they were added
    class RenderPass : public IRenderPass
    {
    public:
        RenderPass();
        virtual ~RenderPass();

        bool addRenderer(std::shared_ptr<IRenderer> renderer);

        bool render() override;

    private:
        std::vector<std::shared_ptr<IRenderer>> _renderers;
    };
}
