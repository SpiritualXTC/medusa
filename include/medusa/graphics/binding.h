#pragma once

#include <medusa/medusa.h>


namespace medusa
{
    /// <summary>
    /// Fixed buffer binding numbers, matching the `binding = N` declared in the shaders.
    /// One range for Uniform and ShaderStorage blocks, grouped by how often they change.
    /// </summary>
    namespace binding
    {
        // Context
        constexpr uint32_t Textures = 0;

        // Pass
        constexpr uint32_t Camera = 1;

        // Scene
        constexpr uint32_t Matrix = 2;
        constexpr uint32_t Material = 3;

        // Text
        constexpr uint32_t Glyphs = 16;
        constexpr uint32_t Texts = 17;
        constexpr uint32_t Characters = 18;
    }
}
