#include "renderer.h"

#include <medusa/engine/context.h>
#include <medusa/graphics/graphics_pipeline.h>
#include <medusa/graphics/shader.h>
#include <medusa/graphics/vertex_input.h>

#include <engine/utilities/logging.h>

using namespace medusa;


//
Renderer::Renderer(std::shared_ptr<IContext> context, std::shared_ptr<IShader> shader, const PipelineState& state)
    : _context(context)
    , _shader(shader)
    , _state(state)
{
    if (!_context)
        throw MedusaError("Invalid Context");
    if (!_shader)
        throw MedusaError("Invalid Shader");
}


//
Renderer::~Renderer()
{
}


//
bool Renderer::render(const std::shared_ptr<ICommandList>& commands, const ViewContext& view)
{
    return true;
}


//
void Renderer::setVertexInput(const std::shared_ptr<IVertexInput>& vertexInput, PrimitiveType topology)
{
    _vertexInput = vertexInput;
    _topology = topology;
}


//
bool Renderer::prepare(const TargetFormat& format)
{
    if (!_vertexInput)
        throw MedusaError("Renderer has no vertex input");

    GraphicsPipelineDesc desc;
    desc.shader = _shader;
    desc.vertexInput = _vertexInput;
    desc.state = _state;
    desc.topology = _topology;
    desc.format = format;

    _pipeline = _context->createGraphicsPipeline(desc);

    if (!_pipeline)
        throw MedusaError("Unable to create the graphics pipeline");

    return validate();
}


//
bool Renderer::validate() const
{
    // TODO: May move validate() to IShader, and provide a base Shader.h/.cpp
    bool provided = true;

    auto& shader = _pipeline->shader();
    auto& vertexInput = _pipeline->vertexInput();

    for (auto& input : shader->attributes())
    {
        int32_t location = shader->attributeLocation(input);

        if (location < 0 || !vertexInput->hasAttribute((uint32_t)location))
        {
            logging::warn("Shader input `{}` is not provided by the vertex input", input);
            provided = false;
        }
    }

    return provided;
}
