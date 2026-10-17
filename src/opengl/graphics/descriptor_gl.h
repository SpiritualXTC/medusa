#pragma once

#include <list>
#include <set>

#include <medusa/graphics/enum.h>
#include <medusa/graphics/descriptor.h>

#include <opengl/gl.h>


namespace medusa
{
    namespace opengl
    {
        class DescriptorGL : public IDescriptor
        {
        public:
            DescriptorGL();
            virtual ~DescriptorGL();

            bool addAttribute(const DType& dtype, uint32_t stride, uint32_t offset, uint32_t location, uint32_t divisor = 0) override;

            bool addVertexFormat(const VertexFormat& format, uint32_t divisor = 0) override;

            bool hasAttribute(uint32_t location) const override;

            bool bind() override;
            bool unbind() override;

            bool render(PrimitiveType primitiveType, size_t vertices, size_t indices = 0, size_t instances = 1) override;

            bool renderIndirect(PrimitiveType primitiveType, std::shared_ptr<GenericArray<Indirect>> indirect) override;

        private:
            GLHandle _vao = 0;

            std::set<uint32_t> _locations;
        };
    }
}
