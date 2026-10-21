#pragma once

#include <medusa/medusa.h>
#include <medusa/graphics_fwd.h>

#include "../pass.h" // DO NOT WANT HERE :)

namespace medusa
{
    class GeometryBuffer;
    class GeometryInstance;

    /// <summary>
    ///
    /// </summary>
    class MeshPass : public Pass
    {
    public:
        MeshPass(std::shared_ptr<IContext> context, std::shared_ptr<IShader> shader, const PipelineState& state, std::shared_ptr<GeometryInstance> instance);
        virtual ~MeshPass();

        bool render() override;

        inline std::shared_ptr<GeometryInstance> instance() { return _instance; }
        inline std::shared_ptr<IVertexInput> vertexInput() { return _vertexInput; }

    private:
        std::shared_ptr<GeometryInstance> _instance;
        std::shared_ptr<IVertexInput> _vertexInput;
    };

}
