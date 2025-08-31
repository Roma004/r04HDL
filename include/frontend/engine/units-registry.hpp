#pragma once
#include "common/unordered-map.hpp"
#include "frontend/ast/object.hpp"
#include "frontend/ast/operation.hpp"
#include "frontend/ast/switch-case.hpp"
#include "frontend/ast/trigger-cond.hpp"
#include "frontend/engine/unit-schema.hpp"
#include "frontend/expressions/expression.hpp"
#include <memory>
#include <stack>
#include <string_view>
#include <unordered_map>

namespace r04HDL::frontend::engine {

using object_id = UnitSchema::object_id;
using trigger_cond = ast::TriggerCond::trigger_cond;
using switch_t = std::unique_ptr<ast::SwitchCase>;
using TriggerAt = ast::TriggerCond::TriggerAt;

std::ostream &operator<<(std::ostream &out, const trigger_cond &tp);

class UnitsRegistry {
    using units_registry = StringUMap<std::unique_ptr<UnitSchema>>;

  public:
    using const_iterator = units_registry::const_iterator;

    void add_unit(std::string_view name);

    // функции создания блоков и предложений
    void make_conditional_stmt(ID &&cond);
    void make_block();
    void make_sentence(ID &&a, ID &&b);
    void make_trigger(object_id);
    void pop_blk();

    // функции создания объектов
    object_id make_register(
        std::string_view name, int high_idx, int low_idx, int line_no
    );
    object_id make_array(object_id, unsigned size);
    object_id make_bus(std::string_view name, int high_idx, int low_idx);
    object_id make_const(std::string_view name, std::string_view literal);
    object_id make_tmp_const(std::string_view literal);
    object_id make_wire(std::string_view name);
    object_id make_subunit(std::string_view name, std::string_view unit_name);
    object_id make_slice(ID &&name, int high_idx, int low_idx);
    object_id make_switch(switch_t &&swc);
    object_id make_trigger_condition(trigger_cond &&cond);
    object_id add_trigger_condition(object_id, trigger_cond &&cond);
    object_id make_ternary(ID &&cond_id, ID &&if_true, ID &&if_false);
    template <typename T> object_id make_binary(ID &&a, ID &&b);
    template <typename T> object_id make_unary(ID &&a);

    switch_t make_switch(ID &&target);
    void add_switch_case(std::string_view literal, ID &&variant);
    void add_switch_case(ID &&const_id, ID &&variant);
    void add_switch_default(ID &&variant);

    ID make_id(std::string_view);
    ID make_id(object_id);
    ID &&update_id(ID &&id, unsigned);
    ID &&update_id(ID &&id, std::string_view);

    // функции управления аттрибутами объектов
    void set_input(object_id);
    void set_output(object_id);

    // коммутация
    void make_assign(ID &&a, ID &&b);

    ID subunit_id(std::string_view member_name);

    const units_registry &schemas() const noexcept { return units; }
    const UnitSchema &get_schema(std::string_view name) const noexcept {
        return *units.find(name)->second;
    }

  private:
    class StmtStack {
      public:
        void push(expr::Expression &e) { blkid.push(&e); }
        void push(ast::Object &o) { blkid.push(&o); }
        void push(expr::Expression *e) { blkid.push(e); }
        void push(ast::Object *o) { blkid.push(o); }
        void pop() { blkid.pop(); }

        expr::Expression &top_blk() { return *blkid.top().blk; }
        ast::SwitchCase &top_switch() {
            return dynamic_cast<ast::SwitchCase &>(*blkid.top().obj);
        }

      private:
        struct blk_t {
            blk_t(expr::Expression *e) : blk(e) {}
            blk_t(ast::Object *o) : obj(o) {}
            union {
                expr::Expression *blk;
                ast::Object *obj;
            };
        };
        std::stack<blk_t> blkid;
    };
    units_registry units;
    UnitSchema *curr_unit;
    StmtStack blkid;
    std::string_view subunit_name;
};

template <typename T> object_id UnitsRegistry::make_binary(ID &&a, ID &&b) {
    return curr_unit->make_object<ast::Operation<T>>(
        *curr_unit, std::move(a), std::move(b)
    );
}

template <typename T> object_id UnitsRegistry::make_unary(ID &&arg) {
    return curr_unit->make_object<ast::Operation<T>>(
        *curr_unit, std::move(arg)
    );
}

}; // namespace r04HDL::frontend::engine
