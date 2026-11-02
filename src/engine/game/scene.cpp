#include "scene.h"

#include <medusa/engine/context.h>
#include <medusa/graphics.h>

#include <engine/engine.h>
#include <engine/game/view.h>
#include <engine/game/scene_graph.h>
#include <engine/geometry/geometry.h>
#include <engine/geometry/geometry_buffer.h>

#include <engine/resources/texture_manager.h>

using namespace medusa;

//
Scene::Scene(std::shared_ptr<Engine> engine)
    : _engine(engine)
{
    auto context = engine->context();
    auto assets = engine->assets();

    _textures = std::make_shared<TextureManager>(context, assets);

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
bool Scene::render()
{
    if (_view)
        _view->render();

    return true;
}


//
bool Scene::addGeometry(const std::string& name, const std::shared_ptr<Geometry> geometry)
{
    _geometry->loadMesh(name, geometry, _textures);

    return true;
}


//
std::shared_ptr<IModel> Scene::loadModel(const std::string& assetName)
{
    auto engine = _engine.lock();

    auto model = engine->assets()->loadModel(assetName);
    _geometry->loadMesh(assetName, model, _textures);

    return model;
}


//
bool Scene::addTexture(const std::string& name, std::shared_ptr<ITexture> texture)
{
    // Add to the Texture Manager
    _textures->addTexture(name, texture);
    return true;
}


//
std::shared_ptr<ITexture> Scene::loadTexture(const std::string& assetName)
{
    return _textures->getTexture(assetName);
}


//
std::shared_ptr<IShader> Scene::loadShader(const std::string& assetName)
{
    auto engine = _engine.lock();

    // Shaders are never cached
    return engine->assets()->loadShader(assetName);
}
