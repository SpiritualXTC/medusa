#pragma once

#include <medusa/medusa.h>
#include <medusa/graphics_fwd.h>

#include <medusa/graphics/enum.h>
#include <medusa/graphics/texture.h>
#include <medusa/graphics/pipeline_state.h>


namespace medusa
{
    /// <summary>
    /// The attachment formats of a render target. Vulkan (dynamic rendering) and Metal need them to create a pipeline
    /// </summary>
    struct TargetFormat
    {
        std::vector<TextureFormat> colour;
        TextureFormat depth = TextureFormat::None;
        uint32_t samples = 1;
    };


    /// <summary>
    /// Everything a graphics pipeline is created from
    /// </summary>
    struct GraphicsPipelineDesc
    {
        std::shared_ptr<IShader> shader;
        std::shared_ptr<IVertexInput> vertexInput;
        PipelineState state;
        PrimitiveType topology = PrimitiveType::Triangles;
        TargetFormat format;
    };


    /// <summary>
    /// Shader, vertex input, pipeline state, topology and target formats as one backend object
    /// </summary>
    class IGraphicsPipeline
    {
    public:
        IGraphicsPipeline() {}
        virtual ~IGraphicsPipeline() {}

        virtual const std::shared_ptr<IShader>& shader() const = 0;
        virtual const std::shared_ptr<IVertexInput>& vertexInput() const = 0;
        virtual PrimitiveType topology() const = 0;
    };
}
