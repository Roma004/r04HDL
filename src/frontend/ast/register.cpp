#include "frontend/ast/register.hpp"
#include "frontend/exceptions.hpp"
#include <ranges>

namespace r04HDL::frontend::ast {

Register::Register(unsigned high_idx, unsigned low_idx, unsigned line_no) :
    st({
        .length = (unsigned)std::abs((signed)high_idx - (signed)low_idx) + 1,
        .low_idx = low_idx,
        .high_idx = high_idx,
        .classname = std::format("register [{}:{}]", high_idx, low_idx),
        .assignable = ObjectDesc::TRIGGER,
        .iterable = true,
    }) {
    for (unsigned idx : std::views::iota(0u, st.length))
        cells.emplace_back(line_no, idx);
}

std::unique_ptr<Object> Register::copy() const {
    return std::make_unique<Register>(*this);
}

const ObjectDesc &Register::stats() const { return st; }

void Register::set_attr(ObjectDesc::AttributeType attr, uint8_t val) {
    switch (attr) {
    case ObjectDesc::ASSIGNED: st.attributes.assigned = val; break;
    case ObjectDesc::INPUT_OBJECT: break;
    case ObjectDesc::INCOMING_OBJECT: st.attributes.in_scope = !val; break;
    case ObjectDesc::OUTPUT_OBJECT:
        // выходной объект может быть присвоен только внутри модуля, для
        // которого он является выходным.
        if (val) st.classname = "output " + st.classname;
        else
            st.classname =
                std::format("register [{}:{}]", st.high_idx, st.low_idx);
        st.attributes.in_scope = val;
        break;
    case ObjectDesc::OUTCOMING_OBJECT: st.attributes.in_scope = val; break;
    }
    for (auto &cell : cells) cell.set_attr(attr, val);
}

const Object &Register::operator[](const engine::ID::value_type &id) const {
    if (id.is_attribute())
        throw exceptions::AttributeError(st, id.as_attribute());
    auto idx = id.as_index();
    signed lsb = std::min(st.low_idx, st.high_idx);
    signed msb = std::max(st.low_idx, st.high_idx);

    if (idx < lsb || idx > msb) throw exceptions::IndexError(st, idx);
    return cells[idx];
}

void Register::try_get() const {
    if (st.length == 1) return;
    throw exceptions::BadValueConversionError(st);
}

Unit::name_id &Register::make_self(Unit &fr_u) {
    if (st.length == 1) return refs = cells.front().make_self(fr_u);
    refs = fr_u.make_array(st.low_idx);
    for (auto &cell : cells) refs.arr().add_ref(cell.make_self(fr_u));
    return refs;
}

Unit::name_id &Register::get_refs() {
    if (!refs.valid())
        throw std::runtime_error("Object has no backend reference yet");
    return refs;
}

}; // namespace r04HDL::frontend::ast

