#include "render_pass.h"

#include <medusa/engine/context.h>
#include <medusa/renderer/renderer.h>
#include <medusa/renderer/view_context.h>
#include <medusa/graphics/command_list.h>
#include <medusa/graphics/resource_set.h>
#include <medusa/graphics/texture.h>

using namespace medusa;


//
// The first attachment with a texture, or nullptr if the target is the backbuffer
static std::shared_ptr<ITexture> offscreenTexture(const RenderTarget& target)
{
    for (auto& colour : target.colour)
        if (colour.texture)
            return colour.texture;

    if (target.depth && target.depth->texture)
        return target.depth->texture;

    return nullptr;
}


//
RenderPass::RenderPass(std::shared_ptr<IContext> context, const RenderTarget& target)
    : _target(target)
{
    if (!context)
        throw MedusaError("Invalid Context");

    if (offscreenTexture(_target))
    {
        // Every attachment of an offscreen target is a texture
        for (auto& colour : _target.colour)
        {
            if (!colour.texture)
                throw MedusaError("A render target can't mix the backbuffer with textures");

            _format.colour.push_back(colour.texture->format());
        }

        if (_target.depth)
        {
            if (!_target.depth->texture)
                throw MedusaError("A render target can't mix the backbuffer with textures");

            _format.depth = _target.depth->texture->format();
        }
    }
    else
    {
        auto backbuffer = context->backbufferFormat();

        if (_target.colour.size() > backbuffer.colour.size())
            throw MedusaError("The backbuffer has fewer colour attachments than the target");

        for (size_t i = 0; i < _target.colour.size(); ++i)
            _format.colour.push_back(backbuffer.colour[i]);

        if (_target.depth)
            _format.depth = backbuffer.depth;

        _format.samples = backbuffer.samples;
    }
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

    renderer->prepare(_format);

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
    // An offscreen target is drawn in full; the backbuffer only inside the view
    Rect area = view.viewport;

    if (auto texture = offscreenTexture(_target))
        area = { 0, 0, texture->width(), texture->height() };

    commands->beginRendering(_target, area);

    commands->setViewport(area);
    commands->setScissor(area);

    for (auto& resourceSet : _resourceSets)
        commands->bindResourceSet(resourceSet);

    // Geometry instances are updated by the view, the renderers only draw them
    for (auto& renderer : _renderers)
        renderer->render(commands, view);

    commands->endRendering();

    return true;
}
