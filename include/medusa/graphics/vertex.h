#pragma once

#include <medusa/medusa.h>
#include <medusa/graphics/shader.h>
#include <medusa/graphics/descriptor.h>

#include <cstddef>
#include <tuple>
#include <type_traits>

// MSVC only applies the empty base optimisation to the first empty base unless asked
#if defined(_MSC_VER)
#define MEDUSA_EMPTY_BASES __declspec(empty_bases)
#else
#define MEDUSA_EMPTY_BASES
#endif

namespace medusa
{
    // =========================================================================
    // AttributeSlot
    //
    // Associates a data type T with a compile-time AttributeLocation binding
    // point. Used as template arguments to VertexLayout.
    //
    // An optional Mixin template parameter injects named accessor methods into
    // the final VertexLayout struct via CRTP. If omitted, no named accessors
    // are generated for that slot -- the generic get<L>() / get<I>() forms
    // remain available regardless.
    //
    // The Mixin template signature must be:
    //   template <typename Derived> struct MyMixin { ... };
    //
    // Example -- slot with a named accessor:
    //
    //   template <typename Derived>
    //   struct PositionMixin {
    //       auto& position()             { return static_cast<Derived*>(this)->template get<AttributeLocation::Position>(); }
    //       const auto& position() const { return static_cast<const Derived*>(this)->template get<AttributeLocation::Position>(); }
    //   };
    //
    //   using MyVertex = VertexLayout<
    //       AttributeSlot<glm::vec3, AttributeLocation::Position, PositionMixin>,
    //       AttributeSlot<glm::vec2, AttributeLocation::TextureDiffuse>   // no named accessor
    //   >;
    //
    // =========================================================================

    // Sentinel: default mixin that injects nothing.
    template <typename Derived>
    struct NoMixin
    {
    };

    template <typename T, AttributeLocation L, template <typename> class Mixin = NoMixin>
    struct AttributeSlot
    {
        using type = T;
        static constexpr AttributeLocation location = L;

        template <typename Derived>
        using mixin = Mixin<Derived>;
    };


    // =========================================================================
    // Built-in mixins for standard AttributeLocation values
    //
    // Provided for convenience. Use them as the third argument to AttributeSlot
    // or define your own following the same pattern.
    //
    // Custom locations (e.g. multiple UV sets, per-vertex tangents) can define
    // their own mixins without touching VertexLayout at all.
    // =========================================================================

    namespace mixins
    {
        template <typename Derived>
        struct Position
        {
            auto& position() { return static_cast<Derived*>(this)->template get<AttributeLocation::Position>(); }
            const auto& position() const { return static_cast<const Derived*>(this)->template get<AttributeLocation::Position>(); }
        };

        template <typename Derived>
        struct Normal
        {
            auto& normal() { return static_cast<Derived*>(this)->template get<AttributeLocation::Normal>(); }
            const auto& normal() const { return static_cast<const Derived*>(this)->template get<AttributeLocation::Normal>(); }
        };

        template <typename Derived>
        struct TextureDiffuse
        {
            auto& uv() { return static_cast<Derived*>(this)->template get<AttributeLocation::TextureDiffuse>(); }
            const auto& uv() const { return static_cast<const Derived*>(this)->template get<AttributeLocation::TextureDiffuse>(); }
        };

        template <typename Derived>
        struct Colour
        {
            auto& colour() { return static_cast<Derived*>(this)->template get<AttributeLocation::Colour>(); }
            const auto& colour() const { return static_cast<const Derived*>(this)->template get<AttributeLocation::Colour>(); }
        };

        template <typename Derived>
        struct MaterialIndex
        {
            auto& material() { return static_cast<Derived*>(this)->template get<AttributeLocation::MaterialIndex>(); }
            const auto& material() const { return static_cast<const Derived*>(this)->template get<AttributeLocation::MaterialIndex>(); }
        };

    } // namespace mixins


    // =========================================================================
    // Convenience slot aliases
    //
    // Pre-wired with the matching mixin. Use these directly, or use the raw
    // AttributeSlot<T, L> form when a named accessor is not needed.
    // =========================================================================

