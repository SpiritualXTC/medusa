#include "render_pass.h"

#include <medusa/renderer/renderer.h>
#include <medusa/graphics/resource_set.h>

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
bool RenderPass::addResourceSet(std::shared_ptr<IResourceSet> resourceSet)
{
    if (!resourceSet)
        return false;

    _resourceSets.push_back(resourceSet);

    return true;
}


//
bool RenderPass::render()
{
    for (auto& resourceSet : _resourceSets)
        resourceSet->bind();

    // Geometry instances are updated by the view, the renderers only draw them
    for (auto& renderer : _renderers)
        renderer->render();

    return true;
}
