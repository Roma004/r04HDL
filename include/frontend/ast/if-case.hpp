#pragma once

#include "frontend/ast/const-value.hpp"
#include "frontend/ast/if-cond.hpp"
#include "frontend/ast/object.hpp"
#include "frontend/engine/id.hpp"
#include "frontend/engine/unit-schema.hpp"
#include <memory>

namespace r04HDL::frontend::ast {

class IfCase : public Object {
  public:
    IfCase(
        const engine::UnitSchema &u,
        engine::ID &&cond,
        engine::ID &&if1,
        engine::ID &&if0
    );
    std::unique_ptr<Object> copy() const override;
    const ObjectDesc &stats() const override;
    const Object &operator[](const engine::ID::value_type &) const override;
    void try_get() const override;
    void set_attr(ObjectDesc::AttributeType, uint8_t) override;
    Unit::name_id &make_self(Unit &) override;
    Unit::name_id &get_refs() override;

  private:
    const engine::UnitSchema &u;
    IfCond _cond;
    engine::ID _if_1;
    engine::ID _if_0;
    ObjectDesc st;
    Unit::name_id refs;
    ConstValue out;
};

} // namespace r04HDL::frontend::ast

