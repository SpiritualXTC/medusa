#include "descriptor_gl.h"

#include <format>

#include <medusa/graphics/containers.h>
#include <medusa/graphics/vertex.h>

#include <core/utilities/logging.h>

using namespace medusa;
using namespace medusa::opengl;


// Integer types use glVertexAttribIPointer so values reach `in int`/`in uint` shader inputs unconverted.
// NOTE: glVertexAttribIPointer requires OpenGL 3.0 / OpenGL ES 3.0; OpenGL ES 2.0 does not support integer vertex attributes.
static void vertexAttribPointer(GLuint index, const DType& dtype, uint32_t stride, size_t offset)
{
    GLenum dt = mapEnum(dtype);

    if (dtype.component() == ComponentType::Float)
        glVertexAttribPointer(index, (GLint)dtype.elements(), dt, GL_FALSE, stride, (void*)offset);
    else
        glVertexAttribIPointer(index, (GLint)dtype.elements(), dt, stride, (void*)offset);
}


//
DescriptorGL::DescriptorGL()
{
    glGenVertexArrays(1, &_vao);
}


//
DescriptorGL::~DescriptorGL()
{
}


//
bool DescriptorGL::addAttribute(const DType& dtype, uint32_t stride, uint32_t offset, uint32_t location, uint32_t divisor)
{
    vertexAttribPointer(location, dtype, stride, offset);
    glEnableVertexAttribArray(location);

    if (divisor)
        glVertexAttribDivisor(location, divisor);

    getCheckError();

    _locations.insert(location);

    return true;
}


//
bool DescriptorGL::addVertexFormat(const VertexFormat& format, uint32_t divisor)
{
    // TODO: Should be in a base class
    for (auto& a : format.attributes())
        addAttribute(a.dtype, format.stride(), a.offset, a.location, divisor);

    return true;
}


//
bool DescriptorGL::hasAttribute(uint32_t location) const
{
    return _locations.count(location) > 0;
}


//
bool DescriptorGL::bind()
{
    glBindVertexArray(_vao);

    return true;
}


//
bool DescriptorGL::unbind()
{
    glBindVertexArray(0);

    return true;
}


//
bool DescriptorGL::render(PrimitiveType primitiveType, size_t vertices, size_t indices, size_t instances)
{
    GLenum pt = mapEnum(primitiveType);

    bind();

    if (indices)
        glDrawElementsInstanced(pt, indices, GL_UNSIGNED_INT, nullptr, instances);
    else
        glDrawArraysInstanced(pt, 0, vertices, instances);

    unbind();

    return true;
}


//
bool DescriptorGL::renderIndirect(PrimitiveType primitiveType, std::shared_ptr<GenericArray<Indirect>> indirect)
{
    GLenum pt = mapEnum(primitiveType);

    bind();

    indirect->bind();

    glMultiDrawElementsIndirect(pt, GL_UNSIGNED_INT, nullptr, indirect->elements(), indirect->stride());

    indirect->unbind();

    unbind();

    return true;
}
