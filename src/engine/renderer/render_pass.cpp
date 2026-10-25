#include "render_pass.h"

#include <medusa/renderer/renderer.h>

using namespace medusa;


//
RenderPass::RenderPass()
{
}


//
RenderPass::~RenderPass()
{
}


//
bool RenderPass::addRenderer(std::shared_ptr<IRenderer> renderer)
{
    if (!renderer)
        return false;

    _renderers.push_back(renderer);

    return true;
}


//
bool RenderPass::render()
{
    // Geometry instances are updated by the view, the renderers only draw them
    for (auto& renderer : _renderers)
        renderer->render();

    return true;
}
