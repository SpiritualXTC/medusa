#pragma once

#include <medusa/graphics/graphics_pipeline.h>

#include <opengl/gl.h>


namespace medusa
{
    namespace opengl
    {
        class PipelineStateStackGL;
        class ShaderGL;

        /// <summary>
        /// Binds the program and applies the pipeline state, which is restored on unbind
        /// </summary>
        class GraphicsPipelineGL : public IGraphicsPipeline
        {
        public:
            GraphicsPipelineGL(const GraphicsPipelineDesc& desc, std::shared_ptr<PipelineStateStackGL> pipelineStateStack);
            virtual ~GraphicsPipelineGL();

            const std::shared_ptr<IShader>& shader() const override { return _desc.shader; }
            const std::shared_ptr<IVertexInput>& vertexInput() const override { return _desc.vertexInput; }
            PrimitiveType topology() const override { return _desc.topology; }

            bool bind() override;
            bool unbind() override;

        private:
            GraphicsPipelineDesc _desc;

            std::shared_ptr<ShaderGL> _shaderGL;
            std::shared_ptr<PipelineStateStackGL> _pipelineStateStack;
        };
    }
}
