#include "frontend/ast/const-value.hpp"
#include "frontend/exceptions.hpp"
#include "backend/objects/const-value.hpp"

namespace r04HDL::frontend::ast {

ConstValue::ConstValue(backend::engine::Value val) :
    st({
        .length = 1,
        .classname = "value",
        .assignable = ObjectDesc::NO,
        .iterable = false,
    }), val(val) {}

std::unique_ptr<Object> ConstValue::copy() const {
    return std::make_unique<ConstValue>(*this);
}

const ObjectDesc &ConstValue::stats() const { return st; }

const Object &ConstValue::operator[](const engine::ID::value_type &id) const {
    if (id.is_index()) throw exceptions::NotIterableError(st);
    else throw exceptions::AttributeError(st, id.as_attribute());
}

void ConstValue::set_attr(ObjectDesc::AttributeType attr, uint8_t val) { }

void ConstValue::try_get() const {}

Unit::name_id &ConstValue::make_self(Unit &fr_u) {
    return refs = fr_u.make_object<backobj::ConstValue>(val);
}

Unit::name_id &ConstValue::get_refs() {
    if (!refs.valid())
        throw std::runtime_error("Object has no backend reference yet");
    return refs;
}

}; // namespace r04HDL::frontend::ast

