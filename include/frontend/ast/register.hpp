#pragma once
#include "frontend/ast/cell.hpp"
#include "frontend/ast/object.hpp"

namespace r04HDL::frontend::ast {

class Register : public Object {
  public:
    Register(unsigned high_idx, unsigned low_idx, unsigned line_no);
    std::unique_ptr<Object> copy() const override;
    const ObjectDesc &stats() const override;
    const Object &operator[](const engine::ID::value_type &) const override;
    void try_get() const override;
    void set_attr(ObjectDesc::AttributeType, uint8_t) override;
    Unit::name_id &make_self(Unit &) override;
    Unit::name_id &get_refs() override;

  private:
    ObjectDesc st;
    std::vector<Cell> cells;
    Unit::name_id refs;
};

}; // namespace r04HDL::frontend::ast

