/**
 * @file value.hpp
 * @brief Fundamental value type for HDL language
 */

#pragma once

#include "backend/exceptions.hpp"
#include <format>

namespace r04HDL::backend::engine {

/**
 * @class Value
 * @brief Represents a single bit value in HDL with four possible states
 *
 * The Value class implements the four-state logic used in hardware description:
 * - 0: Logical zero
 * - 1: Logical one
 * - Z: High impedance
 * - X: Unknown/undefined value
 */
class Value {
  public:
    /**
     * @enum STATE
     * @brief Possible states of a Value
     */
    enum STATE : uint8_t {
        ZERO = 0b00, ///< Logical zero
        ONE = 0b01,  ///< Logical one
        Z = 0b10,    ///< High impedance
        X = 0b11,    ///< Unknown/undefined
    };

  private:
    STATE st;
    constexpr static STATE char2st(char c) {
        switch (c) {
        case 0:
        case '0': return ZERO;
        case 1:
        case '1': return ONE;
        case 'z': return Z;
        case 'x': return X;
        default:
            throw exceptions::ValueError(std::format("unknown chracter `{}`", c)
            );
        }
    }

    constexpr static char st2char(STATE s) noexcept {
        switch (s) {
        case ZERO: return '0';
        case ONE: return '1';
        case Z: return 'z';
        default: return 'x';
        }
    }

  public:
    /** @brief Default constructor (initializes to X) */
    Value() noexcept;
    /** @brief Construct from explicit state */
    Value(STATE st) noexcept;
    /** @brief Construct from character representation */
    Value(char c);

    Value(const Value &) noexcept = default;
    Value(Value &&) noexcept = default;
    ~Value() noexcept = default;

    static Value from_bool(bool) noexcept;

    Value &operator=(Value o) noexcept;
    Value &operator=(STATE state) noexcept;
    Value &operator=(char state);

    Value operator!() const noexcept;
    Value operator||(Value o) const noexcept;
    Value operator&&(Value o) const noexcept;
    Value operator~() const noexcept;
    Value operator|(Value o) const noexcept;
    Value operator&(Value o) const noexcept;
    Value operator^(Value o) const noexcept;

    explicit constexpr operator char() const noexcept { return st2char(st); }
    explicit constexpr operator bool() const noexcept { return st == ONE; }
    explicit constexpr operator STATE() const noexcept { return st; }

    constexpr bool operator==(Value o) const noexcept { return st == o.st; }
    constexpr bool operator==(STATE o) const noexcept { return st == o; }
};

static_assert(sizeof(Value) == 1);

}; // namespace r04HDL::backend::engine
