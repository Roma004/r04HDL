#pragma once

#include "frontend/ast/const-value.hpp"
#include "frontend/ast/object.hpp"
#include "frontend/ast/operations/operator.hpp"
#include "frontend/common.hpp"
#include "frontend/engine/unit-schema.hpp"
#include "frontend/exceptions.hpp"
#include <format>
#include <memory>
#include <ranges>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace r04HDL::frontend::ast {

template <operators::ValueFunc _Funct> class OperationSchema : public Object {
  public:
    OperationSchema(engine::UnitSchema &u, engine::ID &&arg)
        requires(operators::ValueFuncUnary<_Funct>);

    OperationSchema(engine::UnitSchema &u, engine::ID &&arg1, engine::ID &&arg2)
        requires(operators::ValueFuncBinary<_Funct>);

    std::unique_ptr<Object> copy() const override;
    const ObjectDesc &stats() const override;
    const Object &operator[](const engine::ID::value_type &) const override;
    void try_get() const override;
    void set_attr(ObjectDesc::AttributeType, uint8_t) override;
    Unit::name_id &make_self(Unit &) override;
    Unit::name_id &get_refs() override;

  private:
    void build(Unit &)
        requires(operators::ValueFuncUnary<_Funct> && !_Funct::op_is_logic);
    void build(Unit &)
        requires(operators::ValueFuncBinary<_Funct> && !_Funct::op_is_logic);
    void build(Unit &)
        requires(operators::ValueFuncUnary<_Funct> && _Funct::op_is_logic);
    void build(Unit &)
        requires(operators::ValueFuncBinary<_Funct> && _Funct::op_is_logic);

    struct uanry_args {
        engine::ID v;
    };
    struct binary_args {
        engine::ID a;
        engine::ID b;
    };
    using args_t = std::conditional_t<
        operators::ValueFuncUnary<_Funct>,
        uanry_args,
        binary_args>;

    ConstValue _value;
    args_t _args;
    ObjectDesc st;
    Unit::name_id refs;
    engine::UnitSchema &u;
};

template <operators::ValueFunc _Funct>
OperationSchema<_Funct>::OperationSchema(engine::UnitSchema &u, engine::ID &&v)
    requires(operators::ValueFuncUnary<_Funct>)
    :
    _args(std::move(v)), _value(), u(u),
    st({
        .classname = std::string("operation ") + std::string(_Funct::op_name),
        .assignable = ObjectDesc::NO,
    }) {
    uanry_args &args = _args;
    check_op_argument(u, args.v);
    if constexpr (_Funct::op_is_logic) {
        st.iterable = false;
        st.length = 1;
        st.low_idx = 0;
        st.high_idx = 0;
    } else {
        const Object &obj = u.get_object(args.v);
        st.iterable = obj.stats().iterable;
        st.length = obj.stats().length;
        st.low_idx = 0;
        st.high_idx = st.length - 1;
        st.classname += std::format(" [{}:{}]", st.high_idx, st.low_idx);
    }
}

template <operators::ValueFunc _Funct>
OperationSchema<_Funct>::OperationSchema(
    engine::UnitSchema &u, engine::ID &&a, engine::ID &&b
)
    requires(operators::ValueFuncBinary<_Funct>)
    :
    _args(std::move(a), std::move(b)), _value(), u(u),
    st({
        .classname = std::string("operation ") + std::string(_Funct::op_name),
        .assignable = ObjectDesc::NO,
    }) {
    binary_args &args = _args;
    check_op_argument(u, args.a);
    check_op_argument(u, args.b);
    const auto &s1 = u.get_object(args.a).stats();
    const auto &s2 = u.get_object(args.b).stats();

    if constexpr (_Funct::op_is_logic) {
        st.iterable = false;
        st.length = 1;
        st.low_idx = 0;
        st.high_idx = 0;
    } else {
        if (s1.iterable != s2.iterable || s1.length != s2.length)
            throw exceptions::InvalidOperationError(st, s1, s2);

        st.iterable = s1.iterable;
        st.length = std::max(s1.length, s2.length);
        st.low_idx = 0;
        st.high_idx = st.length - 1;
        st.classname += std::format(" [{}:{}]", st.high_idx, st.low_idx);
    }
}

template <operators::ValueFunc _Funct>
std::unique_ptr<Object> OperationSchema<_Funct>::copy() const {
    return std::make_unique<OperationSchema<_Funct>>(*this);
}

template <operators::ValueFunc _Funct>
void OperationSchema<_Funct>::set_attr(ObjectDesc::AttributeType, uint8_t) {}

