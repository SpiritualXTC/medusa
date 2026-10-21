#include "graphics_pipeline_gl.h"

#include <opengl/graphics/shader_gl.h>
#include <opengl/graphics/pipeline_state_gl.h>

using namespace medusa;
using namespace medusa::opengl;


//
GraphicsPipelineGL::GraphicsPipelineGL(const GraphicsPipelineDesc& desc, std::shared_ptr<PipelineStateGL> pipelineStateGL)
    : _desc(desc)
    , _shaderGL(std::static_pointer_cast<ShaderGL>(desc.shader))
    , _pipelineStateGL(pipelineStateGL)
{
    if (!_shaderGL)
        throw MedusaError("Invalid Shader");
}


//
GraphicsPipelineGL::~GraphicsPipelineGL()
{
}


//
bool GraphicsPipelineGL::bind()
{
    _shaderGL->bind();

    _pipelineStateGL->push();
    _pipelineStateGL->apply(_desc.state);
    return true;
}


//
bool GraphicsPipelineGL::unbind()
{
    _pipelineStateGL->pop();

    _shaderGL->unbind();
    return true;
}
