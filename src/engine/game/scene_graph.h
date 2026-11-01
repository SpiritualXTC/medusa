#pragma once

#include <medusa/game/scene_graph.h>
#include <engine/game/objects/entity.h>
#include <medusa/graphics/containers.h>

#include <engine/game/components/object_component.h>

namespace medusa
{
    class SceneManager;

    class SceneGraph : public ISceneGraph, public IComponentContainer
    {
    public:
        SceneGraph(std::shared_ptr<SceneManager> manager);
        virtual ~SceneGraph();

        bool update() override;

        // Facade into the IComponentContainer
        inline bool hasComponent(const std::string& name) override { return _root->hasComponent(name); }
        bool addComponent(const std::string& name, std::shared_ptr<IComponent> component) override { return _root->addComponent(name, component); }
        std::shared_ptr<IComponent> getComponent(const std::string& name) override { return _root->getComponent(name); }
        bool removeComponent(const std::string& name) override { return _root->removeComponent(name); }

        inline std::shared_ptr<TransformBuffer> getTransformBuffer() { return _transformBuffer; }

    private:
        std::shared_ptr<SceneManager> _manager;


        std::shared_ptr<TransformBuffer> _transformBuffer;

        std::shared_ptr<ObjectComponent> _root;
    };
}
