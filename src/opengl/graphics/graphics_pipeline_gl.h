#pragma once

#include <medusa/graphics/graphics_pipeline.h>

#include <opengl/gl.h>


namespace medusa
{
    namespace opengl
    {
        class ShaderGL;
        class VertexInputGL;

        /// <summary>
        /// The program, vertex input and pipeline state, bound by CommandListGL::bindPipeline
        /// </summary>
        class GraphicsPipelineGL : public IGraphicsPipeline
        {
        public:
            GraphicsPipelineGL(const GraphicsPipelineDesc& desc);
            virtual ~GraphicsPipelineGL();

            const std::shared_ptr<IShader>& shader() const override { return _desc.shader; }
            const std::shared_ptr<IVertexInput>& vertexInput() const override { return _desc.vertexInput; }
            PrimitiveType topology() const override { return _desc.topology; }

            inline const std::shared_ptr<ShaderGL>& shaderGL() const { return _shaderGL; }
            inline const std::shared_ptr<VertexInputGL>& vertexInputGL() const { return _vertexInputGL; }
            inline const PipelineState& state() const { return _desc.state; }

        private:
            GraphicsPipelineDesc _desc;

            std::shared_ptr<ShaderGL> _shaderGL;
            std::shared_ptr<VertexInputGL> _vertexInputGL;
        };
    }
}