    template <typename T = glm::vec3>
    using PositionSlot = AttributeSlot<T, AttributeLocation::Position, mixins::Position>;

    template <typename T = glm::vec3>
    using NormalSlot = AttributeSlot<T, AttributeLocation::Normal, mixins::Normal>;

    template <typename T = glm::vec2>
    using UVSlot = AttributeSlot<T, AttributeLocation::TextureDiffuse, mixins::TextureDiffuse>;

    template <typename T = glm::vec4>
    using ColourSlot = AttributeSlot<T, AttributeLocation::Colour, mixins::Colour>;

    template <typename T = uint32_t>
    using MaterialSlot = AttributeSlot<T, AttributeLocation::MaterialIndex, mixins::MaterialIndex>;


    using Position3 = AttributeSlot<glm::vec3, AttributeLocation::Position, mixins::Position>;


    // =========================================================================
    // Internal storage machinery
    // =========================================================================

    namespace detail
    {
        template <std::size_t... Is>
        struct IndexSeq
        {
        };

        template <std::size_t N, std::size_t... Is>
        struct MakeIndexSeq : MakeIndexSeq<N - 1, N - 1, Is...>
        {
        };

        template <std::size_t... Is>
        struct MakeIndexSeq<0, Is...>
        {
            using type = IndexSeq<Is...>;
        };


        // One base class per slot, each holding a single typed value.
        // The (Index, Slot) pair makes each base unique even if two slots
        // share the same type T, avoiding the "duplicate base" ambiguity.

        template <std::size_t Index, typename Slot>
        struct FieldWrapper
        {
            typename Slot::type value{};
        };


        // VertexStorage: inherits from one FieldWrapper per slot.

        template <typename ISeq, typename... Slots>
        struct VertexStorage;

        template <std::size_t... Is, typename... Slots>
        struct VertexStorage<IndexSeq<Is...>, Slots...>
            : FieldWrapper<Is, Slots>...
        {
            template <std::size_t I>
            auto& get()
            {
                using SlotT = std::tuple_element_t<I, std::tuple<Slots...>>;
                return FieldWrapper<I, SlotT>::value;
            }

            template <std::size_t I>
            const auto& get() const
            {
                using SlotT = std::tuple_element_t<I, std::tuple<Slots...>>;
                return FieldWrapper<I, SlotT>::value;
            }
        };


        // Find the slot index for a given AttributeLocation.

        template <AttributeLocation L, std::size_t I, typename... Slots>
        struct SlotIndex;

        template <AttributeLocation L, std::size_t I, typename Head, typename... Tail>
        struct SlotIndex<L, I, Head, Tail...>
        {
            static constexpr std::size_t value =
                (Head::location == L) ? I : SlotIndex<L, I + 1, Tail...>::value;
        };

        template <AttributeLocation L, std::size_t I>
        struct SlotIndex<L, I>
        {
            static constexpr std::size_t value = static_cast<std::size_t>(-1);
        };


        // DType for a slot's data type: glm vectors or scalars.

        template <typename T>
        inline DType dataType()
        {
            if constexpr (std::is_arithmetic_v<T>)
                return ScalarDataType<T>();
            else
                return GLMDataType<T>();
        }


        // Describe one slot into an IDescriptor.

        template <typename Slot>
        inline void describeSlot(IDescriptor& desc, uint32_t stride)
        {
            DType dt = dataType<typename Slot::type>();
            desc.addDescription(dt, stride, Slot::location);
        }

        template <typename... Slots>
        inline void describeAll(IDescriptor& desc, uint32_t stride)
        {
            (void)std::initializer_list<int>{ (describeSlot<Slots>(desc, stride), 0)... };
        }


        // MixinBase: inherits Slot::mixin<Derived> for each slot.
        // The Index keeps each base unique when several slots share a mixin
        // (e.g. NoMixin). When the mixin is empty, this is an empty base.

        template <std::size_t Index, typename Derived, typename Slot>
        struct MixinBase : Slot::template mixin<Derived>
        {
        };


