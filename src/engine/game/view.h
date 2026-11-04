#pragma once

#include <boost/signals2/signal.hpp>

#include <medusa/engine_fwd.h>
#include <medusa/graphics_fwd.h>
#include <medusa/renderer_fwd.h>
#include <medusa/game/view.h>


namespace medusa
{
    class View : public IView
    {
    public:
        typedef boost::signals2::signal<void(float&, float&)> OnViewResize;

    public:
        View(std::shared_ptr<IContext> context, float left = 0.0f, float top = 0.0f, float width = 1.0f, float height = 1.0f);
        virtual ~View();

        bool resize(uint32_t width, uint32_t height) override;

        bool render(const std::shared_ptr<ICommandList>& commands) override;


        OnViewResize onViewResize;


        inline const glm::ivec2& screen() const { return _screen; }
        inline const glm::vec2& position() const { return _position; }
        inline const glm::vec2& size() const { return _size; }


        // Render passes run in the order they were added
        bool addRenderPass(std::shared_ptr<IRenderPass> renderPass);

    private:
        std::shared_ptr<IContext> _context;

        std::vector<std::shared_ptr<IRenderPass>> _renderPasses;

        glm::ivec2 _screen;
        glm::vec2 _position;
        glm::vec2 _size;
    };


    class MultiView : public IView
    {
    public:
        MultiView();
        virtual ~MultiView();

        bool addView(std::shared_ptr<IView> view);


        bool resize(uint32_t width, uint32_t height) override;

        bool render(const std::shared_ptr<ICommandList>& commands) override;

    private:
        std::vector<std::shared_ptr<IView>> _views;
    };
}
