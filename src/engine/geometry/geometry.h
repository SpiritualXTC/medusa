#pragma once

#include <medusa/medusa.h>
#include <medusa/graphics/model.h>
#include <medusa/graphics/vertex.h>

#include <medusa/math.h>

namespace medusa
{
    class IContext;

    // TODO: Should be private to Geometry
    struct GeometryData
    {
        DType dtype;

        size_t count;                   // Number of elements in array

        std::vector<uint8_t> data;
    };


    /// <summary>
    ///
    /// </summary>
    class Geometry
    {
    public:
        Geometry();
        virtual ~Geometry();


        /// <summary>
        /// Add Vertex Data for the named attribute
        /// </summary>
        /// <param name="name"></param>
        /// <param name="data"></param>
        /// <param name="dt"></param>
        /// <param name="count"></param>
        void addVertexData(const std::string& name, const void* data, const DType& dt, size_t count);


        /// <summary>
        /// Add Vertex Data for an attribute tag, e.g. addVertexData<attr::Normal>(normals.data(), count)
        /// </summary>
        /// <typeparam name="Tag"></typeparam>
        /// <param name="data"></param>
        /// <param name="count"></param>
        template <typename Tag>
        void addVertexData(const Tag::type* data, size_t count)
        {
            addVertexData(std::string(Tag::name), data, detail::dataType<typename Tag::type>(), count);
        }


        /// <summary>
        ///
        /// </summary>
        /// <param name="data"></param>
        /// <param name="count"></param>
        void addIndexData(uint32_t* data, size_t count); // TODO: include an auto_offset parameter so new indices are offset by the existing ones.


        /// <summary>
        /// Interleave into buffer, placing each attribute at its offset in the format.
        /// Attributes the geometry doesn't have are left untouched; attributes the format doesn't have are ignored.
        /// buffer must hold vertices() * format.stride() bytes
        /// </summary>
        /// <param name="format"></param>
        /// <param name="buffer"></param>
        void interleave(const VertexFormat& format, uint8_t* buffer) const;


        /// <summary>
        /// Interleave into a vector of vertex layout V
        /// </summary>
        /// <typeparam name="V"></typeparam>
        /// <returns></returns>
        template <typename V>
        std::vector<V> interleave() const
        {
            std::vector<V> buffer(_vertices);

            interleave(V::format(), reinterpret_cast<uint8_t*>(buffer.data()));

            return buffer;
        }


        /// <summary>
        /// Number of vertices (length of the longest attribute)
        /// </summary>
        /// <returns></returns>
        inline size_t vertices() const { return _vertices; }


        /// <summary>
        ///
        /// </summary>
        /// <returns></returns>
        std::vector<uint32_t>& getIndices() { return _indices; }


        /// <summary>
        ///
        /// </summary>
        /// <param name="name"></param>
        /// <param name="texture"></param>
        /// <returns></returns>
        uint64_t addTexture(const std::string& name, std::shared_ptr<ITexture> texture);

        /// <summary>
        ///
        /// </summary>
        /// <param name="material"></param>
        /// <returns></returns>
        uint64_t addMaterial(const Material& material);

        /// <summary>
        ///
        /// </summary>
        /// <param name="name"></param>
        /// <param name="material"></param>
        /// <returns></returns>
        uint64_t addMaterial(const std::string& name, const Material& material);

        /// <summary>
        ///
        /// </summary>
        /// <param name="modelData"></param>
        /// <returns></returns>
        uint64_t addModelData(const ModelData& modelData);

        const std::vector<std::shared_ptr<ITexture>>& getTextures() const { return _textures; }
        const std::vector<Material>& getMaterials() const { return _materials; }
        const std::vector<ModelData>& getModelData() const { return _modelData; }

        const std::vector<std::string>& getTextureNames() const { return _textureNames; }
        const std::vector<std::string>& getMaterialNames() const { return _materialNames; }

    private:
        size_t _vertices = 0;
        std::vector<uint32_t> _indices;

        std::unordered_map<std::string, GeometryData> _geometryData;


        std::vector<std::shared_ptr<ITexture>> _textures;
        std::vector<Material> _materials;

        std::vector<std::string> _textureNames;
        std::vector<std::string> _materialNames;

        std::vector<ModelData> _modelData;
    };


    /// <summary>
    ///
    /// </summary>
    class IGeometryBuilder
    {
    public:
        /// <summary>
        /// Builds and returns a Model populated with this shape's
        /// vertex/index data and the provided material.
        /// </summary>
        virtual std::shared_ptr<Geometry> build(const Material& material) const = 0;
    };
}