        // VertexMixins: inherits from every slot's mixin.
        // This is separated from VertexStorage so that the two inheritance
        // chains never share bases, avoiding any diamond ambiguity.

        template <typename Derived, typename ISeq, typename... Slots>
        struct MEDUSA_EMPTY_BASES VertexMixins;

        template <typename Derived, std::size_t... Is, typename... Slots>
        struct VertexMixins<Derived, IndexSeq<Is...>, Slots...>
            : MixinBase<Is, Derived, Slots>...
        {
        };

    } // namespace detail


    // =========================================================================
    // VertexLayout
    //
    // A tightly-packed, non-virtual struct whose members are determined by the
    // AttributeSlot parameter pack. Slots may appear in any order; there is no
    // required ordering. OpenGL guarantees at least 16 generic vertex attributes,
    // so up to 16 slots are supported.
    //
    // Member access:
    //   v.get<AttributeLocation::Position>()   -- by location (any slot order)
    //   v.get<0>()                              -- by declaration index
    //   v.position()                            -- named, if PositionSlot used
    //
    // Registering with a descriptor:
    //   VertexLayout<...>::describe(descriptor)
    //
    // =========================================================================

    template <typename... Slots>
    struct MEDUSA_EMPTY_BASES VertexLayout
        : detail::VertexStorage<typename detail::MakeIndexSeq<sizeof...(Slots)>::type, Slots...>,
          detail::VertexMixins<VertexLayout<Slots...>, typename detail::MakeIndexSeq<sizeof...(Slots)>::type, Slots...>
    {
        static_assert(sizeof...(Slots) >= 1,
                      "VertexLayout requires at least one AttributeSlot");
        static_assert(sizeof...(Slots) <= 16,
                      "VertexLayout supports at most 16 AttributeSlots");

        using StorageBase = detail::VertexStorage<
            typename detail::MakeIndexSeq<sizeof...(Slots)>::type, Slots...>;

        static constexpr std::size_t slot_count = sizeof...(Slots);

        // get<Index>() -- access by declaration index
        using StorageBase::get;


        // -----------------------------------------------------------------------
        // get<Location>() -- access by AttributeLocation, order-independent
        // -----------------------------------------------------------------------

        template <AttributeLocation L>
        auto& get()
        {
            constexpr std::size_t idx = detail::SlotIndex<L, 0, Slots...>::value;
            static_assert(idx != static_cast<std::size_t>(-1),
                          "VertexLayout: no slot with the requested AttributeLocation");
            return StorageBase::template get<idx>();
        }

        template <AttributeLocation L>
        const auto& get() const
        {
            constexpr std::size_t idx = detail::SlotIndex<L, 0, Slots...>::value;
            static_assert(idx != static_cast<std::size_t>(-1),
                          "VertexLayout: no slot with the requested AttributeLocation");
            return StorageBase::template get<idx>();
        }


        // -----------------------------------------------------------------------
        // describe() -- register all vertex attributes with an IDescriptor
        // -----------------------------------------------------------------------

        static void describe(IDescriptor& desc)
        {
            detail::describeAll<Slots...>(desc, static_cast<uint32_t>(sizeof(VertexLayout)));
        }
    };


    //// =========================================================================
    //// Convenience aliases
    //// =========================================================================

    ///// <summary>
    ///// Standard mesh vertex: position, normal, UV, material index.
    ///// Provides named accessors: position(), normal(), uv(), material().
    ///// </summary>
    using MeshVertex = VertexLayout<
        PositionSlot<>,
        NormalSlot<>,
        UVSlot<>,
        MaterialSlot<>>;

    ///// <summary>
    ///// Minimal position-only vertex, e.g. for depth or shadow passes.
    ///// Provides named accessor: position().
    ///// </summary>
    //using PositionVertex = VertexLayout<
    //    PositionSlot<>
    //>;

    ///// <summary>
    ///// Position + colour vertex, e.g. for debug geometry or UI.
    ///// Provides named accessors: position(), colour().
    ///// </summary>
    //using ColouredVertex = VertexLayout<
    //    PositionSlot<>,
    //    ColourSlot<>
    //>;

} // namespace medusa
