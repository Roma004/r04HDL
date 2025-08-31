#include "frontend/ast/if-case.hpp"
#include "backend/objects/multiplexor.hpp"
#include "frontend/ast/object.hpp"
#include "frontend/common.hpp"
#include "frontend/engine/id.hpp"
#include "frontend/exceptions.hpp"
#include <memory>
#include <ranges>
#include <stdexcept>

namespace r04HDL::frontend::ast {

IfCase::IfCase(
    const engine::UnitSchema &u,
    engine::ID &&cond_id,
    engine::ID &&if_1_id,
    engine::ID &&if_0_id
) :
    st({.classname = "ternary if", .assignable = ObjectDesc::NO}), u(u),
    _if_1(std::move(if_1_id)), _if_0(std::move(if_0_id)),
    _cond(IfCond(u, std::move(cond_id))) {

    check_op_argument(u, _if_1);
    check_op_argument(u, _if_0);
    const auto &s1 = u.get_object(_if_1).stats();
    const auto &s2 = u.get_object(_if_0).stats();

    if (s1.length != s2.length) throw exceptions::TypeLengthMismatch(st, s2);
    if (s1.iterable != s2.iterable)
        throw exceptions::TypeIterableMismatch(st, s2);

    st.length = s1.length;
    st.low_idx = 0;
    st.high_idx = st.length - 1;
    st.iterable = s1.iterable;
}

std::unique_ptr<Object> IfCase::copy() const {
    throw std::runtime_error("Attempt to copy temporary object");
}

void IfCase::set_attr(ObjectDesc::AttributeType, uint8_t) {}

void IfCase::try_get() const {
    if (st.length != 1) throw exceptions::BadValueConversionError(st);
}

const Object &IfCase::operator[](const engine::ID::value_type &id) const {
    if (id.is_attribute())
        throw exceptions::AttributeError(st, id.as_attribute());
    if (!st.iterable) throw exceptions::NotIterableError(st);
    auto idx = id.as_index();
    if (idx < 0 || idx > st.high_idx) throw exceptions::IndexError(st, idx);
    return out;
}

const ObjectDesc &IfCase::stats() const { return st; }

Unit::name_id &IfCase::make_self(Unit &fr_u) {
    Unit::name_id &refs1 = get_refs_by_id(u, _if_1);
    Unit::name_id &refs0 = get_refs_by_id(u, _if_0);
    Unit::name_id &cond_refs = _cond.make_self(fr_u);

    if (refs1.is_object())
        refs = fr_u.make_object<backobj::Multiplexor>(
            cond_refs.obj(), refs1.obj(), refs0.obj()
        );
    else {
        refs = fr_u.make_array(st.low_idx);
        for (auto &&[a, b] : std::views::zip(refs1.arr(), refs0.arr()))
            refs.arr().add_ref(fr_u.make_object<backobj::Multiplexor>(
                cond_refs.obj(), a.obj(), b.obj()
            ));
    }
    return refs;
}

Unit::name_id &IfCase::get_refs() {
    if (!refs.valid())
        throw std::runtime_error("Object has no backend reference yet");
    return refs;
}

}; // namespace r04HDL::frontend::ast
