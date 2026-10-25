#include "context_gl.h"

#include <string>

#include <medusa/exception.h>
#include <medusa/engine/config.h>

#include <core/utilities/logging.h>

#include <engine/core/window.h>

#include "gl.h"

#include "graphics/memory_gl.h"

#include "graphics/shader_gl.h"
#include "graphics/vertex_input_gl.h"
#include "graphics/graphics_pipeline_gl.h"
#include "graphics/texture_gl.h"
#include "graphics/texture_handles_gl.h"
#include "graphics/pipeline_state_stack_gl.h"


using namespace medusa;
using namespace medusa::opengl;


void APIENTRY debugMessageCallback(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar* message, const void* userParam)
{
    logging::critical(fmt::format("GL Error: source={}, type={}, id={}, severity={}, msg={}", source, type, id, severity, message));
}


//
ContextGL::ContextGL()
{
    _pipelineStateStack = std::make_shared<PipelineStateStackGL>();
}


//
ContextGL::~ContextGL()
{
    if (_context != nullptr)
        SDL_GL_DeleteContext(_context);

    _context = nullptr;
}


//
uint32_t ContextGL::setup()
{
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);

    return SDL_WINDOW_OPENGL;
}


//
bool ContextGL::create(const std::shared_ptr<IConfig>& config, const std::shared_ptr<Window>& window)
{
    _window = window;
    _windowHandle = window->handle();

    _context = SDL_GL_CreateContext(_windowHandle);
    logging::info("OpenGL Context Created");

    if (SDL_GL_MakeCurrent(_windowHandle, _context) != 0)
    {
        std::string err = fmt::format("Unable to configure SDL Context: {}", SDL_GetError());
        logging::error(err);
        throw MedusaError(err);
    }

    // Initialise the GLEW Extensions
    GLenum err;
    if ((err = glewInit()) != 0)
    {
        logging::error(fmt::format("Error initialising GLEW: {}", err));
        throw MedusaError("Unable to Intialise GLEW");
    }
    logging::info("GLEW Initialised");

    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(debugMessageCallback, this);

    // Match GLM_FORCE_DEPTH_ZERO_TO_ONE: clip depth is 0..1, as in Vulkan/Metal
    glClipControl(GL_LOWER_LEFT, GL_ZERO_TO_ONE);

    // Bindless handles of every texture, indexed by ITexture::index()
    _textureHandles = std::make_shared<TextureHandlesGL>();

    int major, minor;
    SDL_GL_GetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, &major);
    SDL_GL_GetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, &minor);

    logging::info(fmt::format("OpenGL Version: {}.{}", major, minor));

    // Enable/Disable VSync [TODO: Should be an option]
    SDL_GL_SetSwapInterval(0);  // 1 to enable VSync

    return true;
}


//
bool ContextGL::next()
{
    float r = 0.5;// (float)(rand() % 255) / 255;
    float g = 0.5;// (float)(rand() % 255) / 255;
    float b = 0.5;// (float)(rand() % 255) / 255;
    //glClearColor(r, g, b, 1.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

    return true;
}


//
bool ContextGL::present()
{
    SDL_GL_SwapWindow(_windowHandle);
    return true;
}


//
void ContextGL::resize(uint32_t width, uint32_t height)
{
    // The default framebuffer follows the window, views set their own viewport
}


//
void ContextGL::setClearColour(float r, float g, float b, float a)
{
    glClearColor(r, g, b, a);
}


//
void ContextGL::setClearDepth(float f)
{
    glClearDepth(f);
}


//
void ContextGL::setClearStencil(int32_t i)
{
    glClearStencil(i);
}


//
void ContextGL::setViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height)
{
    glViewport(x, y, width, height);
}


//
std::shared_ptr<IShader> ContextGL::createShader()
{
    auto shader = std::make_shared<ShaderGL>();

    return shader;
}


//
std::shared_ptr<IMemory> ContextGL::createMemory(BufferType bufferType, BufferUsage usage)
{
    auto it = _binding.find(bufferType);
    if (it == _binding.end())
        _binding.insert({ bufferType, 0 });

    ResourceIndex& resource = _binding[bufferType];
    ++resource;

    auto memory = std::make_shared<MemoryGL>(bufferType, usage, resource);

    return memory;
}


//
std::shared_ptr<IVertexInput> ContextGL::createVertexInput()
{
    auto vertexInput = std::make_shared<VertexInputGL>();

    return vertexInput;
}


//
std::shared_ptr<IGraphicsPipeline> ContextGL::createGraphicsPipeline(const GraphicsPipelineDesc& desc)
{
    auto pipeline = std::make_shared<GraphicsPipelineGL>(desc, _pipelineStateStack);

    return pipeline;
}


//
std::shared_ptr<ITexture> ContextGL::createTexture(const void* ptr, uint32_t width, uint32_t height, TextureFormat textureFormat)
{
    auto texture = std::make_shared<TextureGL>(_textureHandles, ptr, width, height, textureFormat);

    return texture;
}
