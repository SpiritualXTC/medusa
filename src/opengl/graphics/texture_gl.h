#pragma once

#include <medusa/graphics/texture.h>

#include "../gl.h"

namespace medusa
{
    namespace opengl
    {
        class TextureHandlesGL;

        class TextureGL : public ITexture
        {
        public:
            /// <summary>
            /// Creates the texture and registers its bindless handle in the texture table
            /// </summary>
            TextureGL(std::weak_ptr<TextureHandlesGL> handles, const void* ptr, uint32_t width, uint32_t height, TextureFormat textureFormat, TextureUsage usage);
            virtual ~TextureGL();

            bool update(const void* ptr, uint32_t left = 0, uint32_t top = 0, uint32_t width = 0, uint32_t height = 0) override;

            uint32_t width() override { return _width; }
            uint32_t height() override { return _height; }

            TextureFormat format() const override { return _format; }
            TextureUsage usage() const override { return _usage; }

            // GL texture name, for framebuffer attachment
            GLHandle texture() const { return _texture; }


            uint32_t index() override { return _index; }


            bool setBaseMipMapLevel(int32_t baseLevel = 0) override;
            bool setMaxMipMapLevel(int32_t mipMapLevel = 1000) override;

            bool setBorderColour(float r = 0.0f, float g = 0.0f, float b = 0.0f, float a = 0.0f) override;

            bool setMinFilter(TextureMinFilter filter) override;
            bool setMagFilter(TextureMagFilter filter) override;

            bool setLODBias(float bias = 0.0f) override;
            bool setMininumLOD(float minLOD = -1000.0) override;
            bool setMaximumLOD(float maxLOD = 1000.0) override;

            bool setSwizzleR(Swizzle swizzle = Swizzle::Red) override;
            bool setSwizzleG(Swizzle swizzle = Swizzle::Green) override;
            bool setSwizzleB(Swizzle swizzle = Swizzle::Blue) override;
            bool setSwizzleA(Swizzle swizzle = Swizzle::Alpha) override;
            bool setSwizzleRGBA(Swizzle sr = Swizzle::Red, Swizzle sg = Swizzle::Green, Swizzle sb = Swizzle::Blue, Swizzle sa = Swizzle::Alpha) override;

            bool setWrapS(TextureWrapMode wrapMode = TextureWrapMode::Repeat) override;
            bool setWrapT(TextureWrapMode wrapMode = TextureWrapMode::Repeat) override;
            bool setWrapR(TextureWrapMode wrapMode = TextureWrapMode::Repeat) override;

        private:
            uint32_t _width = 0;
            uint32_t _height = 0;

            TextureFormat _format;
            TextureUsage _usage;

            GLHandle _texture = 0;
            GLuint64 _handle = 0;               // Bindless handle (64-bit), Sampled only
            uint32_t _index = (uint32_t)-1;     // Slot of _handle in the texture table, Sampled only

            std::weak_ptr<TextureHandlesGL> _handles;
        };
    }
}
