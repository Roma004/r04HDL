#include "backend/engine/value.hpp"
#include "backend/exceptions.hpp"
#include "frontend/ast/const-value.hpp"
#include "frontend/ast/const.hpp"
#include "frontend/exceptions.hpp"
#include <cctype>
#include <charconv>
#include <cstddef>
#include <format>
#include <ranges>
#include <stdexcept>
#include <string_view>
#include <tuple>
#include <vector>

/*
 *
 *  5b'0xz10
 * 12o'73zx
 * 24h'af0zxc
 *  7d'123
 *
 * */

namespace r04HDL::frontend::ast {

using Value = r04HDL::backend::engine::Value;
using ValueError = r04HDL::backend::exceptions::ValueError;

static inline std::tuple<Value, Value, Value> oct_to_values(char c) {
    if (c == 'x' || c == 'z') {
        Value res(c);
        return {res, res, res};
    }
    if (c < '0' || '7' < c)
        throw ValueError(std::format("Invalid octal digit: `{}`", c));
    c -= '0';
    Value r0(c % 2);
    Value r1((c /= 2) % 2);
    Value r2((c /= 2) % 2);
    return {r0, r1, r2};
}

static inline std::tuple<Value, Value, Value, Value> hex_to_values(char c) {
    c = std::tolower(c);
    if (c == 'x' || c == 'z') {
        Value res(c);
        return {res, res, res, res};
    }
    if ('0' <= c && c <= '9') c -= '0';
    else if ('a' <= c && c <= 'f') c = c - 'a' + 0xa;
    else throw ValueError(std::format("Invalid hexadecimal digit: `{}`", c));
    Value r0(c % 2);
    Value r1((c /= 2) % 2);
    Value r2((c /= 2) % 2);
    Value r3((c /= 2) % 2);
    return {r0, r1, r2, r3};
}

void Const::Literal::from_bin(std::string_view val_str) {
    unsigned value_pos = 0;
    for (char c : std::ranges::reverse_view(val_str)) {
        if ((c = std::tolower(c)) == '_') continue;
        values.at(value_pos++) = Value(c);
    }
}

void Const::Literal::from_oct(std::string_view val_str) {
    unsigned value_pos = 0;
    for (char c : std::ranges::reverse_view(val_str)) {
        if ((c = std::tolower(c)) == '_') continue;
        auto conv = oct_to_values(c);
        values.at(value_pos++) = std::get<0>(conv);
        values.at(value_pos++) = std::get<1>(conv);
        values.at(value_pos++) = std::get<2>(conv);
    }
}

void Const::Literal::from_hex(std::string_view val_str) {
    unsigned value_pos = 0;
    for (char c : std::ranges::reverse_view(val_str)) {
        if ((c = std::tolower(c)) == '_') continue;
        auto conv = hex_to_values(c);
        values.at(value_pos++) = std::get<0>(conv);
        values.at(value_pos++) = std::get<1>(conv);
        values.at(value_pos++) = std::get<2>(conv);
        values.at(value_pos++) = std::get<3>(conv);
    }
}

void Const::Literal::from_dec(std::string_view val_str) {
    int num = 0;
    if (val_str.length() == 0) return;
    auto num_extract =
        std::from_chars(val_str.data(), val_str.data() + val_str.length(), num);
    if (num_extract.ec != std::errc{})
        throw ValueError("Decimal Literal is invalid");
    if (num_extract.ptr != val_str.data() + val_str.length())
        throw ValueError("Decimal Literal contains trailing non-decimal content"
        );
    unsigned value_pos = 0;
    while (num != 0) {
        values.at(value_pos++) = Value(num % 2);
        num /= 2;
    }
}

Const::Literal::Literal(std::string_view literal) {
    size_t quote_pos = literal.find('\'');
    if (quote_pos == std::string_view::npos)
        throw exceptions::LiteralFormatError(
            literal, "missing delimiting quote"
        );

    if (quote_pos == 0)
        throw exceptions::LiteralFormatError(literal, "missing literal base");

    size_t base_pos = quote_pos - 1;

    unsigned size;
    auto size_extract =
        std::from_chars(literal.data(), literal.data() + base_pos, size);

    if (size_extract.ec != std::errc{})
        throw exceptions::LiteralFormatError(
            literal, "invalid size of literal"
        );
    if (size_extract.ptr != literal.data() + base_pos)
        throw exceptions::LiteralFormatError(
            literal, "Trailing non-decimal characters in literal size section"
        );

    if (size == 0)
        throw exceptions::LiteralFormatError(
            literal, "Zero-length literal is not allowed"
        );

    values.resize(size);

    auto value_str = literal.substr(quote_pos + 1);
    try {
        switch (literal[base_pos]) {
        case 'b': from_bin(value_str); break;
        case 'o': from_oct(value_str); break;
        case 'd': from_dec(value_str); break;
        case 'h': from_hex(value_str); break;
        default:
            throw ValueError(
                std::format("Unknown base specifier '{}'", literal[base_pos])
            );
        }
    } catch (const ValueError &e) {
        throw exceptions::LiteralFormatError(literal, e.what());
    } catch (const std::out_of_range &) {
        throw exceptions::LiteralFormatError(
            literal, "Literal value size is bigger than defined"
        );
    }

    if (size != 1) st.classname = std::format("const [{}:0]", size - 1);
    else st.classname = "const";

    st.length = size;
    st.low_idx = 0;
    st.high_idx = size - 1;
    st.iterable = size != 1;
    st.assignable = ObjectDesc::NO;
}

Const::Literal::operator uint8_t() const {
    if (st.length > 8)
        throw exceptions::LiteralFormatError(
            "Literal length is too much for integer conversion"
        );
    uint64_t res = 0;
    for (auto &val : values) {
        if (val.get_value() == Value::X)
            throw exceptions::LiteralFormatError(
                "Integer conversion of Unknown (X) state is not allowed"
            );
        if (val.get_value() == Value::Z)
            throw exceptions::LiteralFormatError(
                "Integer conversion of High-Impedant (Z) state is not allowed"
            );
        res <<= 1;
        res |= (bool)val.get_value();
    }
    return res;
}

}; // namespace r04HDL::frontend::ast
