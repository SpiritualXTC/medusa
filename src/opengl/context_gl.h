#pragma once

#include <SDL.h>

#include <medusa/engine_fwd.h>
#include <engine/core/context.h>


namespace medusa
{
    namespace opengl
    {
        class PipelineStateStackGL;
        class TextureHandlesGL;

        class ContextGL : public Context, public std::enable_shared_from_this<ContextGL>
        {
        public:
            ContextGL();
            virtual ~ContextGL();

            // IContext
            std::shared_ptr<IWindow> window() override { return _window; }

            // Context
            uint32_t setup() override;
            bool create(const std::shared_ptr<IConfig>& config, const std::shared_ptr<Window>& window) override;

            bool next() override;
            bool present() override;
            void resize(uint32_t width, uint32_t height) override;

            // Context States
            void setClearColour(float r, float g, float b, float a) override;
            void setClearDepth(float f) override;
            void setClearStencil(int32_t i) override;

            void setViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) override;

            // Factory
            std::shared_ptr<IMemory> createMemory(BufferType bufferType, BufferUsage usage) override;
            std::shared_ptr<IShader> createShader() override;
            std::shared_ptr<IVertexInput> createVertexInput() override;
            std::shared_ptr<IGraphicsPipeline> createGraphicsPipeline(const GraphicsPipelineDesc& desc) override;
            std::shared_ptr<IResourceSet> createResourceSet() override;
            std::shared_ptr<ITexture> createTexture(const void* ptr, uint32_t width, uint32_t height, TextureFormat textureFormat) override;

        private:
            SDL_GLContext _context = nullptr;
            SDL_Window* _windowHandle = nullptr;

            std::shared_ptr<IWindow> _window;

            std::shared_ptr<PipelineStateStackGL> _pipelineStateStack;
            std::shared_ptr<TextureHandlesGL> _textureHandles;
        };
    }
}
