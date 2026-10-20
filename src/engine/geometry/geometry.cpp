#include "geometry.h"

#include <core/utilities/logging.h>

#include <medusa/engine/context.h>
#include <medusa/graphics.h>


using namespace medusa;


//
Geometry::Geometry()
{
}


//
Geometry::~Geometry()
{
}


//
void Geometry::addVertexData(const std::string& name, const void* data, const DType& dt, size_t count)
{
    // TODO: Add an optional indexing method for duplicating the vertices... tho it makes the overall indexing harder
    //  This is how .obj files are stored anyway

    // Calculate vector size in bytes, and copy buffer
    size_t size = count * dt.size();
    std::vector<uint8_t> vector((const uint8_t*)data, (const uint8_t*)data + size);

    GeometryData g{ dt, count, std::move(vector) };

    // Maximum length of the array
    if (g.count >= _vertices)
        _vertices = g.count;

    // Add to geometry
    _geometryData.insert_or_assign(name, std::move(g));
}


//
void Geometry::addIndexData(uint32_t* data, size_t count)
{
    // Mesh Subsets could "PROBABLY" be handled here... but this could get confusing. So for now just clear and set
    _indices.clear();

    // Precreate
    _indices.resize(count);
    for (uint32_t i = 0; i < count; ++i)
        _indices[i] = data[i];
}


//
void Geometry::interleave(const VertexFormat& format, uint8_t* buffer) const
{
    for (auto& attribute : format.attributes())
    {
        auto it = _geometryData.find(std::string(attribute.name));

        // Not provided by this geometry
        if (it == _geometryData.end())
            continue;

        const GeometryData& g = it->second;

        // TODO: Typed check, or convert between compatible types
        if (!(g.dtype == attribute.dtype))
            throw MedusaError(fmt::format("Geometry attribute `{}` does not match the vertex format", attribute.name));

        // Pointer to data to interleave
        const uint8_t* ptr = g.data.data();

        // Pointer to interleaved data
        uint8_t* pdata = buffer + attribute.offset;

        // Loop through geometry vertices
        for (size_t idx = 0; idx < g.count; ++idx)
        {
            // Copy each vertex
            memcpy(pdata, ptr, g.dtype.size());

            // Update Pointers
            ptr += g.dtype.size();
            pdata += format.stride();
        }
    }
}


//
uint64_t Geometry::addTexture(const std::string& name, std::shared_ptr<ITexture> texture)
{
    // Materials may share a texture: reuse the one already added under this name
    auto it = std::find(_textureNames.begin(), _textureNames.end(), name);
    if (it != _textureNames.end())
    {
        logging::debug("Geometry: texture `{}` already added, reusing it", name);
        return _textures[it - _textureNames.begin()]->handle();
    }

    uint64_t insertIndex = _textures.size();
    _textures.push_back(texture);
    _textureNames.push_back(name);

    return texture->handle();
}


//
uint64_t Geometry::addMaterial(const Material& material)
{
    // Unnamed materials are named by their slot
    return addMaterial(std::format("mat_{}", _materials.size()), material);
}


//
uint64_t Geometry::addMaterial(const std::string& name, const Material& material)
{
    // Still added: vertices reference materials by slot, so every material needs its own
    if (std::find(_materialNames.begin(), _materialNames.end(), name) != _materialNames.end())
        logging::warn("Geometry: duplicate material name `{}`, only the first can be found by name", name);

    uint64_t insertIndex = _materials.size();
    _materials.push_back(material);
    _materialNames.push_back(name);

    return insertIndex;
}


//
uint64_t Geometry::addModelData(const ModelData& modelData)
{
    uint64_t insertIndex = _modelData.size();
    _modelData.push_back(modelData);
    return insertIndex;
}
