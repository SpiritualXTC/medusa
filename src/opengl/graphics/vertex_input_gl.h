#pragma once

#include <list>
#include <set>

#include <medusa/graphics/enum.h>
#include <medusa/graphics/vertex_input.h>

#include <opengl/gl.h>


namespace medusa
{
    namespace opengl
    {
        class VertexInputGL : public IVertexInput
        {
        public:
            VertexInputGL();
            virtual ~VertexInputGL();

            bool addVertexBuffer(uint32_t slot, const std::shared_ptr<IMemory>& buffer, const VertexFormat& format, uint32_t divisor = 0) override;

            bool setIndexBuffer(const std::shared_ptr<IMemory>& buffer) override;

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
