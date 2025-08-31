#include "frontend/ast/array.hpp"
#include "frontend/ast/object.hpp"
#include "frontend/exceptions.hpp"
#include <memory>
#include <ranges>

namespace r04HDL::frontend::ast {

Array::Array(unsigned size, std::unique_ptr<Object> &&of_type) :
    elements(size),
    st({
        .length = size,
        .low_idx = 0,
        .high_idx = size - 1,
        .classname = std::format("{} [{}]", of_type->stats().classname, size),
        .assignable = ObjectDesc::NO,
        .iterable = true,
    }) {
    elements[0] = std::move(of_type);
    for (auto &el : elements | std::views::drop(1))
        el = std::move(elements[0]->copy());
}

Array::Array(const Array &o) : elements(o.elements.size()), st(o.st) {
    for (auto &&[this_el, o_el] : std::views::zip(elements, o.elements)) {
        this_el = std::move(o_el->copy());
    }
}

std::unique_ptr<Object> Array::copy() const {
    return std::make_unique<Array>(*this);
}

const ObjectDesc &Array::stats() const { return st; }

void Array::set_attr(ObjectDesc::AttributeType, uint8_t) {}

const Object &Array::operator[](const engine::ID::value_type &id) const {
    if (id.is_attribute())
        throw exceptions::AttributeError(st, id.as_attribute());
    auto idx = id.as_index();
    if (idx < st.low_idx || idx > st.high_idx)
        throw exceptions::IndexError(st, idx);
    return *elements[idx];
}

void Array::try_get() const {
    if (st.length == 1) elements[0]->try_get();
    throw exceptions::BadValueConversionError(st);
}

Unit::name_id &Array::make_self(Unit &fr_u) {
    refs = fr_u.make_array(st.low_idx);
    for (auto &el : elements) refs.arr().add_ref(el->make_self(fr_u));
    return refs;
}

Unit::name_id &Array::get_refs() {
    if (!refs.valid())
        throw std::runtime_error("Object has no backend reference yet");
    return refs;
}

}; // namespace r04HDL::frontend::ast

