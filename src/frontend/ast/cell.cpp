#include "frontend/ast/cell.hpp"
#include "backend/objects/cell.hpp"
#include "frontend/exceptions.hpp"

namespace r04HDL::frontend::ast {

Cell::Cell(unsigned line_no, unsigned cell_no) :
    line_no(line_no), cell_no(cell_no),
    st({
        .classname = "cell",
        .assignable = ObjectDesc::TRIGGER,
        .iterable = false,
    }) {}

std::unique_ptr<Object> Cell::copy() const {
    return std::make_unique<Cell>(*this);
}

void Cell::set_attr(ObjectDesc::AttributeType attr, uint8_t val) {
    switch (attr) {
    case ObjectDesc::ASSIGNED: st.attributes.assigned = val; break;
    case ObjectDesc::INPUT_OBJECT: break;
    case ObjectDesc::INCOMING_OBJECT: st.attributes.in_scope = !val; break;
    case ObjectDesc::OUTPUT_OBJECT:
        // выходной объект может быть присвоен только внутри модуля, для
        // которого он является выходным.
        if (val) st.classname = "output " + st.classname;
        else st.classname = std::format("cell", st.high_idx, st.low_idx);
        st.attributes.in_scope = val;
        break;
    case ObjectDesc::OUTCOMING_OBJECT: st.attributes.in_scope = val; break;
    }
}

const ObjectDesc &Cell::stats() const { return st; }

const Object &Cell::operator[](const engine::ID::value_type &id) const {
    if (id.is_index()) throw exceptions::NotIterableError(st);
    else throw exceptions::AttributeError(st, id.as_attribute());
}

void Cell::try_get() const {}

Unit::name_id &Cell::make_self(Unit &fr_u) {
    return refs = fr_u.make_object<backend::objects::Cell>(line_no, cell_no);
}

Unit::name_id &Cell::get_refs() {
    if (!refs.valid())
        throw std::runtime_error("Object has no backend reference yet");
    return refs;
}

}; // namespace r04HDL::frontend::ast
