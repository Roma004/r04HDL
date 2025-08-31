#include "frontend/engine/unit-schema.hpp"
#include "frontend/ast/object.hpp"
#include "frontend/exceptions.hpp"

namespace r04HDL::frontend::engine {

UnitSchema::object_id
UnitSchema::add_object(std::unique_ptr<ast::Object> &&obj_ptr) {
    _objects.emplace_back(std::move(obj_ptr));
    return _objects.size() - 1;
}

const ast::Object &UnitSchema::get_object(const ID &id) const {
    const ast::Object *obj = &get_object(id.value());
    for (int i = 1; i < id.size(); ++i) { obj = &(*obj)[id[i]]; }
    return *obj;
}

// get top-level object
ast::Object &UnitSchema::get_object(unsigned idx) { return *_objects[idx]; }

ast::Object &UnitSchema::get_object(const std::string &name) {
    auto it = _names.find(name);
    if (it == _names.end()) throw exceptions::AttributeError(unit_name, name);
    return get_object(it->second);
}

ast::Object &UnitSchema::get_object(const ID::value_type &id) {
    if (id.is_attribute()) return get_object(id.as_attribute());
    return get_object(id.as_index());
}

const ast::Object &UnitSchema::get_object(unsigned idx) const {
    return *_objects[idx];
}

const ast::Object &UnitSchema::get_object(const std::string &name) const {
    auto it = _names.find(name);
    if (it == _names.end()) throw exceptions::AttributeError(unit_name, name);
    return get_object(it->second);
}

const ast::Object &UnitSchema::get_object(const ID::value_type &id) const {
    if (id.is_attribute()) return get_object(id.as_attribute());
    return get_object(id.as_index());
}

void UnitSchema::set_name(object_id obj_id, std::string_view name) {
    if (_names.contains(name))
        throw exceptions::AttributeDuplicateError(unit_name, name);
    _names.emplace(name, obj_id);
}

void UnitSchema::set_input(object_id obj_id) {
    _objects[obj_id]->set_attr(ast::ObjectDesc::INPUT_OBJECT, 1);
    _inputs.push_back(obj_id);
}

void UnitSchema::set_output(object_id obj_id) {
    _objects[obj_id]->set_attr(ast::ObjectDesc::OUTPUT_OBJECT, 1);
    _outputs.push_back(obj_id);
}

bool UnitSchema::is_input(std::string_view name) const noexcept {
    object_id id = _names.find(name)->second;
    if (std::ranges::find(_inputs, id) == _inputs.end()) return false;
    return true;
}

void UnitSchema::check_assignable(
    const ID &lid, const ID &rid, ast::ObjectDesc::AssignType type
) const {
    const ast::Object &left = get_object(lid);
    const ast::Object &right = get_object(rid);
    auto s1 = left.stats(), s2 = right.stats();
    if (s1.assignable == ast::ObjectDesc::NO)
        throw exceptions::NotAssignableError(s1);
    if (s1.assignable != type || !s1.attributes.in_scope)
        throw exceptions::AssignScopeInvalid(s1);
    if (s1.length != s2.length)
        throw exceptions::AssignLengthMismatchError(s1, s2);
    if (!s1.iterable) {
        left.try_get();
        right.try_get();
        if (left.stats().attributes.assigned)
            throw exceptions::AlreadyAssigned(s1.classname);
    } else {
        // NOTE: вероятно тут надо цикл по всем индексам запустить, но пока
        // нет позвожности присвоения композитных типов это не нужно.
        left[s1.low_idx].try_get();
        right[s2.low_idx].try_get();
        if (left[s1.low_idx].stats().attributes.assigned)
            throw exceptions::AlreadyAssigned(s1.classname);
    }
}

void UnitSchema::make_assign(ID &&a, ID &&b) {
    const_cast<ast::Object &>(get_object(a))
        .set_attr(ast::ObjectDesc::ASSIGNED, 1);
    _assignments.emplace_back(std::make_pair(std::move(a), std::move(b)));
}

}; // namespace r04HDL::frontend::engine
