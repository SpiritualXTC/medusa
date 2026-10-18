#pragma once

#include <SDL.h>

#include <medusa/engine_fwd.h>
#include <medusa/engine/window.h>


namespace medusa
{
    class Window : public IWindow
    {
    public:
        Window(std::shared_ptr<IConfig> config, uint32_t sdlPlatformFlag);
        virtual ~Window();

        bool handleEvents(const SDL_Event& evt) override;

        SDL_Window* handle() const { return _window; }

        glm::ivec2 getDisplaySize() const override;

        // Setters
        void setTitle(const std::string& title) override;

    private:
        SDL_Window* _window = nullptr;
    };
}
