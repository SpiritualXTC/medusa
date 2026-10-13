#include "mesh_pass.h"

#include <medusa/graphics/shader.h>
#include <medusa/graphics/descriptor.h>
#include <medusa/graphics/containers.h>
#include <medusa/graphics/vertex.h>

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

    _descriptor = _instance->geometryBuffer()->createDescriptor(*shader);

    _descriptor->bind();
    instanceMap->bind();
    TransformInstance::format().describe(*_descriptor, *shader, 1);
    _descriptor->unbind();
    instanceMap->unbind();

    checkInputs(*shader, { &ModelVertex::format(), &TransformInstance::format() });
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
