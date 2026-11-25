#pragma once

#include <map>

#include <medusa/medusa.h>
#include <medusa/math.h>
#include <medusa/engine_fwd.h>
#include <medusa/graphics_fwd.h>
#include <medusa/containers_fwd.h>


namespace medusa
{
    /// <summary>
    /// Per-text data uploaded to the "Texts" SSBO (std430). One per text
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
    /// Text laid out with a single font into the Texts/Characters buffers. Rendered by a TextRenderer
    /// </summary>
    class TextBuffer
    {
    public:
        TextBuffer(std::shared_ptr<IContext> context, std::shared_ptr<IFont> font);
        virtual ~TextBuffer();

        /// <summary>
        /// Make the GPU buffers match the text
        /// </summary>
        virtual bool update() = 0;

        // Attribute-less, characters are read from the SSBO by gl_VertexID
        std::shared_ptr<IVertexInput> createVertexInput();


        inline std::shared_ptr<IFont> font() { return _font; }

        inline std::shared_ptr<GenericArray<TextGPU>> texts() { return _texts; }
        inline std::shared_ptr<GenericArray<CharacterGPU>> characters() { return _characters; }

    protected:
        /// <summary>
        /// Lays out the text and appends it to the buffers. The transform maps em space (Y-down, origin at the baseline of the first line) to world space
        /// </summary>
        uint32_t append(const std::string& s, const glm::mat4& transform, const glm::vec4& colour);

        bool reset();
        bool sync();

    private:
        std::weak_ptr<IContext> _context;
        std::shared_ptr<IFont> _font;

        std::shared_ptr<GenericArray<TextGPU>> _texts;
        std::shared_ptr<GenericArray<CharacterGPU>> _characters;

        std::vector<CharacterGPU> _layout;
    };


    /// <summary>
    /// Text that is rebuilt every frame: clear(), drawText(), update()
    /// </summary>
    class DynamicText : public TextBuffer
    {
    public:
        DynamicText(std::shared_ptr<IContext> context, std::shared_ptr<IFont> font);
        virtual ~DynamicText();

        /// <summary>
        /// Queues text for this frame. The transform maps em space (Y-down, origin at the baseline of the first line) to world space
        /// </summary>
        bool drawText(const std::string& s, const glm::mat4& transform, const glm::vec4& colour);

        /// <summary>
        /// Queues text at (x, y) with `size` units per em
        /// </summary>
        bool drawText(const std::string& s, float x, float y, const glm::vec4& colour, float size);

        /// <summary>
        /// Removes all queued text
        /// </summary>
        bool clear();

        bool update() override;
    };


    /// <summary>
    /// Text that persists between frames. The buffers are only rebuilt when text is added or removed
    /// </summary>
    class StaticText : public TextBuffer
    {
    public:
        StaticText(std::shared_ptr<IContext> context, std::shared_ptr<IFont> font);
        virtual ~StaticText();

        /// <summary>
        /// Adds text, returning an id for removeText(). The transform maps em space (Y-down, origin at the baseline of the first line) to world space
        /// </summary>
        size_t addText(const std::string& s, const glm::mat4& transform, const glm::vec4& colour);

        /// <summary>
        /// Adds text at (x, y) with `size` units per em
        /// </summary>
        size_t addText(const std::string& s, float x, float y, const glm::vec4& colour, float size);

        bool removeText(size_t id);

        bool update() override;

    private:
        struct Entry
        {
            std::string text;
            glm::mat4 transform;
            glm::vec4 colour;
        };

        std::map<size_t, Entry> _entries;
        size_t _nextId = 0;

        bool _dirty = false;
    };
}
