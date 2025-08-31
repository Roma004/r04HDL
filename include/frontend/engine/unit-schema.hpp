#pragma once

#include "common/unordered-map.hpp"
#include "frontend/ast/object.hpp"
#include "frontend/engine/id.hpp"
#include "frontend/expressions/block.hpp"
#include "frontend/expressions/expression.hpp"
#include <concepts>
#include <memory>
#include <utility>
#include <vector>

namespace r04HDL::frontend::engine {

class UnitSchema {
  public:
    using objects_t = std::vector<std::unique_ptr<ast::Object>>;
    using object_id = unsigned;
    using expr_id = unsigned;
    using assign_t = std::vector<std::pair<ID, ID>>;
    using name_entry_t = std::pair<std::string, object_id>;
    using names_t = StringUMap<object_id>;
    using object_list_t = std::vector<object_id>;

    UnitSchema(std::string_view name) : unit_name(name) {}

    template <ast::ObjectType T, typename... Args>
        requires(std::constructible_from<T, Args...>)
    object_id make_object(Args &&...obj);

    object_id add_object(std::unique_ptr<ast::Object> &&obj_ptr);

    // get object by full id
    const ast::Object &get_object(const ID &) const;

    // get top-level object
    ast::Object &get_object(unsigned);
    ast::Object &get_object(const std::string &);
    ast::Object &get_object(const ID::value_type &);
    const ast::Object &get_object(unsigned) const;
    const ast::Object &get_object(const std::string &) const;
    const ast::Object &get_object(const ID::value_type &) const;
    expr::Expression &get_expr(unsigned);

    void set_name(object_id obj_id, std::string_view name);
    void set_input(object_id obj_id);
    void set_output(object_id obj_id);

    bool is_input(std::string_view name) const noexcept;
    bool is_output(std::string_view name) const noexcept;

    template <typename VarType, typename... Args>
    expr_id make_expr(expr_id base_expr_id, Args &&...args);

    void make_assign(ID &&a, ID &&b);

    // все объекты модуля по object_id
    objects_t &objects() noexcept { return _objects; }
    const objects_t &objects() const noexcept { return _objects; }

    // все правила комутации модуля (пары ID, ID)
    const assign_t &assignments() const noexcept { return _assignments; }

    // все имена (словарь string: object_id)
    const names_t &names() const noexcept { return _names; }

    // входные провода (object_id[])
    const object_list_t &inputs() const noexcept { return _inputs; }

    // выходные провода (object_id[])
    const object_list_t &outputs() const noexcept { return _outputs; }

    expr::Block &top_blk() noexcept { return _blk; }

    std::string_view get_unit_name() const noexcept { return unit_name; }

    void check_assignable(
        const ID &left, const ID &right, ast::ObjectDesc::AssignType type
    ) const;

  private:
    objects_t _objects;
    assign_t _assignments;
    names_t _names;
    object_list_t _inputs;
    object_list_t _outputs;
    expr::Block _blk;
    std::string unit_name;
};

template <ast::ObjectType T, typename... Args>
    requires(std::constructible_from<T, Args...>)
UnitSchema::object_id UnitSchema::make_object(Args &&...args) {
    return add_object(std::make_unique<T>(std::forward<Args>(args)...));
}

}; // namespace r04HDL::frontend::engine
