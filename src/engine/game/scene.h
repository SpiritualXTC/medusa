#pragma once

#include <medusa/medusa.h>
#include <medusa/engine_fwd.h>
#include <medusa/graphics_fwd.h>
#include <medusa/game_fwd.h>

#include <medusa/game/scene.h>

namespace medusa
{
    class Engine;

    class Geometry;
    class GeometryBuffer;
    class SceneGraph;

    class TextureManager;


    /// <summary>
    /// A level: owns its textures, geometry (with materials), scene graph and view
    /// </summary>
    class Scene : public IScene
    {
    public:
        Scene(std::shared_ptr<Engine> engine);
        virtual ~Scene();

        bool update(float ft) override;
        bool render() override;

        void setView(std::shared_ptr<IView> view) { _view = view; }

        const std::weak_ptr<Engine> engine() { return _engine; }

        inline std::shared_ptr<TextureManager> getTextures() { return _textures; }
        inline const std::shared_ptr<TextureManager> getTextures() const { return _textures; }

        inline std::shared_ptr<GeometryBuffer> getGeometryBuffer() { return _geometry; }

        inline std::shared_ptr<SceneGraph> getSceneGraph() { return _sceneGraph; }

        bool addGeometry(const std::string& name, const std::shared_ptr<Geometry> geometry);


        /// <summary>
        ///
        /// </summary>
        /// <param name="assetName"></param>
        /// <returns></returns>
        std::shared_ptr<IShader> loadShader(const std::string& assetName);

        /// <summary>
        /// Load a texture via the assets repository, and add to the manager
        /// </summary>
        /// <param name="assetName"></param>
        /// <returns></returns>
        std::shared_ptr<ITexture> loadTexture(const std::string& assetName);

        /// <summary>
        /// Load a model via the assets repository
        /// </summary>
        std::shared_ptr<IModel> loadModel(const std::string& assetName);

        /// <summary>
        /// Add a texture to the manager
        /// </summary>
        /// <param name="name"></param>
        /// <param name="texture"></param>
        /// <returns></returns>
        bool addTexture(const std::string& name, std::shared_ptr<ITexture> texture);

    private:
        std::weak_ptr<Engine> _engine;

        // Declared before the view, so they are destroyed after it
        std::shared_ptr<TextureManager> _textures;
        std::shared_ptr<GeometryBuffer> _geometry;
        std::shared_ptr<SceneGraph> _sceneGraph;

        std::shared_ptr<IView> _view;
    };


}
