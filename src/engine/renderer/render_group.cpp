#include "render_group.h"

#include <medusa/graphics/command_list.h>
#include <medusa/graphics/resource_set.h>
#include <medusa/renderer/renderer.h>
#include <medusa/renderer/view_context.h>

using namespace medusa;


//
RenderGroup::RenderGroup(const TargetFormat& format)
    : _format(format)
{
}


//
RenderGroup::~RenderGroup()
{
}


//
bool RenderGroup::addRenderer(std::shared_ptr<IRenderer> renderer)
{
    if (!renderer)
        return false;

    renderer->prepare(_format);

    _renderers.push_back(renderer);

    return true;
}


//
bool RenderGroup::addResourceSet(std::shared_ptr<IResourceSet> resourceSet)
{
    if (!resourceSet)
        return false;

    _resourceSets.push_back(resourceSet);

    return true;
}


//
bool RenderGroup::render(const std::shared_ptr<ICommandList>& commands, const ViewContext& view)
{
    for (auto& resourceSet : _resourceSets)
        commands->bindResourceSet(resourceSet);

    // Geometry instances are updated by the view, the renderers only draw them
    for (auto& renderer : _renderers)
        renderer->render(commands, view);

    return true;
}