template <operators::ValueFunc _Funct>
void OperationSchema<_Funct>::try_get() const {
    if (st.length != 1) throw exceptions::BadValueConversionError(st);
}

template <operators::ValueFunc _Funct>
const Object &
OperationSchema<_Funct>::operator[](const engine::ID::value_type &id) const {
    if (id.is_attribute())
        throw exceptions::AttributeError(st, id.as_attribute());
    if constexpr (_Funct::op_is_logic) throw exceptions::NotIterableError(st);
    if (!st.iterable) throw exceptions::NotIterableError(st);
    auto idx = id.as_index();
    if (idx < 0 || idx >= st.length) throw exceptions::IndexError(st, idx);
    return _value;
}

template <operators::ValueFunc _Funct>
const ObjectDesc &OperationSchema<_Funct>::stats() const {
    return st;
}

template <operators::ValueFunc _Funct>
Unit::name_id &OperationSchema<_Funct>::make_self(Unit &fr_u) {
    build(fr_u);
    return refs;
}

template <operators::ValueFunc _Funct>
Unit::name_id &OperationSchema<_Funct>::get_refs() {
    if (!refs.valid()) throw std::runtime_error("Object has no reference yet");
    return refs;
}

template <operators::ValueFunc _Funct>
void OperationSchema<_Funct>::build(Unit &fr_u)
    requires(operators::ValueFuncUnary<_Funct> && !_Funct::op_is_logic)
{
    uanry_args &args = _args;
    Unit::name_id &arg_refs = get_refs_by_id(u, args.v);
    if (arg_refs.is_object()) {
        refs = fr_u.make_object<typename _Funct::op_type>(arg_refs.obj());
    } else {
        refs = fr_u.make_array(0);
        for (auto &sub : arg_refs.arr())
            refs.arr().add_ref(
                fr_u.make_object<typename _Funct::op_type>(sub.obj())
            );
    }
}

template <operators::ValueFunc _Funct>
void OperationSchema<_Funct>::build(Unit &fr_u)
    requires(operators::ValueFuncBinary<_Funct> && !_Funct::op_is_logic)
{
    using std::views::zip;
    binary_args &args = _args;
    Unit::name_id &refs1 = get_refs_by_id(u, args.a);
    Unit::name_id &refs2 = get_refs_by_id(u, args.b);
    if (st.length == 1) {
        refs = fr_u.make_object<typename _Funct::op_type>(
            refs1.obj(), refs2.obj()
        );
    } else {
        refs = fr_u.make_array(0);
        for (auto &&[sub1, sub2] : zip(refs1.arr(), refs2.arr()))
            refs.arr().add_ref(fr_u.make_object<typename _Funct::op_type>(
                sub1.obj(), sub2.obj()
            ));
    }
}

template <operators::ValueFunc _Funct>
void OperationSchema<_Funct>::build(Unit &fr_u)
    requires(operators::ValueFuncUnary<_Funct> && _Funct::op_is_logic)
{
    using std::views::drop;
    uanry_args &args = _args;
    Unit::name_id &arg_refs = get_refs_by_id(u, args.v);
    auto create = [&fr_u](const Unit::name_id &arg) -> Unit::name_id {
        return fr_u.make_object<typename _Funct::op_type>(arg.obj());
    };
    if (arg_refs.is_object()) refs = create(arg_refs);
    else
        refs = create(
            util::make_reduce<operators::LogicOr::op_type>(fr_u, arg_refs.arr())
        );
}

template <operators::ValueFunc _Funct>
void OperationSchema<_Funct>::build(Unit &fr_u)
    requires(operators::ValueFuncBinary<_Funct> && _Funct::op_is_logic)
{
    using std::views::drop;
    using std::views::zip;
    binary_args &args = _args;
    Unit::name_id &ref1 = get_refs_by_id(u, args.a);
    Unit::name_id &ref2 = get_refs_by_id(u, args.b);
    Unit::name_id arg1, arg2;
    if (ref1.is_object()) arg1 = ref1.obj();
    else
        arg1 = util::make_reduce<operators::LogicOr::op_type>(fr_u, ref1.arr());
    if (ref2.is_object()) arg2 = ref2.obj();
    else
        arg2 = util::make_reduce<operators::LogicOr::op_type>(fr_u, ref2.arr());
    refs = fr_u.make_object<typename _Funct::op_type>(arg1.obj(), arg2.obj());
}

}; // namespace r04HDL::frontend::ast
