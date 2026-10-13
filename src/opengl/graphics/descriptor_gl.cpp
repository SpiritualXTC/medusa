#include "descriptor_gl.h"

#include <format>

#include <medusa/graphics/containers.h>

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
bool DescriptorGL::addDescription(const DType& dtype, uint32_t stride, AttributeLocation attributeLocation)
{
    GLuint index = (uint32_t)attributeLocation;

    vertexAttribPointer(index, dtype, stride, _stride);
    glEnableVertexAttribArray(index);

    _stride += dtype.size();

    return true;
}


bool DescriptorGL::addInstanceAttribute(const DType& dtype, uint32_t stride, InstanceAttributeLocation instanceAttributeLocation)
{
    GLuint index = (uint32_t)instanceAttributeLocation;

    glEnableVertexAttribArray(index);
    vertexAttribPointer(index, dtype, stride, _instanceStride); // TODO: instance ptr offset

    glVertexAttribDivisor(index, 1);

    logging::warn(fmt::format("Instance Attribute: location={} size={} elements={} offset={}", (int)instanceAttributeLocation, dtype.size(), dtype.elements(), _instanceStride));

    _instanceStride += dtype.size();

    getCheckError();


    return true;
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
