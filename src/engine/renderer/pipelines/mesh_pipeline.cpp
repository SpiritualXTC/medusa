#include "mesh_pipeline.h"

#include <medusa/graphics/shader.h>
#include <medusa/graphics/descriptor.h>
#include <medusa/graphics/containers.h>

#include <engine/geometry/geometry_buffer.h>

using namespace medusa;


//
MeshPass::MeshPass(std::shared_ptr<IShader> shader, std::shared_ptr<GeometryInstance> instance)
    : Pass(shader)
    , _instance(instance)
{
    if (!_instance)
        throw MedusaError("Invalid Geometry Instance");

    auto instanceMap = _instance->instanceMap();

    _descriptor = _instance->geometryBuffer()->createDescriptor();

    _descriptor->bind();
    instanceMap->bind();
    _descriptor->addInstanceAttribute(medusa::types::Int, sizeof(uint32_t), InstanceAttributeLocation::TransformIndex);
    _descriptor->unbind();
    instanceMap->unbind();
}


//
MeshPass::~MeshPass()
{

}


//
bool MeshPass::render()
{
    auto s = shader();

    s->bind();

    // One call to render them all
    _descriptor->renderIndirect(PrimitiveType::Triangles, _instance->indirect());

    s->unbind();

    return true;
}
