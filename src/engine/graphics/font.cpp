#include "font.h"

#include <medusa/engine/context.h>
#include <medusa/graphics/containers.h>
#include <medusa/graphics/texture.h>

#include <medusa/graphics/descriptor.h>
#include <medusa/graphics/shader.h>

using namespace medusa;

//
Font::Font(std::shared_ptr<IContext> context)
    : _context(context)
{
    _glyphs = context->createArray<FontGlyph>(BufferType::ShaderStorage, BufferUsage::StaticDraw);


    //std::vector<Vertex> vertices = {
    //    //{{-s, -s, 0.0f}, normal, {0.0f, 0.0f}, 0},
    //    //{{ s, -s, 0.0f}, normal, {1.0f, 0.0f}, 0},
    //    //{{-s,  s, 0.0f}, normal, {0.0f, 1.0f}, 0},
    //    //{{ s,  s, 0.0f}, normal, {1.0f, 1.0f}, 0},
    //    {{0, 0, 0.0f}, normal, {0.0f, 0.0f}, 0},
    //    {{0, h, 0.0f}, normal, {0.0f, 1.0f}, 0},
    //    {{w,  0, 0.0f}, normal, {1.0f, 0.0f}, 0},
    //    {{w,  h, 0.0f}, normal, {1.0f, 1.0f}, 0},
    //};
    //GlyphVertex vertex[2];
    //vertex[0].position = glm::vec2(10, 10);
    //vertex[0].scale = 100.0f;
    //vertex[0].glpyhIndex = 0;


    //vertex[1].position = glm::vec2(400, 10);
    //vertex[1].scale = 100.0f;
    //vertex[1].glpyhIndex = 0;


    _characters = std::make_shared<GenericArray<GlyphVertex>>(_context->createMemory(BufferType::Array, BufferUsage::DynamicDraw));
    //_characters->insert(vertex[0]);
    //_characters->insert(vertex[1]);

    _descriptor = _context->createDescriptor();

    _descriptor->bind();

    _characters->bind();

    // Add descriptors ... this not a flexible version :(
    _descriptor->addDescription(types::FloatV2, _characters->stride(), AttributeLocation(0));
    _descriptor->addDescription(types::FloatV1, _characters->stride(), AttributeLocation(1));
    _descriptor->addDescription(types::Int, _characters->stride(), AttributeLocation(2));


    //_descriptor->addDescription(types::FloatV3, _characters->stride(), AttributeLocation::Normal); // Think it's too hard currently to NOT have the normals defined :(
    //_descriptor->addDescription(types::FloatV2, _characters->stride(), AttributeLocation::TextureDiffuse);

    _descriptor->unbind();

    _characters->bind();
}

//
Font::~Font()
{

}


//
bool Font::addCharacter(uint16_t charCode, FontGlyph glyph, std::shared_ptr<ITexture> texture)
{
    //FontGlyph glyph;
    glyph.setTexture(texture->handle());

    //
    size_t glyphIndex = _glyphs->insert(glyph);
    _charMap.insert({ charCode, glyphIndex });

    // Cache the texture
    _textures.push_back(texture);

    return true;
}


//
bool Font::drawText(const std::string& s, float x, float y, float size)
{
    // TODO: This is the naive, string by string renderer ...
    _characters->reset();


    std::istringstream stream(s);
    //std::vector<std::string> lines;
    std::string line;

    while (std::getline(stream, line))
    {
        float lx = x;

        for (uint16_t ch : line)
        {
            GlyphVertex v;

            auto it = _charMap.find(ch);

            v.glyphIndex = it == _charMap.end() ? 0 : it->second;


            v.position = glm::vec2(lx, y);

            v.scale = size;

            FontGlyph& glyph = _glyphs->data(v.glyphIndex);


            _characters->insert(v);

            lx += glyph.advance() * v.scale;
        }

        y += size;
    }


    _descriptor->bind();

    _descriptor->render(PrimitiveType::Points, _characters->size(), 0, 1);

    _descriptor->unbind();

    return true;
}
