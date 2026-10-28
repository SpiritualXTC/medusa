#pragma once

#include <medusa/medusa.h>
#include <medusa/engine_fwd.h>
#include <medusa/containers_fwd.h>
#include <medusa/graphics_fwd.h>

namespace medusa
{
    // Forward Declarations
    //class IUniformBuffer;
    //class IStorageBuffer;


    enum class ShaderType
    {
        VertexShader = 1,
        FragmentShader = 2,
        GeometryShader = 3,
    };



    /// <summary>
    ///
    /// </summary>
    class IShader
    {
    public:
        IShader() {}
        virtual ~IShader() {}

        virtual bool attachShader(ShaderType shaderType, const std::string& filepath) = 0;
        virtual bool attachShaderFromSource(ShaderType shaderType, const std::string& source) = 0;
        virtual bool linkShader() = 0;


        /// <summary>
        /// Location of a vertex input, or -1 if the shader does not use it
        /// </summary>
        virtual int32_t attributeLocation(const std::string& name) const = 0;

        /// <summary>
        /// Names of the active vertex inputs. Built-in inputs are not included
        /// </summary>
        virtual std::vector<std::string> attributes() const = 0;
    };
}  // namespace medusa
