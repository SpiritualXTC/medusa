#pragma once

#include <medusa/medusa.h>
#include <medusa/math.h>
#include <medusa/engine_fwd.h>
#include <medusa/graphics_fwd.h>

namespace medusa
{
    /// <summary>
    /// What happens to an attachment's contents when a pass begins
    /// </summary>
    enum class LoadOp
    {
        Load,
        Clear,
        DontCare,
    };


    /// <summary>
    /// What happens to an attachment's contents when a pass ends
    /// </summary>
    enum class StoreOp
    {
        Store,
        DontCare,
    };


    /// <summary>
    /// Rectangle in pixels
    /// </summary>
    struct Rect
    {
        int32_t x = 0;
        int32_t y = 0;
        uint32_t width = 0;
        uint32_t height = 0;
    };


    /// <summary>
    /// One attachment of a render target, with its load/store ops and clear values
    /// </summary>
    struct Attachment
    {
        std::shared_ptr<ITexture> texture; // null = backbuffer
        LoadOp load = LoadOp::Load;
        StoreOp store = StoreOp::Store;

        glm::vec4 colour{ 0.0f };          // Colour clear value
        float depth = 1.0f;                // Depth clear value
        uint32_t stencil = 0;              // Stencil clear value
    };


    /// <summary>
    /// The attachments a render pass draws into
    /// </summary>
    struct RenderTarget
    {
        std::vector<Attachment> colour;
        std::optional<Attachment> depth;   // Depth + stencil
    };


    /// <summary>
    /// Records the commands of a frame. Rendering happens between beginRendering() and endRendering();
    /// other commands (resource sets, and later compute dispatches and barriers) may also sit outside a pass
    /// </summary>
    class ICommandList
    {
    public:
        ICommandList() {}
        virtual ~ICommandList() {}

        /// <summary>
        /// Begin rendering into the target, applying each attachment's load op inside the area
        /// </summary>
        virtual void beginRendering(const RenderTarget& target, const Rect& area) = 0;

        /// <summary>
        /// End rendering, applying each attachment's store op
        /// </summary>
        virtual void endRendering() = 0;


        virtual void setViewport(const Rect& rect) = 0;
        virtual void setScissor(const Rect& rect) = 0;


        /// <summary>
        /// Binds the pipeline, with its vertex input. Draws use its topology
        /// </summary>
        virtual void bindPipeline(const std::shared_ptr<IGraphicsPipeline>& pipeline) = 0;

        /// <summary>
        /// Binds every buffer of the set. GL ignores stages; Vulkan bakes them into the set layout; Metal binds once per stage
        /// </summary>
        virtual void bindResourceSet(const std::shared_ptr<IResourceSet>& resourceSet) = 0;


        virtual void draw(uint32_t vertexCount, uint32_t instanceCount = 1, uint32_t firstVertex = 0, uint32_t firstInstance = 0) = 0;

        virtual void drawIndexed(uint32_t indexCount, uint32_t instanceCount = 1, uint32_t firstIndex = 0, int32_t baseVertex = 0, uint32_t firstInstance = 0) = 0;

        /// <summary>
        /// One indexed draw per Indirect entry in the buffer
        /// </summary>
        virtual void drawIndexedIndirect(const std::shared_ptr<IMemory>& buffer, uint32_t drawCount, size_t offset = 0) = 0;
    };
}
