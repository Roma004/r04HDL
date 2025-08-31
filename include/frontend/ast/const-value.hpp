#pragma once
#include "backend/engine/value.hpp"
#include "frontend/ast/object.hpp"

namespace r04HDL::frontend::ast {

class ConstValue : public Object {
  public:
    ConstValue(backend::engine::Value = 0);

    const ObjectDesc &stats() const override;
    std::unique_ptr<Object> copy() const override;
    const Object &operator[](const engine::ID::value_type &) const override;
    void try_get() const override;
    void set_attr(ObjectDesc::AttributeType, uint8_t) override;
    Unit::name_id &make_self(Unit &) override;
    Unit::name_id &get_refs() override;

    backend::engine::Value get_value() const noexcept { return val; }

  private:
    ObjectDesc st;
    backend::engine::Value val = 0;
    Unit::name_id refs;
};

}; // namespace r04HDL::frontend::ast

