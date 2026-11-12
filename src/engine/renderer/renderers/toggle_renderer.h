#pragma once

#include <medusa/medusa.h>

#include <medusa/renderer/renderer.h>

namespace medusa
{
    /// <summary>
    /// Wrap a renderer allowing it be easily hidden
    /// </summary>
    class ToggleRenderer : public IRenderer
    {
    public:
        ToggleRenderer(std::shared_ptr<IRenderer> renderer)
            : _renderer(renderer)
        {
            if (renderer == nullptr)
                throw MedusaError("Invalid renderer");
        }

        /// <summary>
        /// Get the pipeline
        /// </summary>
        /// <returns></returns>
        const inline std::shared_ptr<IGraphicsPipeline> pipeline() override { return _renderer->pipeline(); }

        /// <summary>
        /// Prepare the wrapped renderer
        /// </summary>
        /// <param name="format"></param>
        /// <returns></returns>
        bool prepare(const TargetFormat& format) override { return _renderer->prepare(format); }

        /// <summary>
        /// Render the wrapped renderer
        /// </summary>
        /// <param name="commands"></param>
        /// <param name="view"></param>
        /// <returns></returns>
        bool render(const std::shared_ptr<ICommandList>& commands, const ViewContext& view) override
        {
            return _visible ? _renderer->render(commands, view) : true;
        }

        /// <summary>
        /// Get the visibility of the wrapped renderer
        /// </summary>
        /// <returns></returns>
        bool getVisibility()
        {
            return _visible;
        }

        /// <summary>
        /// Set the visibility of the wrapped renderer
        /// </summary>
        /// <param name="b"></param>
        /// <returns></returns>
        bool setVisibility(bool b)
        {
            _visible = b;
            return true;
        }

    private:
        std::shared_ptr<IRenderer> _renderer;

        bool _visible = true;
    };
}
