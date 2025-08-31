#include "frontend/ast/bus.hpp"
#include "frontend/ast/object.hpp"
#include "frontend/exceptions.hpp"
#include <stdexcept>

namespace r04HDL::frontend::ast {

Bus::Bus(signed high_idx, signed low_idx) :
    st({
        .length = (unsigned)std::abs(high_idx - low_idx) + 1,
        .low_idx = (unsigned)low_idx,
        .high_idx = (unsigned)high_idx,
        .classname = std::format("wire [{}:{}]", high_idx, low_idx),
        .assignable = ObjectDesc::CONNECT,
        .iterable = true,
    }) {
    wires.resize(st.length);
}

std::unique_ptr<Object> Bus::copy() const {
    return std::make_unique<Bus>(*this);
}

const ObjectDesc &Bus::stats() const { return st; }

void Bus::set_attr(ObjectDesc::AttributeType attr, uint8_t val) {
    switch (attr) {
    case ObjectDesc::ASSIGNED: st.attributes.assigned = val; break;
    case ObjectDesc::INPUT_OBJECT:
        // входной объект может быть присвоен только вне модуля, для которого он
        // является входным.
        if (val) st.classname = "input " + st.classname;
        else
            st.classname = std::format("wire [{}:{}]", st.high_idx, st.low_idx);
        st.attributes.in_scope = !val;
        break;
    case ObjectDesc::INCOMING_OBJECT: st.attributes.in_scope = !val; break;
    case ObjectDesc::OUTPUT_OBJECT:
        // выходной объект может быть присвоен только внутри модуля, для
        // которого он является выходным.
        if (val) st.classname = "output " + st.classname;
        else
            st.classname = std::format("wire [{}:{}]", st.high_idx, st.low_idx);
        st.attributes.in_scope = val;
        break;
    case ObjectDesc::OUTCOMING_OBJECT: st.attributes.in_scope = val; break;
    }
    for (auto &wire : wires) wire.set_attr(attr, val);
}

const Object &Bus::operator[](const engine::ID::value_type &id) const {
    if (id.is_attribute())
        throw exceptions::AttributeError(st, id.as_attribute());
    auto idx = id.as_index();
    signed lsb = std::min(st.low_idx, st.high_idx);
    signed msb = std::max(st.low_idx, st.high_idx);

    if (idx < lsb || idx > msb) throw exceptions::IndexError(st, idx);
    return wires[idx];
}

void Bus::try_get() const {
    if (st.length == 1) return;
    throw exceptions::BadValueConversionError(st);
}

Unit::name_id &Bus::make_self(Unit &fr_u) {
    if (st.length == 1) return refs = wires.front().make_self(fr_u);
    refs = fr_u.make_array(st.low_idx);
    for (auto &wire : wires) refs.arr().add_ref(wire.make_self(fr_u));
    return refs;
}

Unit::name_id &Bus::get_refs() {
    if (!refs.valid())
        throw std::runtime_error("Object has no backend reference yet");
    return refs;
}

}; // namespace r04HDL::frontend::ast

