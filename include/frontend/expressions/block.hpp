#pragma once

#include "frontend/expressions/expression.hpp"
#include <memory>
#include <vector>

namespace r04HDL::frontend::expr {

// TODO: move to cpp file
class Block : public Expression {
  public:
    Block() = default;

    std::unique_ptr<Expression> copy(
        const engine::UnitSchema &new_u, const engine::ID::value_type &name_ext
    ) const override {
        auto res = std::make_unique<Block>();
        for (auto &expr : exprs)
            res->add_expr(std::move(expr->copy(new_u, name_ext)));
        return res;
    }

    Unit::stmt_id make_self(Unit::stmt_id id) override {
        refs = id.make_block();
        for (auto &expr : exprs) expr->make_self(refs);
        return refs;
    }

    void add_expr(std::unique_ptr<Expression> &&ptr) override {
        exprs.emplace_back(std::move(ptr));
    }

  private:
    std::vector<std::unique_ptr<Expression>> exprs;
    Unit::stmt_id refs;
};

}; // namespace r04HDL::frontend::expr
