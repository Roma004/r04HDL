#pragma once
#include "frontend/ast/object.hpp"
#include <memory>

namespace r04HDL::frontend::ast {

class Array : public Object {
  public:
    Array(unsigned size, std::unique_ptr<Object> &&of_type);
    Array(const Array &);
    std::unique_ptr<Object> copy() const override;
    const ObjectDesc &stats() const override;
    const Object &operator[](const engine::ID::value_type &) const override;
    void try_get() const override;
    void set_attr(ObjectDesc::AttributeType, uint8_t) override;
    Unit::name_id &make_self(Unit &) override;
    Unit::name_id &get_refs() override;

  private:
    ObjectDesc st;
    std::vector<std::unique_ptr<Object>> elements;
    Unit::name_id refs;
};

}; // namespace r04HDL::frontend::ast
