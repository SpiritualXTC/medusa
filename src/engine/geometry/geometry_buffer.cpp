#include "geometry_buffer.h"

#include <medusa/engine/context.h>
#include <medusa/graphics/containers.h>

#include <medusa/graphics.h>
#include <medusa/graphics/descriptor.h>

#include <core/utilities/uuid.h>
#include <engine/geometry/geometry.h>
#include <engine/geometry/model.h>

#include <engine/resources/texture_manager.h>


using namespace medusa;


//
MeshReference::MeshReference(std::shared_ptr<IContext> context)
{

}


//
MeshReference::~MeshReference()
{

}


//
void MeshReference::pushInstance(size_t transformIndex)
{
    _count++;
    //logging::debug(fmt::format("creating instance: {}", _count));

    _transformIndices.insert(transformIndex);

    return;
}


//
void MeshReference::popInstance(size_t transformIndex)
{
    //logging::debug(fmt::format("deleting instance: {}", _count));
    _count--;

    _transformIndices.erase(transformIndex);

    return;
}


//
GeometryInstance::GeometryInstance(std::shared_ptr<GeometryBuffer> geometryBuffer)
    : _geometryBuffer(geometryBuffer)
{
    auto context = geometryBuffer->context().lock();

    _instanceMap = context->createArray<uint32_t>(BufferType::Array, BufferUsage::StaticDraw);
    _indirect = context->createArray<Indirect>(BufferType::DrawIndirect, BufferUsage::StaticDraw);
}


//
GeometryInstance::~GeometryInstance()
{

}


//
bool GeometryInstance::update()
{
    // Reset the Maps
    _indirect->reset();
    _instanceMap->reset();


    // This is an unoptimised, not quite complete process to renderer "everything" all at once
    size_t instanceOffset = 0;

    for (auto& it : _geometryBuffer->meshRefs())
    {
        std::shared_ptr<MeshReference> meshRef = it.second;

        std::unordered_set<size_t> indices = meshRef->transformIndices();

        size_t instanceCount = 0;

        // Copy the transformIndices to the transform->Instance buffer
        //  This is essentially where visibility "culling" occcurs
        //  This just assumes everything is visible for now ... :)
        //  THIS NEEDS TO BE OPTIMISED -- PROBABLY ON GPU <,<
        for (auto idx : indices)
        {
            _instanceMap->insert(idx);
            ++instanceCount;
        }

        // Mesh has no visible instances, so it doesn't require adding
        if (instanceCount == 0)
            continue;

        // Draw all the submeshes
        for (auto& submesh : meshRef->subMeshes())
        {
            Indirect indirect;
            indirect.baseVertex = submesh.baseVertex;
            indirect.count = submesh.count;
            indirect.firstIndex = submesh.firstIndex;

            indirect.baseInstance = instanceOffset;
            indirect.instanceCount = instanceCount;

            _indirect->insert(indirect);
        }

        instanceOffset += instanceCount;
    }

    // Sync the Indirect Map to the GPU
    _indirect->sync();

    // Sync the instance map to the GPU
    // Ideally the above will be handled directly ON the GPU. So no CPU processing/transferring will be required
    _instanceMap->sync();

    return true;
}


//
GeometryBuffer::GeometryBuffer(std::shared_ptr<IContext> context)
    : _context(context)
{
    // Create global geometry buffers
    _vertices = context->createVertexBuffer(BufferUsage::StaticDraw);
    _indices = context->createIndexBuffer(BufferUsage::StaticDraw);
}


//
GeometryBuffer::~GeometryBuffer()
{


}


//
bool GeometryBuffer::loadMesh(const std::string& name, std::shared_ptr<Geometry> geometry, std::shared_ptr<GenericMap<Material>> materials, std::shared_ptr<TextureManager> textures)
{
    // This is a hack
    std::shared_ptr<IModel> model = std::make_shared<Model>(geometry);
    return loadMesh(name, model, materials, textures);
}


//
bool GeometryBuffer::loadMesh(const std::string& name, std::shared_ptr<IModel> model, std::shared_ptr<GenericMap<Material>> materials, std::shared_ptr<TextureManager> textures)
{
    std::shared_ptr<MeshReference> ref = std::make_shared<MeshReference>(_context.lock());

    // TODO: The interleave here, needs to use ONLY what the geometry expects.
    //std::vector<Vertex> vertices = model->interleave<Vertex>();
    std::vector<Vertex> vertices = model->getVertices();
    std::vector<uint32_t> indices = model->getIndices();
    auto& modelData = model->getModelData();
    auto& textureData = model->getTextures();
    auto& materialData = model->getMaterials();

    // Get the Offsets
    size_t vertexOffset = _vertices->elements();
    size_t indexOffset = _indices->elements();
    size_t materialsOffset = materials->elements(); // MaterialBuffer needs to be here :(

    // Size mismatch
    // TODO: This needs to be enforced with variable type vertex structures
    //if (model->stride() != _vertices->stride())
        //throw MedusaError("Invalid Stride");

    // Update Material Index (Dis is a hacky mc hack)
    for (auto& v : vertices)
        v.material += materialsOffset;

    // Add textures to the manager
    auto uuid = UUID();
    for (auto& tex : textureData)
    {
        // TODO: Needs a name in the format of <model_name>/<texture_name>
        textures->addTexture(UUID().getUUID(), tex);
    }

    // Copy Materials to Material Buffer [Name Hack.... does the material really need to be a map?]
    for (auto& m : materialData)
    {
        // TODO: Needs a name in the format of <model_name>/<material_name>
        materials->insert(UUID().getUUID(), m);
    }

    // Copy vertices to global buffer
    _vertices->insert(vertices);

    // Indices (Vertex offsets are handled by Indirect rendering)
    _indices->insert(indices);

    // Add all partial geometric data to the reference
    for (auto& subMesh : modelData)
    {
        SubMesh sm;
        sm.baseVertex = subMesh.vertexStart + vertexOffset;
        sm.firstIndex = subMesh.indexStart + indexOffset;
        sm.count = subMesh.indices;

        _submeshes.push_back(sm);
        ref->addSubMesh(sm);
    }

    // Insert the mesh reference
    _refs.insert({ name, ref });

    return true;
}


//
std::shared_ptr<MeshReference> GeometryBuffer::referenceMesh(const std::string& name)
{
    auto& ref = _refs[name];

    return ref;
}


//
std::shared_ptr<IDescriptor> GeometryBuffer::createDescriptor()
{
    // TODO: This should be combine a few "pipeline" related things
    auto context = _context.lock();

    std::shared_ptr<IDescriptor> desc = context->createDescriptor();

    desc->bind();

    _vertices->bind();
    _indices->bind();

    // Add descriptors ... this not a flexible version :)
    desc->addDescription(types::FloatV3, _vertices->stride(), AttributeLocation::Position);
    desc->addDescription(types::FloatV3, _vertices->stride(), AttributeLocation::Normal);
    desc->addDescription(types::FloatV2, _vertices->stride(), AttributeLocation::TextureDiffuse);

    desc->addDescription(types::Int, _vertices->stride(), AttributeLocation::MaterialIndex);

    desc->unbind();

    _vertices->bind();
    _indices->bind();

    return desc;
}


//
std::shared_ptr<GeometryInstance> GeometryBuffer::createInstance()
{
    return std::make_shared<GeometryInstance>(shared_from_this());
}
