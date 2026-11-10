#pragma once

/*
    graphics_fwd.h

    Forward declarations for all graphics interfaces
    Also includes the basic types
*/

#include <medusa/graphics/enum.h>

namespace medusa
{
    class IShader;
    class IModel;

    class IVertexInput;
    class IGraphicsPipeline;
    class IResourceSet;
    class ICommandList;
    class ITexture;

    class VertexFormat;

    struct TargetFormat;

    class IFont;

    class Material;
}  // namespace medusa
