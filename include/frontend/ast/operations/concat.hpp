#pragma once

#include "frontend/ast/object.hpp"
#include "frontend/engine/id.hpp"
#include "frontend/engine/unit-schema.hpp"

namespace r04HDL::frontend::ast {

class OperationConcat : public Object {
  public:
    OperationConcat(
        engine::UnitSchema &u, engine::ID &&arg1, engine::ID &&arg2
    );
    std::unique_ptr<Object> copy() const override;
    const ObjectDesc &stats() const override;
    const Object &operator[](const engine::ID::value_type &) const override;
    void try_get() const override;
    void set_attr(ObjectDesc::AttributeType, uint8_t) override;
    Unit::name_id &make_self(Unit &) override;
    Unit::name_id &get_refs() override;

  private:
    engine::UnitSchema &u;
    engine::ID arg1;
    engine::ID arg2;
    ObjectDesc st;
    Unit::name_id refs;
};

} // namespace r04HDL::frontend::ast
