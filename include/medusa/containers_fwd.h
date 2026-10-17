#pragma once

namespace medusa
{
    template <typename S>
    class GenericBuffer;

    template <typename S>
    class GenericArray;

    template <typename S>
    class GenericMap;

    // Specialisations:
    template <typename V>
    class VertexBuffer;
    class IndexBuffer;

}  // namespace medusa
