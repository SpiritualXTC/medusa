#pragma once

#include <medusa/medusa.h>
#include <medusa/graphics_fwd.h>
#include <medusa/renderer_fwd.h>
#include <medusa/containers_fwd.h>

#include <medusa/renderer/pipeline.h>

namespace medusa
{
    // Generic Pipeline
    class Pipeline : public IPipeline
    {
    public:
        Pipeline();
        virtual ~Pipeline();

        bool addPass(std::shared_ptr<IPass> pass);

        bool render() override;

    private:
        std::vector<std::shared_ptr<IPass>> _passes;
    };
}
