#include "texture_handles_gl.h"
#include "memory_gl.h"

#include <medusa/graphics/binding.h>

using namespace medusa;
using namespace medusa::opengl;


//
TextureHandlesGL::TextureHandlesGL()
{
    auto memory = std::make_shared<MemoryGL>(BufferType::ShaderStorage, BufferUsage::DynamicDraw);

    _handles = std::make_shared<GenericArray<uint64_t>>(memory);

    // Bound once: growing the array reallocates the same buffer object, so the binding stays valid
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, binding::Textures, (GLHandle)memory->handle());
}


//
TextureHandlesGL::~TextureHandlesGL()
{
}


//
uint32_t TextureHandlesGL::insert(GLuint64 handle)
{
    return (uint32_t)_handles->insert(handle);
}


//
void TextureHandlesGL::erase(uint32_t index)
{
    _handles->erase(index);
}
