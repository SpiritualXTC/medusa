#pragma once

#include <medusa/medusa.h>


namespace medusa
{
    /// <summary>
    ///
    /// </summary>
    class ITiming
    {
    public:
        ITiming() {}
        virtual ~ITiming() {}

        /// <summary>
        /// Frames rendered over the last second
        /// </summary>
        /// <returns></returns>
        virtual int32_t fps() const = 0;


        /// <summary>
        /// Duration of the last frame, in seconds
        /// </summary>
        /// <returns></returns>
        virtual double frametime() const = 0;
    };
}
