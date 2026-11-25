#pragma once

#include <medusa/medusa.h>
#include <medusa/math.h>

#include <medusa/graphics/shader.h>

#include "../gl.h"

namespace medusa
{
    namespace opengl
    {
        class ShaderGL : public IShader
        {
        public:
            ShaderGL();
            virtual ~ShaderGL();

            bool attachShader(ShaderType shaderType, const std::string& filepath) override;
            bool attachShaderFromSource(ShaderType shaderType, const std::string& source) override;
            bool linkShader() override;

            const inline GLHandle handle() const { return _handle; }


            bool bind();
            bool unbind();

            int32_t attributeLocation(const std::string& name) const override;
            std::vector<std::string> attributes() const override;

        private:
            GLHandle _handle = 0;

            // TODO: This should be improved by passing a vector of IShaderSource to linkProgram, and dropping the attach() calls.
            //  Refactor alongside another backend
            std::vector<GLHandle> _shaderHandles;
        };
    }
}
