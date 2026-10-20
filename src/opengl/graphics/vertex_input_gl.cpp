#include "vertex_input_gl.h"

#include <format>

#include <medusa/graphics/containers.h>
#include <medusa/graphics/vertex.h>

#include <core/utilities/logging.h>

using namespace medusa;
using namespace medusa::opengl;


// Integer types use glVertexArrayAttribIFormat so values reach `in int`/`in uint` shader inputs unconverted.
static void vertexAttribFormat(GLuint vao, GLuint index, const DType& dtype, uint32_t offset)
{
    GLenum dt = mapEnum(dtype);

    if (dtype.component() == ComponentType::Float)
        glVertexArrayAttribFormat(vao, index, (GLint)dtype.elements(), dt, GL_FALSE, offset);
    else
        glVertexArrayAttribIFormat(vao, index, (GLint)dtype.elements(), dt, offset);
}


//
VertexInputGL::VertexInputGL()
{
    glCreateVertexArrays(1, &_vao);
}


//
VertexInputGL::~VertexInputGL()
{
}


//
bool VertexInputGL::addVertexBuffer(uint32_t slot, const std::shared_ptr<IMemory>& buffer, const VertexFormat& format, uint32_t divisor)
{
    glVertexArrayVertexBuffer(_vao, slot, (GLHandle)(uintptr_t)buffer->handle(), 0, format.stride());
    glVertexArrayBindingDivisor(_vao, slot, divisor);

    for (auto& a : format.attributes())
    {
        vertexAttribFormat(_vao, a.location, a.dtype, a.offset);
        glVertexArrayAttribBinding(_vao, a.location, slot);
        glEnableVertexArrayAttrib(_vao, a.location);

        _locations.insert(a.location);
    }

    getCheckError();

    return true;
}


//
bool VertexInputGL::setIndexBuffer(const std::shared_ptr<IMemory>& buffer)
{
    glVertexArrayElementBuffer(_vao, (GLHandle)(uintptr_t)buffer->handle());

    getCheckError();

    return true;
}


//
bool VertexInputGL::hasAttribute(uint32_t location) const
{
    return _locations.count(location) > 0;
}


//
bool VertexInputGL::bind()
{
    glBindVertexArray(_vao);

    return true;
}


//
bool VertexInputGL::unbind()
{
    glBindVertexArray(0);

    return true;
}


//
bool VertexInputGL::render(PrimitiveType primitiveType, size_t vertices, size_t indices, size_t instances)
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
bool VertexInputGL::renderIndirect(PrimitiveType primitiveType, std::shared_ptr<GenericArray<Indirect>> indirect)
{
    GLenum pt = mapEnum(primitiveType);

    bind();

    indirect->bind();

    glMultiDrawElementsIndirect(pt, GL_UNSIGNED_INT, nullptr, indirect->elements(), indirect->stride());

    indirect->unbind();

    unbind();

    return true;
}
