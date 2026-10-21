#include "mesh_pass.h"

#include <medusa/graphics/graphics_pipeline.h>
#include <medusa/graphics/shader.h>
#include <medusa/graphics/vertex_input.h>
#include <medusa/graphics/containers.h>
#include <medusa/graphics/vertex.h>

#include <engine/geometry/geometry_buffer.h>

using namespace medusa;


//
MeshPass::MeshPass(std::shared_ptr<IContext> context, std::shared_ptr<IShader> shader, const PipelineState& state, std::shared_ptr<GeometryInstance> instance)
    : Pass(context, shader, state)
    , _instance(instance)
{
    if (!_instance)
        throw MedusaError("Invalid Geometry Instance");

    auto instanceMap = _instance->instanceMap();

    _vertexInput = _instance->geometryBuffer()->createVertexInput();

    _vertexInput->addVertexBuffer(1, instanceMap->memory(), TransformInstance::format(), 1);

    createPipeline(_vertexInput, PrimitiveType::Triangles);
}


//
MeshPass::~MeshPass()
{
}


//
bool MeshPass::render()
{
    auto p = pipeline();

    p->bind();

    // One call to render them all
    _vertexInput->renderIndirect(p->topology(), _instance->indirect());

    p->unbind();

    return true;
}
