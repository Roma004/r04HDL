#include "frontend/ast/operations/concat.hpp"
#include "frontend/ast/object.hpp"
#include "frontend/common.hpp"
#include "frontend/engine/id.hpp"
#include "frontend/exceptions.hpp"

namespace r04HDL::frontend::ast {

OperationConcat::OperationConcat(
    engine::UnitSchema &u, engine::ID &&a, engine::ID &&b
) :
    st({
        .assignable = ObjectDesc::NO,
        .iterable = true,
    }),
    u(u), arg1(std::move(a)), arg2(std::move(b)) {
    check_op_argument(u, arg1);
    check_op_argument(u, arg2);
    auto s1 = u.get_object(arg1).stats();
    auto s2 = u.get_object(arg2).stats();

    st.length = s1.length + s2.length;
    st.low_idx = 0;
    st.high_idx = st.length - 1;
    st.classname = std::format("{} >< {}", s1.classname, s2.classname);
}

std::unique_ptr<Object> OperationConcat::copy() const {
    return std::make_unique<OperationConcat>(*this);
}

void OperationConcat::set_attr(ObjectDesc::AttributeType, uint8_t) {}

void OperationConcat::try_get() const {
    throw exceptions::BadValueConversionError(st);
}

const Object &OperationConcat::operator[](const engine::ID::value_type &id
) const {
    if (id.is_attribute())
        throw exceptions::AttributeError(st, id.as_attribute());
    auto idx = id.as_index();
    if (idx < 0 || idx > st.high_idx) throw exceptions::IndexError(st, idx);
    const Object &obj1 = u.get_object(arg1);
    const Object &obj2 = u.get_object(arg2);
    auto s1 = obj1.stats();
    auto s2 = obj2.stats();
    if (!s2.iterable && idx == 0) return obj2;
    if (!s1.iterable && idx == s2.length) return obj1;

    if (idx < s2.length) return obj2[s2.low_idx];
    return obj1[s1.low_idx];
}

const ObjectDesc &OperationConcat::stats() const { return st; }

Unit::name_id &OperationConcat::make_self(Unit &fr_u) {
    using namespace std::ranges;
    auto arr = fr_u.make_array(st.low_idx);
    auto copy_arg = [this, &arr](const engine::ID &arg) {
        auto arg_refs = get_refs_by_id(u, arg);
        if (arg_refs.is_object()) arr.add_ref(arg_refs);
        else
            for (auto &sub : arg_refs.arr()) arr.add_ref(sub);
    };
    copy_arg(arg2);
    copy_arg(arg1);
    return refs = arr;
}

Unit::name_id &OperationConcat::get_refs() {
    if (!refs.valid())
        throw std::runtime_error("Object has no backend reference yet");
    return refs;
}

}; // namespace r04HDL::frontend::ast
