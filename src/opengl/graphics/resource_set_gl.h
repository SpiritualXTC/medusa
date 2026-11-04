#pragma once

#include <medusa/graphics/resource_set.h>

#include <opengl/gl.h>


namespace medusa
{
    namespace opengl
    {
        /// <summary>
        /// Binds each buffer to its binding number with glBindBufferBase
        /// </summary>
        class ResourceSetGL : public IResourceSet
        {
        public:
            ResourceSetGL();
            virtual ~ResourceSetGL();

            void setBuffer(uint32_t binding, ShaderStage stages, const std::shared_ptr<IMemory>& memory) override;

            // Called by CommandListGL::bindResourceSet
            bool bind();

        private:
            std::map<uint32_t, std::shared_ptr<IMemory>> _buffers;
        };
    }
}
