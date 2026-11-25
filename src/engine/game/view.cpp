#include "view.h"

#include <medusa/engine/context.h>
#include <medusa/engine/window.h>

#include <medusa/graphics/command_list.h>
#include <medusa/renderer/render_pass.h>
#include <medusa/renderer/view_context.h>

#include <engine/renderer/render_group.h>
#include <engine/utilities/logging.h>

using namespace medusa;


//
View::View(std::shared_ptr<IContext> context, float left, float top, float width, float height)
    : _context(context)
    , _position(left, top)
    , _size(width, height)
    , _screen(0, 0)
{
    _screen = context->window()->getDisplaySize();
}


//
View::~View()
{
}


//
bool View::resize(uint32_t width, uint32_t height)
{
    logging::info(fmt::format("View::resize() - {}x{}", width, height));

    _screen = glm::ivec2(width, height);

    float w = (float)width;
    float h = (float)height;

    onViewResize(w, h);

    return true;
}


//
ViewContext View::viewContext() const
{
    uint32_t left = _screen.x * _position.x;
    uint32_t top = _screen.y * _position.y;
    uint32_t width = _screen.x * _size.x;
    uint32_t height = _screen.y * _size.y;

    ViewContext view;
    view.viewport = { (int32_t)left, (int32_t)top, width, height };

    return view;
}


//
bool View::prepare(const std::shared_ptr<ICommandList>& commands)
{
    ViewContext view = viewContext();

    for (auto& renderPass : _renderPasses)
        renderPass->render(commands, view);

    return true;
}


//
bool View::render(const std::shared_ptr<ICommandList>& commands)
{
    ViewContext view = viewContext();

    // The scene's backbuffer pass is already begun: draw inside the view's rect
    commands->setViewport(view.viewport);
    commands->setScissor(view.viewport);

    for (auto& renderGroup : _renderGroups)
        renderGroup->render(commands, view);

    return true;
}


//
bool View::addRenderPass(std::shared_ptr<IRenderPass> renderPass)
{
    if (!renderPass)
        return false;

    // Passes run before the backbuffer pass begins, so they must have a target of their own
    auto& target = renderPass->target();
    bool offscreen = (!target.colour.empty() && target.colour[0].texture) || (target.depth && target.depth->texture);

    if (!offscreen)
    {
        logging::error("View::addRenderPass() - backbuffer passes aren't supported, use a render group");
        return false;
    }

    _renderPasses.push_back(renderPass);

    return true;
}


//
std::shared_ptr<RenderGroup> View::createRenderGroup()
{
    auto renderGroup = std::make_shared<RenderGroup>(_context->backbufferFormat());

    _renderGroups.push_back(renderGroup);

    return renderGroup;
}
