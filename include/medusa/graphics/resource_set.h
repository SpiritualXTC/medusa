#pragma once

#include <medusa/medusa.h>
#include <medusa/engine_fwd.h>


namespace medusa
{
    /// <summary>
    /// Shader stages that read a resource. Combine with |
    /// </summary>
    enum class ShaderStage
    {
        None = 0,
        Vertex = 1 << 0,
        Fragment = 1 << 1,
        Compute = 1 << 2,
    };

    inline constexpr ShaderStage operator|(ShaderStage a, ShaderStage b)
    {
        return static_cast<ShaderStage>(static_cast<int>(a) | static_cast<int>(b));
    }

    inline constexpr ShaderStage operator&(ShaderStage a, ShaderStage b)
    {
        return static_cast<ShaderStage>(static_cast<int>(a) & static_cast<int>(b));
    }


    /// <summary>
    /// Buffers bound together at the fixed binding numbers declared in the shaders (see binding.h)
    /// </summary>
    class IResourceSet
    {
    public:
        IResourceSet() {}
        virtual ~IResourceSet() {}

        /// <summary>
        /// Sets the Uniform or ShaderStorage buffer at a binding
        /// </summary>
        /// <param name="binding">Binding number declared in the shaders</param>
        /// <param name="stages">Stages that read the buffer</param>
        /// <param name="memory"></param>
        virtual void setBuffer(uint32_t binding, ShaderStage stages, const std::shared_ptr<IMemory>& memory) = 0;

        // GL ignores stages; Vulkan bakes them into the set layout; Metal binds once per stage
        virtual bool bind() = 0;
    };
}
