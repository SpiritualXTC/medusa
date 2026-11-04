#include "scene.h"

#include <medusa/engine/context.h>
#include <medusa/graphics.h>

#include <engine/engine.h>
#include <engine/game/view.h>
#include <engine/game/scene_graph.h>
#include <engine/geometry/geometry.h>
#include <engine/geometry/geometry_buffer.h>

#include <engine/resources/asset_cache.h>

using namespace medusa;

//
Scene::Scene(std::shared_ptr<Engine> engine)
    : _engine(engine)
{
    auto context = engine->context();

    // Level assets load from the manager, not the core cache, so they are freed with the scene
    _assets = std::make_shared<AssetCache>(engine->assetManager());

    // Create Geometry Buffer (owns the materials)
    _geometry = std::make_shared<GeometryBuffer>(context);

    // Create Scene Graph
    _sceneGraph = std::make_shared<SceneGraph>(context);
}


//
Scene::~Scene()
{
}


//
bool Scene::update(float ft)
{
    return _sceneGraph->update();
}


//
bool Scene::render(const std::shared_ptr<ICommandList>& commands)
{
    if (_view)
        _view->render(commands);

    return true;
}


//
bool Scene::addGeometry(const std::string& name, const std::shared_ptr<Geometry> geometry)
{
    _geometry->loadMesh(name, geometry);

    return true;
}


//
std::shared_ptr<IModel> Scene::loadModel(const std::string& assetName)
{
    auto model = _assets->loadModel(assetName);

    // Only the first load adds the mesh
    if (model && !_geometry->hasMesh(assetName))
        _geometry->loadMesh(assetName, model);

    return model;
}


//
std::shared_ptr<ITexture> Scene::loadTexture(const std::string& assetName)
{
    return _assets->loadTexture(assetName);
}


//
std::shared_ptr<IShader> Scene::loadShader(const std::string& assetName)
{
    return _assets->loadShader(assetName);
}
