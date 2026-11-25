#pragma once

#include <medusa/medusa.h>
#include <medusa/graphics_fwd.h>
#include <medusa/renderer_fwd.h>

#include <medusa/graphics/command_list.h>


namespace medusa
{
    /// <summary>
    /// An ordered list of renderers drawing into one target
    /// </summary>
    class IRenderPass
    {
    public:
        IRenderPass() {}
        virtual ~IRenderPass() {}

        virtual const RenderTarget& target() const = 0;

        // Begins rendering into target(), sets the viewport/scissor, runs its renderers, ends rendering
        virtual bool render(const std::shared_ptr<ICommandList>& commands, const ViewContext& view) = 0;
    };

} //namespace medusa
