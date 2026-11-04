#pragma once

#include <medusa/graphics/command_list.h>

namespace medusa
{
    /// <summary>
    /// What a view passes down to its render passes and renderers
    /// </summary>
    struct ViewContext
    {
        Rect viewport; // Pixels
    };
}
