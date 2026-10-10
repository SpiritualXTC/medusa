#include "pipeline.h"

#include <medusa/renderer/pass.h>

using namespace medusa;


//
Pipeline::Pipeline()
{

}


//
Pipeline::~Pipeline()
{

}


//
bool Pipeline::addPass(std::shared_ptr<IPass> pass)
{
    if (!pass)
        return false;

    _passes.push_back(pass);

    return true;
}


//
bool Pipeline::render()
{
    // Geometry instances are updated by the view, the passes only draw them
    for (auto& pass : _passes)
        pass->render();

    return true;
}
