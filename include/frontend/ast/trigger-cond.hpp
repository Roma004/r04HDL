#pragma once
#include "frontend/ast/object.hpp"
#include "frontend/engine/id.hpp"
#include "frontend/engine/unit-schema.hpp"
#include <vector>

namespace r04HDL::frontend::ast {

class TriggerCond : public Object {
  public:
    enum TriggerAt { POSEDGE, NEGEDGE };
    using trigger_cond = std::pair<TriggerAt, engine::ID>;

    TriggerCond(engine::UnitSchema &);
    std::unique_ptr<Object> copy() const override;
    void add_condition(trigger_cond &&);
    const ObjectDesc &stats() const override;
    const Object &operator[](const engine::ID::value_type &) const override;
    void try_get() const override;
    void set_attr(ObjectDesc::AttributeType, uint8_t) override;
    Unit::name_id &make_self(Unit &) override;
    Unit::name_id &get_refs() override;

  private:
    ObjectDesc st;
    std::vector<trigger_cond> conds;
    engine::UnitSchema &u;
    Unit::name_id refs;
};

}; // namespace r04HDL::frontend::ast

