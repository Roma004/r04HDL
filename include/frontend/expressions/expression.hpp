#pragma once

#include "frontend/unit.hpp"
#include <concepts>
#include <memory>

namespace r04HDL::frontend::engine {
class UnitSchema;
};

namespace r04HDL::frontend::expr {

class Expression {
  public:
    virtual ~Expression() = default;
    virtual Unit::stmt_id make_self(Unit::stmt_id) = 0;
    virtual void add_expr(std::unique_ptr<Expression> &&) = 0;
    virtual std::unique_ptr<Expression> copy(
        const engine::UnitSchema &new_u, const engine::ID::value_type &name_ext
    ) const = 0;
};

template <class T>
concept ExpressionType = std::derived_from<T, Expression>;

}; // namespace r04HDL::frontend::expr

