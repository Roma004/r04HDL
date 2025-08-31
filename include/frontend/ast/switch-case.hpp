#pragma once

#include "frontend/ast/const-value.hpp"
#include "frontend/ast/const.hpp"
#include "frontend/ast/object.hpp"
#include "frontend/engine/id.hpp"
#include "frontend/engine/unit-schema.hpp"
#include <memory>

namespace r04HDL::frontend::ast {

class SwitchCase : public Object {
  public:
    SwitchCase(
        const engine::UnitSchema &u,
        engine::ID &&cond
    );
    void add_case(const Const::Literal &, engine::ID &&case_variant);
    void add_default(const engine::ID &case_variant);
    std::unique_ptr<Object> copy() const override;
    const ObjectDesc &stats() const override;
    const Object &operator[](const engine::ID::value_type &) const override;
    void try_get() const override;
    void set_attr(ObjectDesc::AttributeType, uint8_t) override;
    Unit::name_id &make_self(Unit &) override;
    Unit::name_id &get_refs() override;

  private:
    const engine::UnitSchema &u;
    engine::ID _target;
    std::vector<std::optional<engine::ID>> _cases;
    ObjectDesc st;
    Unit::name_id refs;
    ConstValue out;
};

} // namespace r04HDL::frontend::ast

