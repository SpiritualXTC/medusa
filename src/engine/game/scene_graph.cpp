#include "scene_graph.h"

#include <engine/utilities/logging.h>

#include <medusa/engine/context.h>

using namespace medusa;


//
SceneGraph::SceneGraph(std::shared_ptr<IContext> context)
{
    // Create the World Transform Buffer
    glm::mat4 identity = glm::identity<glm::mat4>();
    _transformBuffer = context->createArray<glm::mat4>(medusa::BufferType::ShaderStorage, medusa::BufferUsage::DynamicDraw);
    _transformBuffer->insert(identity);

    // Create the root of the scene graph
    _root = std::make_shared<ObjectComponent>(_transformBuffer);
}


//
SceneGraph::~SceneGraph()
{
}


//
bool SceneGraph::update()
{
    bool b = _root->update();

    // Resync the transform buffer
    _transformBuffer->sync();

    return b;
}
