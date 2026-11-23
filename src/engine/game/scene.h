#pragma once

#include <medusa/medusa.h>
#include <medusa/engine_fwd.h>
#include <medusa/graphics_fwd.h>
#include <medusa/game_fwd.h>

#include <medusa/game/scene.h>
#include <medusa/graphics/command_list.h>

namespace medusa
{
    class Engine;

    class Geometry;
    class GeometryBuffer;
    class SceneGraph;

    class AssetCache;


    /// <summary>
    /// A level: owns its asset cache, geometry (with materials), scene graph and view
    /// </summary>
    class Scene : public IScene
    {
    public:
        Scene(std::shared_ptr<Engine> engine);
        virtual ~Scene();

        bool update(float ft) override;
        bool render(const std::shared_ptr<ICommandList>& commands) override;

        void setView(std::shared_ptr<IView> view) { _view = view; }

        // The backbuffer is cleared once per frame, before any view draws on it
        void setClearColour(const glm::vec4& colour) { _backbuffer.colour[0].colour = colour; }

        const std::weak_ptr<Engine> engine() { return _engine; }

        inline std::shared_ptr<AssetCache> getAssets() { return _assets; }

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
        /// Load a texture through the scene's asset cache
        /// </summary>
        /// <param name="assetName"></param>
        /// <returns></returns>
        std::shared_ptr<ITexture> loadTexture(const std::string& assetName);

        /// <summary>
        /// Load a model through the scene's asset cache. The mesh is added to the geometry buffer on first load
        /// </summary>
        std::shared_ptr<IModel> loadModel(const std::string& assetName);

    private:
        std::weak_ptr<Engine> _engine;

        // Declared before the view, so they are destroyed after it. The cache goes last
        std::shared_ptr<AssetCache> _assets;
        std::shared_ptr<GeometryBuffer> _geometry;
        std::shared_ptr<SceneGraph> _sceneGraph;

        std::shared_ptr<IView> _view;

        // The one backbuffer pass all views draw into
        RenderTarget _backbuffer;
    };


}
