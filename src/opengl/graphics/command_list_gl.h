#pragma once

#include <medusa/graphics/command_list.h>

#include <opengl/gl.h>


namespace medusa
{
    namespace opengl
    {
        class GraphicsPipelineGL;
        class PipelineStateStackGL;

        /// <summary>
        /// Runs each command immediately
        /// </summary>
        class CommandListGL : public ICommandList
        {
        public:
            CommandListGL(std::shared_ptr<PipelineStateStackGL> pipelineStateStack);
            virtual ~CommandListGL();

            void beginRendering(const RenderTarget& target, const Rect& area) override;
            void endRendering() override;

            void setViewport(const Rect& rect) override;
            void setScissor(const Rect& rect) override;

            void bindPipeline(const std::shared_ptr<IGraphicsPipeline>& pipeline) override;
            void bindResourceSet(const std::shared_ptr<IResourceSet>& resourceSet) override;

            void draw(uint32_t vertexCount, uint32_t instanceCount, uint32_t firstVertex, uint32_t firstInstance) override;
            void drawIndexed(uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex, int32_t baseVertex, uint32_t firstInstance) override;
            void drawIndexedIndirect(const std::shared_ptr<IMemory>& buffer, uint32_t drawCount, size_t offset) override;

        private:
            GLenum topology() const;

            // Creates a framebuffer with the target's attachments (offscreen targets only)
            GLHandle createFramebuffer(const RenderTarget& target);

            std::shared_ptr<PipelineStateStackGL> _pipelineStateStack;

            std::shared_ptr<GraphicsPipelineGL> _pipeline;

            // The pass being rendered, between beginRendering() and endRendering()
            RenderTarget _target;
            GLHandle _framebuffer = 0;  // 0 = backbuffer
        };
    }
}
