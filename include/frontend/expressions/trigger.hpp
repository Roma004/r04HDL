#pragma once

#include "frontend/common.hpp"
#include "frontend/expressions/expression.hpp"

namespace r04HDL::frontend::expr {

class Trigger : public Expression {
  public:
    Trigger(const engine::UnitSchema &u, engine::ID &&cond_id) noexcept :
        cond(std::move(cond_id)), u(u) {}

    std::unique_ptr<Expression> copy(
        const engine::UnitSchema &new_u, const engine::ID::value_type &name_ext
    ) const override {
        engine::ID copy_cond(cond);
        copy_cond.extend(name_ext);
        auto res = std::make_unique<Trigger>(new_u, std::move(copy_cond));
        for (auto &expr : exprs)
            res->add_expr(std::move(expr->copy(new_u, name_ext)));
        return res;
    }

    Unit::stmt_id make_self(Unit::stmt_id id) override {
        refs = id.make_trigger(get_refs_by_id(u, cond));
        for (auto &expr : exprs) expr->make_self(refs);
        return refs;
    }

    void add_expr(std::unique_ptr<Expression> &&ptr) override {
        exprs.emplace_back(std::move(ptr));
    }

  private:
    const engine::UnitSchema &u;
    engine::ID cond;
    std::vector<std::unique_ptr<Expression>> exprs;
    Unit::stmt_id refs;
};

}; // namespace r04HDL::frontend::expr

