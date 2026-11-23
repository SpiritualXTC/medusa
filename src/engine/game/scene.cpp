#include "scene.h"

#include <medusa/engine/context.h>
#include <medusa/engine/window.h>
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

    // Cleared once per frame: views draw into their own rects of it
    _backbuffer.colour.push_back({ .load = LoadOp::Clear, .colour = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f) });
    _backbuffer.depth = Attachment{ .load = LoadOp::Clear, .depth = 1.0f };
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
    if (!_view)
        return true;

    auto engine = _engine.lock();
    if (!engine)
        return false;

    // Uploads and offscreen passes first, outside any pass
    _view->prepare(commands);

    // Then one backbuffer pass for every view
    glm::ivec2 size = engine->window()->getDisplaySize();

    commands->beginRendering(_backbuffer, { 0, 0, (uint32_t)size.x, (uint32_t)size.y });

    _view->render(commands);

    commands->endRendering();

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
