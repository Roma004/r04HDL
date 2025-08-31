#pragma once

#include "frontend/common.hpp"
#include "frontend/engine/unit-schema.hpp"
#include "frontend/expressions/expression.hpp"
#include <memory>
#include <stdexcept>

namespace r04HDL::frontend::expr {

// TODO: move to cpp file
class ConditionalSentence : public Expression {
  public:
    ConditionalSentence(const engine::UnitSchema &u, engine::ID &&cond_id) :
        cond(std::move(cond_id)), u(u) {}

    std::unique_ptr<Expression> copy(
        const engine::UnitSchema &new_u, const engine::ID::value_type &name_ext
    ) const override {
        engine::ID copy_cond(cond);
        copy_cond.extend(name_ext);
        auto res =
            std::make_unique<ConditionalSentence>(new_u, std::move(copy_cond));

        if (if_branch) res->add_expr(if_branch->copy(new_u, name_ext));
        if (else_branch) res->add_expr(else_branch->copy(new_u, name_ext));
        return res;
    }

    Unit::stmt_id make_self(Unit::stmt_id id) override {
        refs = id.make_conditional(get_refs_by_id(u, cond));
        if_branch->make_self(refs);
        if (else_branch != nullptr) else_branch->make_self(refs);
        return refs;
    }

    void add_expr(std::unique_ptr<Expression> &&ptr) override {
        if (!if_branch) if_branch = std::move(ptr);
        else if (!else_branch) else_branch = std::move(ptr);
        else
            throw std::runtime_error(
                "Attempt to add third branch to conditional stmt"
            );
    }

  private:
    const engine::UnitSchema &u;
    engine::ID cond;
    std::unique_ptr<Expression> if_branch;
    std::unique_ptr<Expression> else_branch;
    Unit::stmt_id refs;
};

}; // namespace r04HDL::frontend::expr

