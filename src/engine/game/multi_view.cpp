#include "view.h"

#include <engine/utilities/logging.h>

using namespace medusa;


//
MultiView::MultiView()
{
}


//
MultiView::~MultiView()
{
}


//
bool MultiView::addView(std::shared_ptr<IView> view)
{
    _views.push_back(view);
    return true;
}


//
bool MultiView::resize(uint32_t width, uint32_t height)
{
    bool b = true;
    for (auto& v : _views)
        b &= v->resize(width, height);

    return b;
}



//
bool MultiView::prepare(const std::shared_ptr<ICommandList>& commands)
{
    bool b = true;

    for (auto& v : _views)
        b &= v->prepare(commands);

    return b;
}


// Every view draws into the one backbuffer pass, each inside its own rect
bool MultiView::render(const std::shared_ptr<ICommandList>& commands)
{
    bool b = true;

    for (auto& v : _views)
        b &= v->render(commands);

    return b;
}
