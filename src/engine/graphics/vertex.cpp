#include <medusa/graphics/vertex.h>

#include <medusa/graphics/descriptor.h>

using namespace medusa;

// TODO: This file needs to be removed once describe() is refactored to a more appropriate spot


//
void VertexFormat::describe(IDescriptor& desc, uint32_t divisor) const
{
    for (auto& a : _attributes)
        desc.addAttribute(a.dtype, _stride, a.offset, a.location, divisor);
}
