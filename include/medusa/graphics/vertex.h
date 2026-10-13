#pragma once

#include <medusa/medusa.h>
#include <medusa/graphics_fwd.h>

#include <cstddef>
#include <string_view>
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
    // Attribute tags
    //
    // A tag names one vertex attribute and is used as a template argument to
    // VertexLayout. It must provide:
    //   using type = ...;                              -- glm vector or scalar
    //   static constexpr std::string_view name = ...;  -- the shader input name, e.g. "a_position"
    //
    // An optional mixin member template injects named accessor methods into
    // the final VertexLayout struct via CRTP. If omitted, no named accessor is
    // generated -- the generic get<Tag>() / get<I>() forms remain available.
    //
    // Example -- custom attribute without a named accessor:
    //
    //   struct Tangent
    //   {
    //       using type = glm::vec3;
    //       static constexpr std::string_view name = "a_tangent";
    //   };
    //
    //   using MyVertex = VertexLayout<attr::Position, Tangent>;
    //
    // =========================================================================

    namespace attr
    {
        struct Position
        {
            using type = glm::vec3;
            static constexpr std::string_view name = "a_position";

            template <typename Derived>
            struct mixin
            {
                auto& position() { return static_cast<Derived*>(this)->template get<Position>(); }
                const auto& position() const { return static_cast<const Derived*>(this)->template get<Position>(); }
            };
        };

        struct Normal
        {
            using type = glm::vec3;
            static constexpr std::string_view name = "a_normal";

            template <typename Derived>
            struct mixin
            {
                auto& normal() { return static_cast<Derived*>(this)->template get<Normal>(); }
                const auto& normal() const { return static_cast<const Derived*>(this)->template get<Normal>(); }
            };
        };

        struct UV
        {
            using type = glm::vec2;
            static constexpr std::string_view name = "a_uv";

            template <typename Derived>
            struct mixin
            {
                auto& uv() { return static_cast<Derived*>(this)->template get<UV>(); }
                const auto& uv() const { return static_cast<const Derived*>(this)->template get<UV>(); }
            };
        };

        struct Colour
        {
            using type = glm::vec4;
            static constexpr std::string_view name = "a_colour";

            template <typename Derived>
            struct mixin
            {
                auto& colour() { return static_cast<Derived*>(this)->template get<Colour>(); }
                const auto& colour() const { return static_cast<const Derived*>(this)->template get<Colour>(); }
            };
        };

        struct MaterialIndex
        {
            using type = uint32_t;
            static constexpr std::string_view name = "a_materialIndex";

            template <typename Derived>
            struct mixin
            {
                auto& materialIndex() { return static_cast<Derived*>(this)->template get<MaterialIndex>(); }
                const auto& materialIndex() const { return static_cast<const Derived*>(this)->template get<MaterialIndex>(); }
            };
        };

        // Per-instance: index into the world transform buffer
        struct WorldIndex
        {
            using type = uint32_t;
            static constexpr std::string_view name = "a_worldIndex";

            template <typename Derived>
            struct mixin
            {
                auto& worldIndex() { return static_cast<Derived*>(this)->template get<WorldIndex>(); }
                const auto& worldIndex() const { return static_cast<const Derived*>(this)->template get<WorldIndex>(); }
            };
        };

    } // namespace attr


    // =========================================================================
    // VertexFormat
    //
    // Runtime description of a vertex layout: one entry per attribute with its
    // name, data type and byte offset, plus the stride of a whole vertex.
    // =========================================================================

    struct VertexAttribute
    {
        std::string_view name;
        DType dtype;
        uint32_t offset;
    };

    class VertexFormat
    {
    public:
        VertexFormat(uint32_t stride, std::vector<VertexAttribute> attributes)
            : _stride(stride)
            , _attributes(std::move(attributes))
        {
        }

        inline uint32_t stride() const { return _stride; }

        inline const std::vector<VertexAttribute>& attributes() const { return _attributes; }

        // Returns nullptr if the format has no attribute with this name
        const VertexAttribute* find(std::string_view name) const
        {
            for (auto& a : _attributes)
            {
                if (a.name == name)
                    return &a;
            }

            return nullptr;
        }

        // Add each attribute the shader uses to the descriptor, located by name.
        // The buffer holding this format's data must be bound. divisor = 1 for per-instance data.
        // TODO: Refactor so the descriptor is built from the format (e.g. desc->add<MeshVertex>()), rather than the format describing itself into a descriptor
        void describe(IDescriptor& desc, const IShader& shader, uint32_t divisor = 0) const;

    private:
        uint32_t _stride;
        std::vector<VertexAttribute> _attributes;
    };


    // Logs a warning for each shader input that none of the formats provide.
    // Returns true if every input is provided.
    bool checkInputs(const IShader& shader, std::initializer_list<const VertexFormat*> formats);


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


        // One base class per tag, each holding a single typed value.
        // The (Index, Tag) pair makes each base unique even if two tags
        // share the same type, avoiding the "duplicate base" ambiguity.

        template <std::size_t Index, typename Tag>
        struct FieldWrapper
        {
            Tag::type value{};
        };


        // VertexStorage: inherits from one FieldWrapper per tag.

        template <typename ISeq, typename... Tags>
        struct VertexStorage;

        template <std::size_t... Is, typename... Tags>
        struct VertexStorage<IndexSeq<Is...>, Tags...>
            : FieldWrapper<Is, Tags>...
        {
            template <std::size_t I>
            auto& get()
            {
                using TagT = std::tuple_element_t<I, std::tuple<Tags...>>;
                return FieldWrapper<I, TagT>::value;
            }

            template <std::size_t I>
            const auto& get() const
            {
                using TagT = std::tuple_element_t<I, std::tuple<Tags...>>;
                return FieldWrapper<I, TagT>::value;
            }
        };


        // Find the declaration index of a tag.

        inline constexpr std::size_t npos = static_cast<std::size_t>(-1);

        template <typename Tag, typename... Tags>
        constexpr std::size_t tagIndex()
        {
            constexpr bool matches[] = { std::is_same_v<Tag, Tags>... };

            for (std::size_t i = 0; i < sizeof...(Tags); ++i)
            {
                if (matches[i])
                    return i;
            }

            return npos;
        }


        // DType for a tag's data type: glm vectors or scalars.

        template <typename T>
        inline DType dataType()
        {
            if constexpr (std::is_arithmetic_v<T>)
                return ScalarDataType<T>();
            else
                return GLMDataType<T>();
        }


        // MixinBase: inherits Tag::mixin<Derived> when the tag has one,
        // otherwise it is an empty base. The Index keeps each base unique.

        template <typename Tag, typename Derived>
        concept HasMixin = requires { typename Tag::template mixin<Derived>; };

        template <std::size_t Index, typename Derived, typename Tag>
        struct MixinBase
        {
        };

        template <std::size_t Index, typename Derived, typename Tag>
            requires HasMixin<Tag, Derived>
        struct MixinBase<Index, Derived, Tag> : Tag::template mixin<Derived>
        {
        };


        // VertexMixins: inherits from every tag's mixin.
        // This is separated from VertexStorage so that the two inheritance
        // chains never share bases, avoiding any diamond ambiguity.

        template <typename Derived, typename ISeq, typename... Tags>
        struct MEDUSA_EMPTY_BASES VertexMixins;

        template <typename Derived, std::size_t... Is, typename... Tags>
        struct VertexMixins<Derived, IndexSeq<Is...>, Tags...>
            : MixinBase<Is, Derived, Tags>...
        {
        };


        // Build a VertexFormat, measuring each offset from a real instance.

        template <typename Layout, typename... Tags, std::size_t... Is>
        VertexFormat makeFormat(IndexSeq<Is...>)
        {
            Layout v;
            const auto* base = reinterpret_cast<const std::byte*>(&v);

            auto offset = [base](const auto& field) {
                return static_cast<uint32_t>(reinterpret_cast<const std::byte*>(&field) - base);
            };

            std::vector<VertexAttribute> attributes;
            (attributes.push_back({ Tags::name, dataType<typename Tags::type>(), offset(v.template get<Is>()) }), ...);

            return VertexFormat(static_cast<uint32_t>(sizeof(Layout)), std::move(attributes));
        }

    } // namespace detail


    // =========================================================================
    // VertexLayout
    //
    // A tightly-packed, non-virtual struct whose members are determined by the
    // attribute tag parameter pack. Tags may appear in any order; there is no
    // required ordering. OpenGL guarantees at least 16 generic vertex attributes,
    // so up to 16 tags are supported.
    //
    // Member access:
    //   v.get<attr::Position>()   -- by tag (any order)
    //   v.get<0>()                -- by declaration index
    //   v.position()              -- named, if the tag provides a mixin
    //
    // Runtime description:
    //   VertexLayout<...>::format()
    //
    // =========================================================================

    template <typename... Tags>
    struct MEDUSA_EMPTY_BASES VertexLayout
        : detail::VertexStorage<typename detail::MakeIndexSeq<sizeof...(Tags)>::type, Tags...>,
          detail::VertexMixins<VertexLayout<Tags...>, typename detail::MakeIndexSeq<sizeof...(Tags)>::type, Tags...>
    {
        static_assert(sizeof...(Tags) >= 1,
                      "VertexLayout requires at least one attribute");
        static_assert(sizeof...(Tags) <= 16,
                      "VertexLayout supports at most 16 attributes");

        using StorageBase = detail::VertexStorage<
            typename detail::MakeIndexSeq<sizeof...(Tags)>::type, Tags...>;

        static constexpr std::size_t slot_count = sizeof...(Tags);

        // -----------------------------------------------------------------------
        // get<Index>() -- access by declaration index
        // -----------------------------------------------------------------------

        template <std::size_t I>
        auto& get()
        {
            return StorageBase::template get<I>();
        }

        template <std::size_t I>
        const auto& get() const
        {
            return StorageBase::template get<I>();
        }


        // -----------------------------------------------------------------------
        // get<Tag>() -- access by attribute tag, order-independent
        // -----------------------------------------------------------------------

        template <typename Tag>
        auto& get()
        {
            constexpr std::size_t idx = detail::tagIndex<Tag, Tags...>();
            static_assert(idx != detail::npos,
                          "VertexLayout: no attribute with the requested tag");
            return StorageBase::template get<idx>();
        }

        template <typename Tag>
        const auto& get() const
        {
            constexpr std::size_t idx = detail::tagIndex<Tag, Tags...>();
            static_assert(idx != detail::npos,
                          "VertexLayout: no attribute with the requested tag");
            return StorageBase::template get<idx>();
        }


        // -----------------------------------------------------------------------
        // format() -- runtime description of this layout
        // -----------------------------------------------------------------------

        static const VertexFormat& format()
        {
            static const VertexFormat fmt =
                detail::makeFormat<VertexLayout, Tags...>(typename detail::MakeIndexSeq<sizeof...(Tags)>::type{});
            return fmt;
        }
    };


    // =========================================================================
    // Convenience aliases
    // =========================================================================

    /// <summary>
    /// Standard mesh vertex: position, normal, UV, material index.
    /// Provides named accessors: position(), normal(), uv(), materialIndex().
    /// </summary>
    using MeshVertex = VertexLayout<
        attr::Position,
        attr::Normal,
        attr::UV,
        attr::MaterialIndex>;

    /// <summary>
    /// Minimal position-only vertex, e.g. for depth or shadow passes.
    /// Provides named accessor: position().
    /// </summary>
    using PositionVertex = VertexLayout<
        attr::Position>;

    /// <summary>
    /// Position + colour vertex, e.g. for debug geometry or UI.
    /// Provides named accessors: position(), colour().
    /// </summary>
    using ColouredVertex = VertexLayout<
        attr::Position,
        attr::Colour>;

    /// <summary>
    /// Per-instance data: index into the world transform buffer.
    /// Provides named accessor: worldIndex().
    /// </summary>
    using TransformInstance = VertexLayout<
        attr::WorldIndex>;

} // namespace medusa
