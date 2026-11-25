#include "texture_gl.h"

#include <engine/utilities/logging.h>

#include "texture_handles_gl.h"

using namespace medusa;
using namespace medusa::opengl;


//
TextureGL::TextureGL(std::weak_ptr<TextureHandlesGL> handles, const void* ptr, uint32_t width, uint32_t height, TextureFormat textureFormat, TextureUsage usage)
    : _width(width)
    , _height(height)
    , _format(textureFormat)
    , _usage(usage)
    , _handles(handles)
{
    GLenum internalFormat = mapEnum(textureFormat);
    GLenum format = GL_RGBA;
    GLenum dataType = GL_UNSIGNED_BYTE;

    // Render targets aren't mipmapped: nothing regenerates the chain after rendering
    bool renderTarget = usage & TextureUsage::RenderTarget;

    if (width == 0 || height == 0)
        throw MedusaError("Invalid Texture Size");

    GLsizei mipMapLevels = renderTarget ? 1 : (GLsizei)std::bit_width((std::max)(width, height));  // floor(log2(n)) + 1

    // Create 2D Texture
    glCreateTextures(GL_TEXTURE_2D, 1, &_texture);
    glTextureStorage2D(_texture, mipMapLevels, internalFormat, width, height);

    logging::debug(fmt::format("Allocate Texture: {}x{}", _width, _height));

    // Sampler state is fixed once the bindless handle exists
    setMagFilter(TextureMagFilter::Linear);
    setMinFilter(renderTarget ? TextureMinFilter::Linear : TextureMinFilter::LinearMipMapLinear);

    setWrapS(TextureWrapMode::ClampToEdge);
    setWrapT(TextureWrapMode::ClampToEdge);
    //setWrapR(TextureWrapMode::ClampToEdge);

    // Associate with initial data
    if (ptr && !isDepth(textureFormat))
    {
        glTextureSubImage2D(_texture, 0, 0, 0, width, height, format, dataType, ptr);
        glGenerateTextureMipmap(_texture);
    }

    // Only sampled textures get a bindless handle and a slot in the texture table
    if (usage & TextureUsage::Sampled)
    {
        _handle = glGetTextureHandleARB(_texture);
        glMakeTextureHandleResidentARB(_handle);

        if (auto table = _handles.lock())
            _index = table->insert(_handle);
    }
}


//
TextureGL::~TextureGL()
{
    if (_index != (uint32_t)-1)
        if (auto table = _handles.lock())
            table->erase(_index);

    if (_texture)
    {
        if (_handle)
            glMakeTextureHandleNonResidentARB(_handle);
        glDeleteTextures(1, &_texture);
    }
    _texture = 0;
}


//
bool TextureGL::update(const void* ptr, uint32_t left, uint32_t top, uint32_t width, uint32_t height)
{
    if (width == 0)
        width = _width;
    if (height == 0)
        height = _height;

    if (left + width > _width || _width == 0)
        throw MedusaError("Invalid Width");
    if (top + height > _height || _height == 0)
        throw MedusaError("Invalid Height");

    logging::debug(fmt::format("Copy Texture: {}x{}", _width, _height));

    GLenum format = GL_RGBA;
    GLenum data_type = GL_UNSIGNED_BYTE;

    glTextureSubImage2D(_texture, 0, left, top, width, height, format, data_type, ptr);
    glGenerateTextureMipmap(_texture);

    return true;
}


//
bool TextureGL::setBaseMipMapLevel(int32_t baseLevel)
{
    glTextureParameteri(_texture, GL_TEXTURE_BASE_LEVEL, baseLevel);
    return getCheckError() == GLEW_OK;
}


//
bool TextureGL::setMaxMipMapLevel(int32_t baseLevel)
{
    glTextureParameteri(_texture, GL_TEXTURE_MAX_LEVEL, baseLevel);
    return getCheckError() == GLEW_OK;
}


