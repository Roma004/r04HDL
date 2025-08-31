#pragma once
#include <span>
#include <string>
#include <variant>
#include <vector>

namespace r04HDL::frontend::engine {

class ID {
  public:
    using slice_t = std::pair<unsigned, unsigned>;
    using idx_t = unsigned;
    using attr_t = std::string;
    struct value_type {
        friend class ID;
        value_type(unsigned) noexcept;
        value_type(std::string_view) noexcept;

        constexpr bool is_index() const noexcept {
            return std::holds_alternative<idx_t>(value);
        }
        constexpr bool is_attribute() const noexcept {
            return std::holds_alternative<attr_t>(value);
        }
        unsigned as_index() const;
        const std::string &as_attribute() const;

      private:
        std::variant<idx_t, attr_t> value;
    };

    ID() = default;
    explicit ID(std::string_view s);
    explicit ID(unsigned i);
    ID(ID &&) = default;
    ID(const ID &) = default;

    ID &operator=(const ID &) = delete;
    ID &operator=(ID &&) = default;
    ID &operator=(unsigned i);
    ID &operator=(std::string_view s);

    void push(unsigned idx);
    void push(std::string_view name);
    void extend(const value_type &ext);

    size_t size() const noexcept;

    const value_type &operator[](unsigned idx) const;
    const value_type &value() const noexcept;

    ID subid() const;

    std::string as_string() const;

  private:
    using storage_t = std::vector<value_type>;
    using span_t = std::span<const value_type>;

    ID(span_t &&) noexcept;

    std::variant<storage_t, span_t> _data;
};

template <typename T>
concept IDLike = requires(T &t) {
    { ID(t) };
};
static_assert(IDLike<unsigned>);
static_assert(IDLike<std::string>);
static_assert(IDLike<std::string_view>);
static_assert(IDLike<const char *>);
static_assert(!IDLike<std::vector<int>>);

}; // namespace r04HDL::frontend::engine
