#include "render_pass.h"

#include <medusa/renderer/renderer.h>
#include <medusa/renderer/view_context.h>
#include <medusa/graphics/command_list.h>
#include <medusa/graphics/resource_set.h>

using namespace medusa;


//
RenderPass::RenderPass(const RenderTarget& target)
    : _target(target)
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
bool RenderPass::render(const std::shared_ptr<ICommandList>& commands, const ViewContext& view)
{
    commands->beginRendering(_target, view.viewport);

    commands->setViewport(view.viewport);
    commands->setScissor(view.viewport);

    for (auto& resourceSet : _resourceSets)
        commands->bindResourceSet(resourceSet);

    // Geometry instances are updated by the view, the renderers only draw them
    for (auto& renderer : _renderers)
        renderer->render(commands, view);

    commands->endRendering();

    return true;
}