//
bool TextureGL::setBorderColour(float r, float g, float b, float a)
{
    GLfloat rgba[4] = { r, g, b, a };
    glTextureParameterfv(_texture, GL_TEXTURE_BORDER_COLOR, &rgba[0]);

    return getCheckError() == GLEW_OK;
}


//
bool TextureGL::setLODBias(float bias)
{
    glTextureParameterf(_texture, GL_TEXTURE_LOD_BIAS, bias);
    return getCheckError() == GLEW_OK;
}


//
bool TextureGL::setMinFilter(TextureMinFilter filter)
{
    GLenum minFilter = mapEnum(filter);
    glTextureParameteri(_texture, GL_TEXTURE_MIN_FILTER, minFilter);
    return getCheckError() == GLEW_OK;
}


//
bool TextureGL::setMagFilter(TextureMagFilter filter)
{
    GLenum maxFilter = mapEnum(filter);
    glTextureParameteri(_texture, GL_TEXTURE_MAG_FILTER, maxFilter);
    return getCheckError() == GLEW_OK;
}


//
bool TextureGL::setMininumLOD(float minLOD)
{
    glTextureParameterf(_texture, GL_TEXTURE_MIN_LOD, minLOD);
    return getCheckError() == GLEW_OK;
}


//
bool TextureGL::setMaximumLOD(float maxLOD)
{
    glTextureParameterf(_texture, GL_TEXTURE_MAX_LOD, maxLOD);
    return getCheckError() == GLEW_OK;
}


//
bool TextureGL::setSwizzleR(Swizzle swizzle)
{
    GLenum swizzleR = mapEnum(swizzle);
    glTextureParameteri(_texture, GL_TEXTURE_SWIZZLE_R, swizzleR);
    return getCheckError() == GLEW_OK;
}


//
bool TextureGL::setSwizzleG(Swizzle swizzle)
{
    GLenum swizzleG = mapEnum(swizzle);
    glTextureParameteri(_texture, GL_TEXTURE_SWIZZLE_G, swizzleG);
    return getCheckError() == GLEW_OK;
}


//
bool TextureGL::setSwizzleB(Swizzle swizzle)
{
    GLenum swizzleB = mapEnum(swizzle);
    glTextureParameteri(_texture, GL_TEXTURE_SWIZZLE_B, swizzleB);
    return getCheckError() == GLEW_OK;
}


//
bool TextureGL::setSwizzleA(Swizzle swizzle)
{
    GLenum swizzleA = mapEnum(swizzle);
    glTextureParameteri(_texture, GL_TEXTURE_SWIZZLE_A, swizzleA);
    return getCheckError() == GLEW_OK;
}


//
bool TextureGL::setSwizzleRGBA(Swizzle sr, Swizzle sg, Swizzle sb, Swizzle sa)
{
    GLenum swizzleRGBA[4] = { mapEnum(sr), mapEnum(sg), mapEnum(sb), mapEnum(sa) };

    glTextureParameterIuiv(_texture, GL_TEXTURE_SWIZZLE_RGBA, &swizzleRGBA[0]);
    return getCheckError() == GLEW_OK;
}


//
bool TextureGL::setWrapS(TextureWrapMode wrapMode)
{
    GLenum wrap = mapEnum(wrapMode);
    glTextureParameteri(_texture, GL_TEXTURE_WRAP_S, wrap);
    return getCheckError() == GLEW_OK;
}


//
bool TextureGL::setWrapT(TextureWrapMode wrapMode)
{
    GLenum wrap = mapEnum(wrapMode);
    glTextureParameteri(_texture, GL_TEXTURE_WRAP_T, wrap);
    return getCheckError() == GLEW_OK;
}


//
bool TextureGL::setWrapR(TextureWrapMode wrapMode)
{
    GLenum wrap = mapEnum(wrapMode);
    glTextureParameteri(_texture, GL_TEXTURE_WRAP_R, wrap);
    return getCheckError() == GLEW_OK;
}
