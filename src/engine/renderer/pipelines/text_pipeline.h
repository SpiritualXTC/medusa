#pragma once

#include <medusa/medusa.h>
#include <medusa/engine_fwd.h>
#include <medusa/graphics_fwd.h>
#include <medusa/renderer_fwd.h>
#include <medusa/containers_fwd.h>

#include <medusa/renderer/pipeline.h>


namespace medusa
{
    /// <summary>
    /// Per-text data uploaded to the "Texts" SSBO (std430). One per drawText() call
    /// </summary>
    struct TextGPU
    {
        glm::mat4 transform;    // Em space -> world. Size is the scale component
        glm::vec4 colour;
    };


    /// <summary>
    /// Per-character data uploaded to the "Characters" SSBO (std430). One per visible glyph
    /// </summary>
    struct CharacterGPU
    {
        glm::vec2 position;     // Pen position relative to the text origin (em, Y-down)
        uint32_t glyph;         // Index into the "Glyphs" SSBO
        uint32_t text;          // Index into the "Texts" SSBO
    };


    /// <summary>
    /// Batches all text drawn with a single font during a frame into one draw call per pass
    /// </summary>
    class TextPipeline : public IPipeline
    {
    public:
        TextPipeline(std::shared_ptr<IContext> context, std::shared_ptr<IFont> font, std::shared_ptr<MemoryView> camera, std::shared_ptr<IPass> pass);
        virtual ~TextPipeline();

        /// <summary>
        /// Adds a pass, binding the camera, font and text buffers to its shader
        /// </summary>
        bool addPass(std::shared_ptr<IPass> pass);

        /// <summary>
        /// Queues text for this frame. The transform maps em space (Y-down, origin at the baseline of the first line) to world space
        /// </summary>
        bool drawText(const std::string& s, const glm::mat4& transform, const glm::vec4& colour);

        /// <summary>
        /// Queues text at (x, y) with `size` units per em
        /// </summary>
        bool drawText(const std::string& s, float x, float y, const glm::vec4& colour, float size);

        bool render() override;

    private:
        std::shared_ptr<IFont> _font;
        std::shared_ptr<MemoryView> _camera;

        std::vector<std::shared_ptr<IPass>> _passes;

        std::shared_ptr<GenericArray<TextGPU>> _texts;
        std::shared_ptr<GenericArray<CharacterGPU>> _characters;

        std::vector<CharacterGPU> _layout;

        std::shared_ptr<IDescriptor> _descriptor;
    };
}
