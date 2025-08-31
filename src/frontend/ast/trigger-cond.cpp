#include "frontend/ast/trigger-cond.hpp"
#include "backend/objects/trigger.hpp"
#include "frontend/ast/object.hpp"
#include "frontend/ast/operations/operator.hpp"
#include "frontend/common.hpp"
#include "frontend/exceptions.hpp"
#include "frontend/unit.hpp"
#include <ranges>
#include <stdexcept>

namespace r04HDL::frontend::ast {

TriggerCond::TriggerCond(engine::UnitSchema &u) :
    st({
        .classname = "trigger condition",
        .assignable = ObjectDesc::NO,
        .iterable = false,
    }),
    u(u) {}

void TriggerCond::add_condition(trigger_cond &&cond) {
    u.get_object(cond.second).try_get();
    conds.push_back(std::move(cond));
}

std::unique_ptr<Object> TriggerCond::copy() const {
    return std::make_unique<TriggerCond>(*this);
}

void TriggerCond::set_attr(ObjectDesc::AttributeType attr, uint8_t val) {}

const ObjectDesc &TriggerCond::stats() const { return st; }

const Object &TriggerCond::operator[](const engine::ID::value_type &id) const {
    if (id.is_index()) throw exceptions::NotIterableError(st);
    else throw exceptions::AttributeError(st, id.as_attribute());
}

void TriggerCond::try_get() const {}

Unit::name_id &TriggerCond::make_self(Unit &fr_u) {
    auto create = [this, &fr_u](trigger_cond &c) {
        auto create_trg =
            [this, &fr_u](engine::ID &obj_id, int pos) -> Unit::name_id {
            auto &ref = get_refs_by_id(u, obj_id).obj();
            return fr_u.make_object<backobj::Trigger>(ref, pos);
        };
        switch (c.first) {
        case POSEDGE: return create_trg(c.second, 1);
        case NEGEDGE: return create_trg(c.second, 0);
        default: throw std::runtime_error("Something went wrong!");
        }
    };
    return refs = util::make_reduce<operators::LogicOr::op_type>(
               fr_u, conds | std::views::transform(create)
           );
}

Unit::name_id &TriggerCond::get_refs() {
    if (!refs.valid())
        throw std::runtime_error("Object has no backend reference yet");
    return refs;
}

}; // namespace r04HDL::frontend::ast

