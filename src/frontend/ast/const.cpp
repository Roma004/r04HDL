#include "frontend/ast/const.hpp"
#include "frontend/exceptions.hpp"

namespace r04HDL::frontend::ast {

Const::Const(std::string_view literal) : literal(literal) {}

std::unique_ptr<Object> Const::copy() const {
    return std::make_unique<Const>(*this);
}

const ObjectDesc &Const::stats() const { return literal.st; }

const Object &Const::operator[](const engine::ID::value_type &id) const {
    if (id.is_attribute())
        throw exceptions::AttributeError(literal.st, id.as_attribute());
    auto idx = id.as_index();
    signed msb = literal.st.high_idx;

    if (idx < 0 || idx > msb) throw exceptions::IndexError(literal.st, idx);
    return literal.values[idx];
}

void Const::set_attr(ObjectDesc::AttributeType attr, uint8_t val) { }

void Const::try_get() const {
    if (literal.st.length == 1) return;
    throw exceptions::BadValueConversionError(stats());
}

Unit::name_id &Const::make_self(Unit &fr_u) {
    if (literal.st.length == 1) return refs = literal.values[0].make_self(fr_u);
    auto arr = fr_u.make_array(literal.st.low_idx);
    for (auto &el : literal.values) arr.add_ref(el.make_self(fr_u));
    return refs = arr;
}

Unit::name_id &Const::get_refs() {
    if (!refs.valid())
        throw std::runtime_error("Object has no backend reference yet");
    return refs;
}

}; // namespace r04HDL::frontend::ast

