#pragma once

#include "backend/fpga.hpp"
#include "backend/objects/invertor.hpp"
#include <backend/backend.hpp>
#include <concepts>

namespace r04HDL::frontend::ast::operators {
using r04HDL::backend::engine::Value;

template <class Func>
concept ValueFuncUnary = requires {
    { Func::op_is_logic } -> std::convertible_to<bool>;
    { Func::op_name } -> std::convertible_to<std::string_view>;
    requires backend::ObjectType<typename Func::op_type>;
    requires Func::op_is_binary == false;
};

template <class Func>
concept ValueFuncBinary = requires {
    { Func::op_is_logic } -> std::convertible_to<bool>;
    { Func::op_name } -> std::convertible_to<std::string_view>;
    requires backend::ObjectType<typename Func::op_type>;
    requires Func::op_is_binary == true;
};

template<class Func>
concept ValueFunc = ValueFuncUnary<Func> || ValueFuncBinary<Func>;

// Unary operators
struct LogicNot {
  public:
    constexpr static bool op_is_logic = true;
    constexpr static bool op_is_binary = false;
    constexpr static std::string_view op_name = "LogicNOT";
    using op_type = backend::objects::Invertor;
};

struct BitwiseNot {
  public:
    constexpr static bool op_is_logic = false;
    constexpr static bool op_is_binary = false;
    constexpr static std::string_view op_name = "BitwiseNOT";
    using op_type = backend::objects::Invertor;
};

// Binary operators
struct LogicAnd {
  public:
    constexpr static bool op_is_logic = true;
    constexpr static bool op_is_binary = true;
    constexpr static std::string_view op_name = "LogicAND";
    using op_type = backend::objects::Operation<backend::objects::_and>;
};

struct LogicOr {
  public:
    constexpr static bool op_is_logic = true;
    constexpr static bool op_is_binary = true;
    constexpr static std::string_view op_name = "LogicOR";
    using op_type = backend::objects::Operation<backend::objects::_or>;
};

struct BitwiseAnd {
  public:
    constexpr static bool op_is_logic = false;
    constexpr static bool op_is_binary = true;
    constexpr static std::string_view op_name = "BitwiseAND";
    using op_type = backend::objects::Operation<backend::objects::_and>;
};

struct BitwiseOr {
  public:
    constexpr static bool op_is_logic = false;
    constexpr static bool op_is_binary = true;
    constexpr static std::string_view op_name = "BitwiseOR";
    using op_type = backend::objects::Operation<backend::objects::_or>;
};

struct BitwiseXor {
  public:
    constexpr static bool op_is_logic = false;
    constexpr static bool op_is_binary = true;
    constexpr static std::string_view op_name = "BitwiseXOR";
    using op_type = backend::objects::Operation<backend::objects::_xor>;
};

struct Concatenation {};

static_assert(ValueFunc<LogicNot>);
static_assert(ValueFunc<BitwiseNot>);
static_assert(ValueFunc<LogicAnd>);
static_assert(ValueFunc<LogicOr>);
static_assert(ValueFunc<BitwiseAnd>);
static_assert(ValueFunc<BitwiseOr>);
static_assert(ValueFunc<BitwiseXor>);

static_assert(ValueFuncUnary<LogicNot>);
static_assert(ValueFuncUnary<BitwiseNot>);
static_assert(ValueFuncBinary<LogicAnd>);
static_assert(ValueFuncBinary<LogicOr>);
static_assert(ValueFuncBinary<BitwiseAnd>);
static_assert(ValueFuncBinary<BitwiseOr>);
static_assert(ValueFuncBinary<BitwiseXor>);

}; // namespace r04HDL::backend::objects::operators
