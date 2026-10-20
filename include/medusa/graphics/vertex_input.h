#pragma once

#include <medusa/medusa.h>
#include <medusa/data_type.h>
#include <medusa/graphics_fwd.h>

#include <medusa/graphics/enum.h>
#include <medusa/graphics/memory.h>
#include <medusa/graphics/shader.h>


namespace medusa
{
    struct Indirect
    {
        uint32_t count;
        uint32_t instanceCount;
        uint32_t firstIndex;
        uint32_t baseVertex;
        uint32_t baseInstance;
    };


    class IVertexInput
    {
    public:
        IVertexInput() {}
        virtual ~IVertexInput() {}


        /// <summary>
        /// Use the buffer at this slot as vertex input, with every attribute of the format at its layout location. divisor = 1 for per-instance data
        /// </summary>
        virtual bool addVertexBuffer(uint32_t slot, const std::shared_ptr<IMemory>& buffer, const VertexFormat& format, uint32_t divisor = 0) = 0;

        /// <summary>
        /// Index buffer (uint32 indices) used by render() and renderIndirect()
        /// </summary>
        virtual bool setIndexBuffer(const std::shared_ptr<IMemory>& buffer) = 0;

        /// <summary>
        /// True if an attribute has been added at this location
        /// </summary>
        virtual bool hasAttribute(uint32_t location) const = 0;


        virtual bool bind() = 0;
        virtual bool unbind() = 0;

        virtual bool render(PrimitiveType primitiveType, size_t vertices, size_t indices = 0, size_t instances = 1) = 0;

        virtual bool renderIndirect(PrimitiveType primitiveType, std::shared_ptr<GenericArray<Indirect>> indirect) = 0;

    private:
    };
}
