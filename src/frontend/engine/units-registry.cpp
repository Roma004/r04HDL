#include "frontend/engine/units-registry.hpp"
#include "frontend/ast/array.hpp"
#include "frontend/ast/bus.hpp"
#include "frontend/ast/const.hpp"
#include "frontend/ast/if-case.hpp"
#include "frontend/ast/if-cond.hpp"
#include "frontend/ast/object.hpp"
#include "frontend/ast/register.hpp"
#include "frontend/ast/slice.hpp"
#include "frontend/ast/switch-case.hpp"
#include "frontend/ast/trigger-cond.hpp"
#include "frontend/ast/unit-instance.hpp"
#include "frontend/ast/wire.hpp"
#include "frontend/engine/unit-schema.hpp"
#include "frontend/exceptions.hpp"
#include "frontend/expressions/block.hpp"
#include "frontend/expressions/conditional-sentence.hpp"
#include "frontend/expressions/expression.hpp"
#include "frontend/expressions/sentence.hpp"
#include "frontend/expressions/trigger.hpp"
#include <iostream>
#include <memory>
#include <utility>

std::ostream &
operator<<(std::ostream &out, const r04HDL::frontend::engine::ID &);

struct endl_type {};

class DebugOut {
  public:
    DebugOut() = default;
    DebugOut &operator<<(const auto &msg) {
#ifdef R04_DEBUG
        std::cout << msg;
#endif
        return *this;
    }
    DebugOut &operator<<(endl_type) {
#ifdef R04_DEBUG
        std::cout << std::endl;
#endif
        return *this;
    }
};

DebugOut dout;
endl_type endl;

