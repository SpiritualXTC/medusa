#include "window.h"

#include <iostream>

#include <medusa/exception.h>
#include <medusa/engine/config.h>

#include <engine/utilities/logging.h>


using namespace std;
using namespace medusa;


//
Window::Window(std::shared_ptr<IConfig> config, uint32_t sdlPlatformFlag)
{
    // TODO: Validate the platform flag

    int width = config->value<int>("medusa.window.width", 800);
    int height = config->value<int>("medusa.window.height", 600);

    // Create SDL Window
    _window = SDL_CreateWindow("Medusa Test", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, sdlPlatformFlag | SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (_window == nullptr)
        throw MedusaError("Unable to Create SDL Window");
}


//
Window::~Window()
{
    // Destroy SDL Window
    if (_window != nullptr)
        SDL_DestroyWindow(_window);
    _window = nullptr;
}


//
void Window::setTitle(const std::string& title)
{
    SDL_SetWindowTitle(handle(), title.c_str());
}


// Handle Window Events
bool Window::handleEvents(const SDL_Event& evt)
{
    if (evt.type == SDL_WINDOWEVENT)
    {
        // SIZE_CHANGED also covers programmatic and DPI changes, data1/data2 are in points so query the pixel size
        if (evt.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
        {
            glm::ivec2 size = getDisplaySize();
            ResizeEvent e{ (uint32_t)size.x, (uint32_t)size.y };
            onResize(e);
        }
        else
        {
            cout << "window event type:" << evt.window.type << std::endl;
        }
    }
    else if (evt.type == SDL_QUIT)
    {
        CloseEvent e;
        onClose(e);
    }

    return true;
}


//
glm::ivec2 Window::getDisplaySize() const
{
    // Get the Drawable section of the window
    int width = 0;
    int height = 0;
    SDL_GetWindowSizeInPixels(handle(), &width, &height);

    return glm::ivec2(width, height);
}
