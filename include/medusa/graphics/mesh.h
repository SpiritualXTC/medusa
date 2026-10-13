#pragma once

#include <medusa/medusa.h>
#include <medusa/graphics_fwd.h>

namespace medusa
{
    /// <summary>
    /// References a Mesh used for batch rendering
    /// </summary>
    class IMeshReference
    {
    public:
        IMeshReference() {}
        virtual ~IMeshReference() {}

        virtual void pushInstance(size_t transformIndex) = 0;
        virtual void popInstance(size_t transformIndex) = 0;

        virtual size_t instances() const = 0;

    private:
    };
}
