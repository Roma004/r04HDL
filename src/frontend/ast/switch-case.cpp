#include "frontend/ast/switch-case.hpp"
#include "backend/objects/const-value.hpp"
#include "frontend/ast/const.hpp"
#include "frontend/ast/object.hpp"
#include "frontend/common.hpp"
#include "frontend/engine/id.hpp"
#include "frontend/exceptions.hpp"
#include "frontend/unit.hpp"
#include <cstdint>
#include <format>
#include <initializer_list>
#include <memory>
#include <ranges>
#include <stdexcept>
#include <vector>

namespace r04HDL::frontend::ast {

SwitchCase::SwitchCase(const engine::UnitSchema &u, engine::ID &&cond_id) :
    st({.classname = "switch <unknown length>", .assignable = ObjectDesc::NO}),
    u(u), _target(std::move(cond_id)) {

    check_op_argument(u, _target);
    const auto &s = u.get_object(_target).stats();

    st.length = 0;
    _cases.resize(1 << s.length);
}

void SwitchCase::add_case(
    const Const::Literal &literal, engine::ID &&case_variant
) {
    auto &target_obj = u.get_object(_target);
    if (literal.st.length != target_obj.stats().length)
        throw exceptions::SwitchConditionLengthMismatch(
            target_obj.stats().length, literal.get_literal()
        );
    auto &obj = u.get_object(case_variant);
    if (st.length == 0) {
        st.length = obj.stats().length;
        st.low_idx = 0;
        st.high_idx = st.length - 1;
        st.iterable = obj.stats().iterable;
        st.classname = std::format("switch [{}:{}]", st.high_idx, st.low_idx);
    } else if (obj.stats().length != st.length) {
        throw exceptions::TypeLengthMismatch(st, obj.stats());
    } else if (obj.stats().iterable != st.iterable) {
        throw exceptions::TypeIterableMismatch(st, obj.stats());
    }
    uint64_t idx = (uint8_t)literal;
    if (_cases[idx])
        throw exceptions::SwitchDuplicateCases(std::string(literal.get_literal()));
    _cases[idx] = std::move(case_variant);
}

void SwitchCase::add_default(const engine::ID &case_variant) {
    auto &obj = u.get_object(case_variant);
    if (st.length == 0) {
        throw exceptions::BadExpressionError(
            "Default condition can't be palced in first palce"
        );
    } else if (obj.stats().length != st.length) {
        throw exceptions::TypeLengthMismatch(st, obj.stats());
    } else if (obj.stats().iterable != st.iterable) {
        throw exceptions::TypeIterableMismatch(st, obj.stats());
    }
    bool appllied = false;
    for (auto &cs : _cases)
        if (!cs) {
            cs = case_variant;
            appllied = true;
        }
    if (!appllied)
        throw exceptions::BadExpressionError(
            "useless default expression in fully-defined switch operation"
        );
}

std::unique_ptr<Object> SwitchCase::copy() const {
    throw std::runtime_error("Attempt to copy temporary object");
}

void SwitchCase::set_attr(ObjectDesc::AttributeType, uint8_t) {}

void SwitchCase::try_get() const {
    if (st.length != 1) throw exceptions::BadValueConversionError(st);
}

const Object &SwitchCase::operator[](const engine::ID::value_type &id) const {
    if (id.is_attribute())
        throw exceptions::AttributeError(st, id.as_attribute());
    if (!st.iterable) throw exceptions::NotIterableError(st);
    auto idx = id.as_index();
    if (idx < 0 || idx > st.high_idx) throw exceptions::IndexError(st, idx);
    return out;
}

const ObjectDesc &SwitchCase::stats() const { return st; }

Unit::name_id &SwitchCase::make_self(Unit &fr_u) {
    using std::views::enumerate;
    using std::views::iota;
    using std::views::reverse;
    using std::views::transform;
    using std::views::zip;
    using names_t = std::initializer_list<Unit::name_id>;
    Unit::name_id &cond_refs = get_refs_by_id(u, _target);
    Unit::name_id z = fr_u.make_object<backobj::ConstValue>('z');
    if (st.length == 1) {
        auto create = [this, &fr_u, &z](auto &&cond_rng) -> Unit::name_id {
            auto cases_rng =
                _cases | transform([this, &z](const auto &id) -> Unit::name_id {
                    if (!id) return z;
                    return get_refs_by_id(u, *id);
                });
            return util::make_multiplexor(fr_u, cond_rng, cases_rng);
        };
        if (cond_refs.is_object()) return refs = create(names_t{cond_refs});
        else return refs = create(cond_refs.arr() | reverse);
    }

    auto create = [this, &fr_u, &z](auto &&cond_rng) -> Unit::name_id {
        Unit::array_id root_arr = fr_u.make_array(0);
        // мультиплексоров столько, сколько бит во входном сигнале
        // разрядность мультиплексора такова, какова какова и больше некакова
        auto map =
            iota(0u, st.length) | transform([this, &z](const unsigned idx) {
                return _cases
                     | transform(
                           [this, &z, idx](const auto &cs) -> Unit::name_id & {
                               if (!cs) return z;
                               return *(
                                   get_refs_by_id(u, *cs).arr().begin() + idx
                               );
                           }
                     );
            });
        auto refs_arr =
            map | transform([&root_arr, &cond_rng](const auto &rng) {
                return util::make_multiplexor(root_arr.unit(), cond_rng, rng);
            });
        for (const auto &ref : refs_arr) root_arr.add_ref(ref);
        return root_arr;
    };

    if (cond_refs.is_object()) refs = create(names_t{cond_refs});
    else refs = create(cond_refs.arr() | reverse);
    return refs;
}

Unit::name_id &SwitchCase::get_refs() {
    if (!refs.valid())
        throw std::runtime_error("Object has no backend reference yet");
    return refs;
}
}; // namespace r04HDL::frontend::ast
