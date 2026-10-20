#include "pass.h"

#include <core/utilities/logging.h>

#include <medusa/graphics/shader.h>
#include <medusa/graphics/vertex_input.h>

using namespace medusa;


//
Pass::Pass(std::shared_ptr<IShader> shader)
    : _shader(shader)
{
}


//
Pass::~Pass()
{
}


//
bool Pass::render()
{
    return true;
}


//
bool Pass::validate(const std::shared_ptr<IVertexInput>& vertexInput) const
{
    // TODO: May move validate() to IShader, and provide a base Shader.h/.cpp
    bool provided = true;

    for (auto& input : _shader->attributes())
    {
        int32_t location = _shader->attributeLocation(input);

        if (location < 0 || !vertexInput->hasAttribute((uint32_t)location))
        {
            logging::warn("Shader input `{}` is not provided by the vertex input", input);
            provided = false;
        }
    }

    return provided;
}
