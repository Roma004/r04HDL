#include "frontend/ast/if-cond.hpp"
#include "frontend/ast/object.hpp"
#include "frontend/ast/operations/operator.hpp"
#include "frontend/common.hpp"
#include "frontend/engine/id.hpp"
#include "frontend/exceptions.hpp"
#include "frontend/unit.hpp"

namespace r04HDL::frontend::ast {

IfCond::IfCond(const engine::UnitSchema &u, engine::ID &&id) :
    st({
        .assignable = ObjectDesc::NO,
        .iterable = false,
    }),
    u(u), cond(std::move(id)) {
    const ast::Object &obj = u.get_object(cond);
    const auto &s = obj.stats();
    if (!s.iterable) obj.try_get();
    else obj[s.low_idx].try_get();
    st.classname = s.classname;
}

std::unique_ptr<Object> IfCond::copy() const {
    return std::make_unique<IfCond>(*this);
}

void IfCond::set_attr(ObjectDesc::AttributeType attr, uint8_t val) {}

const ObjectDesc &IfCond::stats() const { return st; }

const Object &IfCond::operator[](const engine::ID::value_type &id) const {
    if (id.is_index()) throw exceptions::NotIterableError(st);
    else throw exceptions::AttributeError(st, id.as_attribute());
}

void IfCond::try_get() const {}

Unit::name_id &IfCond::make_self(Unit &fr_u) {
    const ast::Object &obj = u.get_object(cond);
    const auto &s = obj.stats();
    Unit::name_id &obj_refs = get_refs_by_id(u, cond);
    if (obj_refs.is_object()) return refs = obj_refs;
    return refs = util::make_reduce<operators::LogicOr::op_type>(
               fr_u, obj_refs.arr()
           );
}

Unit::name_id &IfCond::get_refs() {
    if (!refs.valid())
        throw std::runtime_error("Object has no backend reference yet");
    return refs;
}

}; // namespace r04HDL::frontend::ast

