#pragma once

#include <medusa/medusa.h>


namespace medusa
{
    /// <summary>
    /// An ordered list of renderers drawing into one target (the backbuffer, for now)
    /// </summary>
    class IRenderPass
    {
    public:
        IRenderPass() {}
        virtual ~IRenderPass() {}

        virtual bool render() = 0;
    };

} //namespace medusa
