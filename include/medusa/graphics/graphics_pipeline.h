#pragma once

#include <medusa/medusa.h>
#include <medusa/graphics_fwd.h>

#include <medusa/graphics/enum.h>
#include <medusa/renderer/pipeline_state.h>


namespace medusa
{
    /// <summary>
    /// Everything a graphics pipeline is created from
    /// </summary>
    struct GraphicsPipelineDesc
    {
        std::shared_ptr<IShader> shader;
        std::shared_ptr<IVertexInput> vertexInput;
        PipelineState state;
        PrimitiveType topology = PrimitiveType::Triangles;
    };


    /// <summary>
    /// Shader, vertex input, pipeline state and topology as one backend object
    /// </summary>
    class IGraphicsPipeline
    {
    public:
        IGraphicsPipeline() {}
        virtual ~IGraphicsPipeline() {}

        virtual const std::shared_ptr<IShader>& shader() const = 0;
        virtual const std::shared_ptr<IVertexInput>& vertexInput() const = 0;
        virtual PrimitiveType topology() const = 0;

        virtual bool bind() = 0;
        virtual bool unbind() = 0;
    };
}
