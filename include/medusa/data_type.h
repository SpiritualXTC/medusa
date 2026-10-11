#pragma once

#include <type_traits>

#include <boost/functional/hash.hpp>

#include "glm/glm.hpp"

namespace medusa
{
    /// <summary>
    /// The type of each element within a DType
    /// </summary>
    enum class ComponentType
    {
        Float,
        Int,
        UInt,
    };


    /// <summary>
    /// Gets the component type of a scalar type
    /// </summary>
    template <typename T>
    constexpr ComponentType componentType()
    {
        if constexpr (std::is_floating_point_v<T>)
            return ComponentType::Float;
        else if constexpr (std::is_signed_v<T>)
            return ComponentType::Int;
        else
            return ComponentType::UInt;
    }


    /// <summary>
    ///
    /// </summary>
    struct DType
    {
    public:
        DType(ComponentType component, size_t size, size_t elements)
            : _component(component)
            , _size(size)
            , _elements(elements)
        {
            //
        }

        const inline ComponentType component() const { return _component; }
        const inline size_t size() const { return _size; }
        const inline size_t elements() const { return _elements; }

        // Hashing
        bool operator==(DType const& other) const
        {
            return _component == other.component() && _size == other.size() && _elements == other.elements();
        }

    private:
        ComponentType _component = ComponentType::Float;
        size_t _size = 0;
        size_t _elements = 0;
    };


    /// <summary>
    ///
    /// </summary>
    /// <typeparam name="T"></typeparam>
    /// <typeparam name="E"></typeparam>
    template <typename T, int E>
    struct DataType : DType
    {
    public:
        DataType()
            : DType(componentType<T>(), sizeof(T) * E, E)
        {
            //
        }
    };


    template <typename T>
    struct ScalarDataType : DType
    {
    public:
        ScalarDataType(size_t elements = 1)
            : DType(componentType<T>(), sizeof(T) * elements, elements)
        {
            //
        }
    };

    /// <summary>
    ///
    /// </summary>
    /// <typeparam name="V"></typeparam>
    template <typename V>
    struct GLMDataType : DType
    {
    public:
        explicit GLMDataType(int mul = 1)
            : DType(componentType<typename V::value_type>(), sizeof(V), V::length() * mul)
        {
            //
        }

        explicit GLMDataType(const V& g)
            : DType(componentType<typename V::value_type>(), sizeof(g), g.length())
        {
            //
        }
    };


    namespace types
    {
        const auto Int = DataType<uint32_t, 1>();
        const auto Int2 = DataType<uint32_t, 2>();
        const auto Int3 = DataType<uint32_t, 3>();
        const auto Int4 = DataType<uint32_t, 4>();

        const auto IntV1 = GLMDataType<glm::ivec1>();
        const auto IntV2 = GLMDataType<glm::ivec2>();
        const auto IntV3 = GLMDataType<glm::ivec3>();
        const auto IntV4 = GLMDataType<glm::ivec4>();

        const auto FloatV1 = GLMDataType<glm::vec1>();
        const auto FloatV2 = GLMDataType<glm::vec2>();
        const auto FloatV3 = GLMDataType<glm::vec3>();
        const auto FloatV4 = GLMDataType<glm::vec4>();

        const auto FloatM44 = GLMDataType<glm::mat4>(4);
    }  // namespace types
}  // namespace medusa


namespace std
{
    template <>
    struct hash<medusa::DType>
    {
        std::size_t operator()(medusa::DType const& dtype) const noexcept
        {
            std::size_t seed = 0;
            boost::hash_combine(seed, static_cast<int>(dtype.component()));
            boost::hash_combine(seed, dtype.size());
            boost::hash_combine(seed, dtype.elements());
            return seed;
        }
    };
}  // namespace std
