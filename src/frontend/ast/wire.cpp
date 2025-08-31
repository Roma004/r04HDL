#include "frontend/ast/wire.hpp"
#include "backend/objects/wire.hpp"
#include "frontend/exceptions.hpp"
#include "frontend/unit.hpp"
#include <stdexcept>

namespace r04HDL::frontend::ast {

Wire::Wire() :
    st({
        .classname = "wire",
        .assignable = ObjectDesc::CONNECT,
        .iterable = false,
    }) {}

std::unique_ptr<Object> Wire::copy() const {
    return std::make_unique<Wire>(*this);
}

void Wire::set_attr(ObjectDesc::AttributeType attr, uint8_t val) {
    switch (attr) {
    case ObjectDesc::ASSIGNED: st.attributes.assigned = val; break;
    case ObjectDesc::INPUT_OBJECT:
        // входной объект может быть присвоен только вне модуля, для которого он
        // является входным.
        if (val) st.classname = "input " + st.classname;
        else st.classname = std::format("wire", st.high_idx, st.low_idx);
        st.attributes.in_scope = !val;
        break;
    case ObjectDesc::INCOMING_OBJECT: st.attributes.in_scope = !val; break;
    case ObjectDesc::OUTPUT_OBJECT:
        // выходной объект может быть присвоен только внутри модуля, для
        // которого он является выходным.
        if (val) st.classname = "output " + st.classname;
        else st.classname = std::format("wire", st.high_idx, st.low_idx);
        st.attributes.in_scope = val;
        break;
    case ObjectDesc::OUTCOMING_OBJECT: st.attributes.in_scope = val; break;
    }
}

const ObjectDesc &Wire::stats() const { return st; }

const Object &Wire::operator[](const engine::ID::value_type &id) const {
    if (id.is_index()) throw exceptions::NotIterableError(st);
    else throw exceptions::AttributeError(st, id.as_attribute());
}

void Wire::try_get() const {}

Unit::name_id &Wire::make_self(Unit &fr_u) {
    return refs = fr_u.make_object<backobj::Wire>();
}

Unit::name_id &Wire::get_refs() {
    if (!refs.valid())
        throw std::runtime_error("Object has no backend reference yet");
    return refs;
}

}; // namespace r04HDL::frontend::ast