namespace r04HDL::frontend::engine {

void UnitsRegistry::add_unit(std::string_view name) {
    curr_unit = units.emplace(name, std::make_unique<UnitSchema>(name))
                    .first->second.get();
    blkid.push(curr_unit->top_blk());
    dout << "Add Unit: " << name << ", top block: " << blkid.top_blk() << endl;
}

void UnitsRegistry::make_conditional_stmt(ID &&cond) {
    expr::Expression &top = blkid.top_blk();
    ID cond_copy(cond);
    object_id cond_id =
        curr_unit->make_object<ast::IfCond>(*curr_unit, std::move(cond));
    auto res = std::make_unique<expr::ConditionalSentence>(
        *curr_unit, make_id(cond_id)
    );
    blkid.push(res.get());
    top.add_expr(std::move(res));
    dout << "Conditional stmt (" << blkid.top_blk() << "), cond: " << cond_copy
         << ", inside: " << &top << endl;
}

void UnitsRegistry::make_block() {
    expr::Expression &top = blkid.top_blk();
    auto res = std::make_unique<expr::Block>();
    blkid.push(res.get());
    top.add_expr(std::move(res));
    dout << "Block (" << blkid.top_blk() << "), inside: " << &top << endl;
}

void UnitsRegistry::make_sentence(ID &&a, ID &&b) {
    expr::Expression &top = blkid.top_blk();
    ID a_copy(a), b_copy(b);
    top.add_expr(
        std::make_unique<expr::Sentence>(*curr_unit, std::move(a), std::move(b))
    );
    dout << "Sentence (" << a_copy << " = " << b_copy << "), inside: " << &top
         << endl;
}

void UnitsRegistry::make_trigger(object_id cond_id) {
    expr::Expression &top = blkid.top_blk();
    auto res = std::make_unique<expr::Trigger>(*curr_unit, make_id(cond_id));
    blkid.push(res.get());
    top.add_expr(std::move(res));
    dout << "Trigger (" << blkid.top_blk() << "), cond: " << cond_id
         << ", inside: " << &top << endl;
}

void UnitsRegistry::pop_blk() {
    dout << "Pop block " << blkid.top_blk() << endl;
    blkid.pop();
}

void UnitsRegistry::set_input(object_id obj) { curr_unit->set_input(obj); }
void UnitsRegistry::set_output(object_id obj) { curr_unit->set_output(obj); }

object_id UnitsRegistry::make_array(object_id id, unsigned size) {
    std::unique_ptr<ast::Object> of_type = std::move(curr_unit->objects()[id]);
    auto res = std::make_unique<ast::Array>(size, std::move(of_type));
    curr_unit->objects()[id] = std::move(res);
    return id;
}

object_id UnitsRegistry::make_register(
    std::string_view name, int high_idx, int low_idx, int line_no
) {
    auto res =
        curr_unit->make_object<ast::Register>(high_idx, low_idx, line_no);
    curr_unit->set_name(res, name);
    return res;
}

switch_t UnitsRegistry::make_switch(ID &&target) {
    auto res = std::make_unique<ast::SwitchCase>(*curr_unit, std::move(target));
    blkid.push(*res);
    return res;
}

object_id UnitsRegistry::make_switch(switch_t &&swc) {
    blkid.pop();
    return curr_unit->add_object(std::move(swc));
}

void UnitsRegistry::add_switch_case(std::string_view literal, ID &&variant) {
    auto &swc = blkid.top_switch();
    swc.add_case(literal, std::move(variant));
}

void UnitsRegistry::add_switch_case(ID &&const_id, ID &&variant) {
    auto &swc = blkid.top_switch();
    const ast::Object &const_obj = curr_unit->get_object(const_id);
    if (!dynamic_cast<const ast::Const *>(&const_obj))
        throw exceptions::SwitchCaseConditionInvalid();

    swc.add_case(
        dynamic_cast<const ast::Const &>(const_obj).get_literal(),
        std::move(variant)
    );
}

void UnitsRegistry::add_switch_default(ID &&variant) {
    auto &swc = blkid.top_switch();
    swc.add_default(std::move(variant));
}

ID UnitsRegistry::make_id(object_id id) { return ID(id); }

ID UnitsRegistry::make_id(std::string_view name) {
    if (curr_unit->names().contains(name)) return ID(name);
    throw exceptions::UnknownName(name);
}

ID &&UnitsRegistry::update_id(ID &&id, unsigned idx) {
    id.push(idx);
    curr_unit->get_object(id);
    return id;
}

ID &&UnitsRegistry::update_id(ID &&id, std::string_view name) {
    id.push(name);
    curr_unit->get_object(id);
    return id;
}

object_id
UnitsRegistry::make_bus(std::string_view name, int high_idx, int low_idx) {
    auto res = curr_unit->make_object<ast::Bus>(high_idx, low_idx);
    curr_unit->set_name(res, name);
    return res;
}

object_id
UnitsRegistry::make_const(std::string_view name, std::string_view literal) {
    auto res = curr_unit->make_object<ast::Const>(literal);
    curr_unit->set_name(res, name);
    return res;
}

object_id UnitsRegistry::make_tmp_const(std::string_view literal) {
    auto res = curr_unit->make_object<ast::Const>(literal);
    return res;
}

object_id UnitsRegistry::make_wire(std::string_view name) {
    auto res = curr_unit->make_object<ast::Wire>();
    curr_unit->set_name(res, name);
    return res;
}

object_id
UnitsRegistry::make_subunit(std::string_view name, std::string_view unit_name) {
    auto it = units.find(unit_name);
    if (it == units.end()) throw exceptions::UndeclaredUnitError(unit_name);
    auto res = curr_unit->make_object<ast::UnitInstance>(*it->second);
    curr_unit->set_name(res, name);
    // curr_unit->top_blk().add_expr(it->second->top_blk().copy(*curr_unit,
    // name));
    subunit_name = name;
    return res;
}

object_id UnitsRegistry::make_slice(ID &&obj_id, int high_idx, int low_idx) {
    auto res = curr_unit->make_object<ast::Slice>(
        *curr_unit, std::move(obj_id), high_idx, low_idx
    );
    return res;
}

object_id UnitsRegistry::make_ternary(ID &&cond, ID &&if_true, ID &&if_false) {
    auto res = curr_unit->make_object<ast::IfCase>(
        *curr_unit, std::move(cond), std::move(if_true), std::move(if_false)
    );
    return res;
}

object_id UnitsRegistry::make_trigger_condition(trigger_cond &&cond) {
    auto res = curr_unit->make_object<ast::TriggerCond>(*curr_unit);
    return add_trigger_condition(res, std::move(cond));
}

object_id
UnitsRegistry::add_trigger_condition(object_id id, trigger_cond &&cond) {
    dynamic_cast<ast::TriggerCond &>(curr_unit->get_object(id))
        .add_condition(std::move(cond));
    return id;
}

void UnitsRegistry::make_assign(ID &&a, ID &&b) {
    curr_unit->check_assignable(a, b, ast::ObjectDesc::CONNECT);
    curr_unit->make_assign(std::move(a), std::move(b));
}

ID UnitsRegistry::subunit_id(std::string_view member_name) {
    ID res(subunit_name);
    res.push(member_name);
    return res;
}

}; // namespace r04HDL::frontend::engine
