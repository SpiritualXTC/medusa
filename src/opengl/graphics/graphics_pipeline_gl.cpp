#include "graphics_pipeline_gl.h"

#include <opengl/graphics/shader_gl.h>
#include <opengl/graphics/vertex_input_gl.h>

using namespace medusa;
using namespace medusa::opengl;


//
GraphicsPipelineGL::GraphicsPipelineGL(const GraphicsPipelineDesc& desc)
    : _desc(desc)
    , _shaderGL(std::static_pointer_cast<ShaderGL>(desc.shader))
    , _vertexInputGL(std::static_pointer_cast<VertexInputGL>(desc.vertexInput))
{
    if (!_shaderGL)
        throw MedusaError("Invalid Shader");
    if (!_vertexInputGL)
        throw MedusaError("Invalid Vertex Input");
}


//
GraphicsPipelineGL::~GraphicsPipelineGL()
{
}
