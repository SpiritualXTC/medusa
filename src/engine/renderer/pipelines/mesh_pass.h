#pragma once

#include <medusa/medusa.h>
#include <medusa/graphics_fwd.h>

#include "pipeline.h"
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
        MeshPass(std::shared_ptr<IShader> shader, std::shared_ptr<GeometryInstance> instance);
        virtual ~MeshPass();

        bool render() override;

        inline std::shared_ptr<GeometryInstance> instance() { return _instance; }
        inline std::shared_ptr<IDescriptor> descriptor() { return _descriptor; }

    private:
        std::shared_ptr<GeometryInstance> _instance;
        std::shared_ptr<IDescriptor> _descriptor;
    };

}
