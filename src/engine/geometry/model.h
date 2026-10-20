#pragma once

#include <medusa/medusa.h>
#include <medusa/graphics/model.h>
#include <medusa/graphics/material.h>


#include <engine/geometry/geometry.h>



namespace medusa
{
    class Model : public IModel
    {
    public:
        Model();
        Model(std::shared_ptr<Geometry> geometry);
        virtual ~Model();

        const std::vector<std::shared_ptr<ITexture>>& getTextures() const override { return _textures; }
        const std::vector<Material>& getMaterials() const override { return _materials; }
        const std::vector<ModelData>& getModelData() const override { return _modelData; }

        const std::vector<std::string>& getTextureNames() const override { return _textureNames; }
        const std::vector<std::string>& getMaterialNames() const override { return _materialNames; }


        const std::vector<ModelVertex>& getVertices() const override { return _vertices; }
        const std::vector<uint32_t>& getIndices() const override { return _indices; }

    private:
        std::vector<ModelVertex> _vertices;
        std::vector<uint32_t> _indices;

        std::vector<std::shared_ptr<ITexture>> _textures;
        std::vector<Material> _materials;

        std::vector<std::string> _textureNames;
        std::vector<std::string> _materialNames;

        std::vector<ModelData> _modelData;
    };
}
