#pragma once

#include "frontend/common.hpp"
#include "frontend/engine/id.hpp"
#include "frontend/engine/unit-schema.hpp"
#include "frontend/expressions/expression.hpp"
#include "frontend/unit.hpp"
#include <stdexcept>

namespace r04HDL::frontend::expr {

// TODO: move to cpp file
class Sentence : public Expression {
  public:
    Sentence(const engine::UnitSchema &u, engine::ID &&a, engine::ID &&b) :
        left(std::move(a)), right(std::move(b)), u(u) {
        u.check_assignable(left, right, ast::ObjectDesc::TRIGGER);
    }

    Sentence(
        const Sentence &snt,
        const engine::UnitSchema &u,
        const engine::ID::value_type &ext
    ) : u(u), left(snt.left), right(snt.right) {
        left.extend(ext);
        right.extend(ext);
    }

    std::unique_ptr<Expression> copy(
        const engine::UnitSchema &new_u, const engine::ID::value_type &name_ext
    ) const override {
        auto res = std::make_unique<Sentence>(*this, new_u, name_ext);
        return res;
    }

    Unit::stmt_id make_self(Unit::stmt_id id) override {
        return refs = id.make_sentence(
                   get_refs_by_id(u, left), get_refs_by_id(u, right)
               );
    }

    void add_expr(std::unique_ptr<Expression> &&ptr) override {
        throw std::runtime_error("Can't add expression to sentence");
    }

  private:

    const engine::UnitSchema &u;
    engine::ID left;
    engine::ID right;
    Unit::stmt_id refs;
};

}; // namespace r04HDL::frontend::expr
