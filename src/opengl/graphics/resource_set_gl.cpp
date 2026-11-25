#include "resource_set_gl.h"

#include <medusa/graphics/memory.h>

using namespace medusa;
using namespace medusa::opengl;


//
ResourceSetGL::ResourceSetGL()
{
}


//
ResourceSetGL::~ResourceSetGL()
{
}


//
void ResourceSetGL::setBuffer(uint32_t binding, ShaderStage stages, const std::shared_ptr<IMemory>& memory)
{
    if (memory->type() != BufferType::Uniform && memory->type() != BufferType::ShaderStorage)
        throw MedusaError("Invalid buffer type to bind");

    _buffers[binding] = memory;
}


//
bool ResourceSetGL::bind()
{
    // The handle is read at bind time, so a reallocated buffer is picked up
    for (auto& [binding, memory] : _buffers)
        glBindBufferBase(mapEnum(memory->type()), binding, (GLHandle)memory->handle());

    return true;
}
