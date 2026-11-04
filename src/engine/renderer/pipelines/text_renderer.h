#pragma once

#include <medusa/medusa.h>
#include <medusa/graphics_fwd.h>

#include "../renderer.h"

namespace medusa
{
    class TextBuffer;

    /// <summary>
    /// Renders all the text in a TextBuffer with one draw call
    /// </summary>
    class TextRenderer : public Renderer
    {
    public:
        TextRenderer(std::shared_ptr<IContext> context, std::shared_ptr<IShader> shader, std::shared_ptr<TextBuffer> text);
        virtual ~TextRenderer();

        bool render(const std::shared_ptr<ICommandList>& commands, const ViewContext& view) override;

        inline std::shared_ptr<TextBuffer> text() { return _text; }
        inline std::shared_ptr<IVertexInput> vertexInput() { return _vertexInput; }

    private:
        std::shared_ptr<TextBuffer> _text;
        std::shared_ptr<IVertexInput> _vertexInput;
        std::shared_ptr<IResourceSet> _resourceSet;
    };

}
