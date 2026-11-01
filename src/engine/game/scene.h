#pragma once

#include <medusa/medusa.h>
#include <medusa/game_fwd.h>

#include <medusa/game/scene.h>

namespace medusa
{
    /// <summary>
    ///
    /// </summary>
    class Scene : public IScene
    {
    public:
        Scene(std::shared_ptr<IView> view);
        virtual ~Scene();

        bool update(float ft) override;
        bool render() override;

    private:
        std::shared_ptr<IView> _view;
    };


}
