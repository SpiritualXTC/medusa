#pragma once

#include <medusa/engine_fwd.h>
#include <medusa/graphics_fwd.h>
#include <medusa/renderer/renderer.h>
#include <medusa/graphics/pipeline_state.h>


namespace medusa
{
    class Renderer : public IRenderer
    {
    public:
        Renderer(std::shared_ptr<IContext> context, std::shared_ptr<IShader> shader, const PipelineState& state);
        virtual ~Renderer();

        bool render(const std::shared_ptr<ICommandList>& commands, const ViewContext& view) override;

        // Creates the pipeline from the shader, state, vertex input and the pass's formats, then validates it
        bool prepare(const TargetFormat& format) override;

        const inline std::shared_ptr<IGraphicsPipeline> pipeline() override { return _pipeline; }

    protected:
        inline const std::shared_ptr<IShader>& shader() const { return _shader; }

        // The vertex input and topology the pipeline is built with in prepare()
        void setVertexInput(const std::shared_ptr<IVertexInput>& vertexInput, PrimitiveType topology);

        // Logs a warning for each shader input the vertex input does not provide.
        // Returns true if every input is provided.
        bool validate() const;

    private:
        std::shared_ptr<IContext> _context;
        std::shared_ptr<IShader> _shader;
        PipelineState _state;

        std::shared_ptr<IVertexInput> _vertexInput;
        PrimitiveType _topology = PrimitiveType::Triangles;

        std::shared_ptr<IGraphicsPipeline> _pipeline;
    };

}
