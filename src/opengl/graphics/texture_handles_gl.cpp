#include "texture_handles_gl.h"
#include "memory_gl.h"

using namespace medusa;
using namespace medusa::opengl;


//
TextureHandlesGL::TextureHandlesGL()
{
    // Created directly at the fixed binding: ContextGL::createMemory never hands out index 0
    auto memory = std::make_shared<MemoryGL>(BufferType::ShaderStorage, BufferUsage::DynamicDraw, Binding);

    _handles = std::make_shared<GenericArray<uint64_t>>(memory);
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
