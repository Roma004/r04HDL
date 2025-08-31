#pragma once

#include "frontend/ast/operations/concat.hpp"
#include "frontend/ast/operations/schema.hpp"
#include <type_traits>

namespace r04HDL::frontend::ast {

template <typename Op, typename = void> struct OperationSelector {
    static_assert(false, "Unknown operation");
};

template <typename Op>
struct OperationSelector<Op, std::enable_if_t<operators::ValueFunc<Op>>> {
    using type = OperationSchema<Op>;
};

template <typename Op>
struct OperationSelector<
    Op,
    std::enable_if_t<std::is_same_v<Op, operators::Concatenation>>> {
    using type = OperationConcat;
};

template <typename T> using Operation = OperationSelector<T>::type;

static_assert(std::is_same_v<
              Operation<operators::LogicNot>,
              OperationSchema<operators::LogicNot>>);
static_assert(std::is_same_v<
              Operation<operators::BitwiseNot>,
              OperationSchema<operators::BitwiseNot>>);
static_assert(std::is_same_v<
              Operation<operators::BitwiseAnd>,
              OperationSchema<operators::BitwiseAnd>>);
static_assert(std::is_same_v<
              Operation<operators::Concatenation>,
              OperationConcat>);

}; // namespace r04HDL::frontend::ast
