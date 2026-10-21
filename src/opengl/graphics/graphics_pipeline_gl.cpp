#include "graphics_pipeline_gl.h"

#include <opengl/graphics/shader_gl.h>
#include <opengl/graphics/pipeline_state_stack_gl.h>

using namespace medusa;
using namespace medusa::opengl;


//
GraphicsPipelineGL::GraphicsPipelineGL(const GraphicsPipelineDesc& desc, std::shared_ptr<PipelineStateStackGL> pipelineStateStack)
    : _desc(desc)
    , _shaderGL(std::static_pointer_cast<ShaderGL>(desc.shader))
    , _pipelineStateStack(pipelineStateStack)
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

    _pipelineStateStack->push();
    _pipelineStateStack->apply(_desc.state);
    return true;
}


//
bool GraphicsPipelineGL::unbind()
{
    _pipelineStateStack->pop();

    _shaderGL->unbind();
    return true;
}
