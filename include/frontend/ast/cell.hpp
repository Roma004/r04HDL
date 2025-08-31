#pragma once
#include "frontend/ast/object.hpp"

namespace r04HDL::frontend::ast {

class Cell : public Object {
  public:
    Cell(unsigned line_no, unsigned cell_no);
    const ObjectDesc &stats() const override;
    std::unique_ptr<Object> copy() const override;
    const Object &operator[](const engine::ID::value_type &) const override;
    void try_get() const override;
    void set_attr(ObjectDesc::AttributeType, uint8_t) override;
    Unit::name_id &make_self(Unit &) override;
    Unit::name_id &get_refs() override;

  private:
    ObjectDesc st;
    Unit::name_id refs;
    unsigned line_no;
    unsigned cell_no;
};

}; // namespace r04HDL::frontend::ast
