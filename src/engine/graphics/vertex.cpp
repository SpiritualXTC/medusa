#include <medusa/graphics/vertex.h>

#include <medusa/graphics/descriptor.h>
#include <medusa/graphics/shader.h>

#include <core/utilities/logging.h>

using namespace medusa;

// TODO: This file needs to be removed once describe() is refactored to a more appropriate spot


//
void VertexFormat::describe(IDescriptor& desc, const IShader& shader, uint32_t divisor) const
{
    for (auto& a : _attributes)
    {
        int32_t location = shader.attributeLocation(std::string(a.name));

        // Not used by this shader
        if (location < 0)
            continue;

        desc.addAttribute(a.dtype, _stride, a.offset, (uint32_t)location, divisor);
    }
}
