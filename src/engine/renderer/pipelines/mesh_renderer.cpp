#include "mesh_renderer.h"

#include <medusa/graphics/command_list.h>
#include <medusa/graphics/graphics_pipeline.h>
#include <medusa/graphics/shader.h>
#include <medusa/graphics/vertex_input.h>
#include <medusa/graphics/containers.h>
#include <medusa/graphics/vertex.h>

#include <engine/geometry/geometry_buffer.h>

using namespace medusa;


//
MeshRenderer::MeshRenderer(std::shared_ptr<IContext> context, std::shared_ptr<IShader> shader, const PipelineState& state, std::shared_ptr<GeometryInstance> instance)
    : Renderer(context, shader, state)
    , _instance(instance)
{
    if (!_instance)
        throw MedusaError("Invalid Geometry Instance");

    auto instanceMap = _instance->instanceMap();

    _vertexInput = _instance->geometryBuffer()->createVertexInput();

    _vertexInput->addVertexBuffer(1, instanceMap->memory(), TransformInstance::format(), 1);

    setVertexInput(_vertexInput, PrimitiveType::Triangles);
}


//
MeshRenderer::~MeshRenderer()
{
}


//
bool MeshRenderer::render(const std::shared_ptr<ICommandList>& commands, const ViewContext& view)
{
    auto indirect = _instance->indirect();

    commands->bindPipeline(pipeline());

    // One call to render them all
    commands->drawIndexedIndirect(indirect->memory(), (uint32_t)indirect->elements());

    return true;
}
