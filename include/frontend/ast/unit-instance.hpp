#pragma once
#include "common/unordered-map.hpp"
#include "frontend/ast/object.hpp"
#include "frontend/engine/unit-schema.hpp"
#include <memory>

namespace r04HDL::frontend::ast {

class UnitInstance : public Object {
  public:
    UnitInstance(const engine::UnitSchema &);
    std::unique_ptr<Object> copy() const override;
    const ObjectDesc &stats() const override;
    const Object &operator[](const engine::ID::value_type &) const override;
    void try_get() const override;
    void set_attr(ObjectDesc::AttributeType, uint8_t) override;
    Unit::name_id &make_self(Unit &) override;
    Unit::name_id &get_refs() override;

  private:
    ObjectDesc st;
    const engine::UnitSchema &schema;
    Unit::name_id refs;
    StringUMap<std::unique_ptr<Object>> inouts;
};

}; // namespace r04HDL::frontend::ast
