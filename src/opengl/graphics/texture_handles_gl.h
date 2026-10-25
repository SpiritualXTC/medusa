// src/opengl/graphics/texture_handles_gl.h
#pragma once

#include <medusa/medusa.h>
#include <medusa/graphics/containers.h>

#include "../gl.h"


namespace medusa
{
    namespace opengl
    {
        /// <summary>
        /// Table of bindless texture handles, indexed by ITexture::index().
        /// Shaders read it as the "Textures" SSBO at a fixed binding.
        /// </summary>
        class TextureHandlesGL
        {
        public:
            static constexpr GLuint Binding = 0;

            TextureHandlesGL();
            ~TextureHandlesGL();

            /// <summary>
            /// Adds a resident bindless handle, returning its index
            /// </summary>
            uint32_t insert(GLuint64 handle);

            /// <summary>
            /// Frees the index for reuse
            /// </summary>
            void erase(uint32_t index);

        private:
            std::shared_ptr<GenericArray<uint64_t>> _handles;
        };

    }  // namespace opengl
}  // namespace medusa
