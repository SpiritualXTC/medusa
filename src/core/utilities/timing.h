#pragma once

#include <chrono>

#include <boost/signals2/signal.hpp>

#include <medusa/engine/timing.h>

namespace medusa
{
    // TODO: This should not be in core
    class Timing : public ITiming
    {
    public:
        typedef std::chrono::high_resolution_clock CHRONO;
        typedef boost::signals2::signal<void(int)> OnSecond;

    public:
        //
        Timing();

        //
        virtual ~Timing();

        //
        void update();

        //
        int32_t fps() const override { return _fps; }

        //
        double frametime() const override { return _frametime; }

        // TODO: Expose through ITiming via subscribe/unsubscribe methods rather than the raw signal
        OnSecond onSecond;

    private:
        int32_t _fps = 0;
        double _frametime = 0.0;


        int32_t _frame = 0;
        double _timing = 0.0;

        CHRONO::time_point _last;

    };
}
