#include "backend/engine/value.hpp"

namespace r04HDL::backend::engine {

Value::Value(Value::STATE st) noexcept : st(st) {};

Value::Value() noexcept: Value(X) {}

Value::Value(char c) : st(char2st(c)) {}

Value Value::from_bool(bool b) noexcept {
    if (b) return Value::ONE;
    else return Value::ZERO;
}

Value &Value::operator=(Value o) noexcept {
    st = o.st;
    return *this;
}

Value &Value::operator=(Value::STATE state) noexcept {
    st = state;
    return *this;
}

Value &Value::operator=(char state) {
    st = char2st(state);
    return *this;
}

Value Value::operator~() const noexcept {
    switch (st) {
    case ZERO: return ONE;
    case ONE: return ZERO;
    default: return X;
    }
}

Value Value::operator|(Value o) const noexcept {
    if (*this == ONE || o == ONE) return ONE;
    if (*this == X || o == X) return X;
    if (*this == Z || o == Z) return X;
    return ZERO;
}

Value Value::operator&(Value o) const noexcept {
    if (*this == ZERO || o == ZERO) return ZERO;
    if (*this == X || o == X) return X;
    if (*this == Z || o == Z) return X;
    return ONE;
}

Value Value::operator^(Value o) const noexcept {
    if (*this == X || o == X) return X;
    if (*this == Z || o == Z) return X;
    if (*this == o) return ZERO;
    return ONE;
}

Value Value::operator!() const noexcept { return ~*this; }

Value Value::operator||(Value o) const noexcept { return *this | o; }

Value Value::operator&&(Value o) const noexcept { return *this & o; }

} // namespace r04HDL::backend::engine
