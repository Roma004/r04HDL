#include "frontend/ast/unit-instance.hpp"
#include "frontend/ast/object.hpp"
#include "frontend/common.hpp"
#include "frontend/engine/unit-schema.hpp"
#include "frontend/exceptions.hpp"
#include <algorithm>
#include <memory>
#include <ranges>
#include <stdexcept>
#include <vector>

namespace r04HDL::frontend::ast {

UnitInstance::UnitInstance(const engine::UnitSchema &u) :
    st({
        .classname = std::string(u.get_unit_name()),
        .assignable = ObjectDesc::NO,
        .iterable = false,
    }),
    schema(u) {
    using std::ranges::contains;
    for (auto &&[name, id] : schema.names()) {
        if (!contains(schema.inputs(), id) && !contains(schema.outputs(), id))
            continue;
        const Object *obj = schema.objects()[id].get();
        const auto &os = obj->stats();
        inouts.emplace(name, std::move(obj->copy()));
        // сигналы, являющиеся ыходными для модуля, для текущего контекста
        // являются входными и наоборот
        if (contains(schema.outputs(), id)) {
            inouts[name]->set_attr(ObjectDesc::OUTPUT_OBJECT, 1);
            inouts[name]->set_attr(ObjectDesc::INCOMING_OBJECT, 1);
        } else {
            inouts[name]->set_attr(ObjectDesc::INPUT_OBJECT, 1);
            inouts[name]->set_attr(ObjectDesc::OUTCOMING_OBJECT, 1);
        }
    }
}

std::unique_ptr<Object> UnitInstance::copy() const {
    return std::make_unique<UnitInstance>(schema);
}

void UnitInstance::set_attr(ObjectDesc::AttributeType attr, uint8_t val) {}

const ObjectDesc &UnitInstance::stats() const { return st; }

const Object &UnitInstance::operator[](const engine::ID::value_type &id) const {
    if (id.is_index()) throw exceptions::NotIterableError(st);
    const std::string &name = id.as_attribute();
    auto it = inouts.find(name);
    if (it != inouts.end()) return *it->second;
    if (!schema.names().contains(name))
        throw exceptions::AttributeError(st, name);
    else throw exceptions::PrivateAttributeError(st, name);
}

void UnitInstance::try_get() const {
    throw exceptions::BadValueConversionError(st);
}

Unit::name_id &UnitInstance::make_self(Unit &fr_u) {
    refs = fr_u.make_dict();
    std::vector<Unit::stmt_id> subblks;
    for (auto &obj : schema.objects()) {
        obj->make_self(fr_u);
        if (dynamic_cast<UnitInstance *>(obj.get()))
            subblks.push_back(obj->get_refs().dict().top_blk());
    }
    for (auto &&[name, obj_id] : schema.names())
        refs.dict().add_ref(name, schema.objects()[obj_id]->get_refs());
    for (auto &&[left_id, right_id] : schema.assignments()) {
        auto l = get_refs_by_id(schema, left_id);
        auto r = get_refs_by_id(schema, right_id);
        if (l.is_object()) l.obj().assign(r.obj());
        else {
            for (auto &&[l_sub, r_sub] : std::views::zip(l.arr(), r.arr()))
                l_sub.obj().assign(r_sub.obj());
        }
    }
    const_cast<engine::UnitSchema &>(schema).top_blk().make_self(
        refs.dict().top_blk()
    );
    for (auto &blk_id : subblks) refs.dict().top_blk().add_ref(blk_id);
    return refs;
}

Unit::name_id &UnitInstance::get_refs() {
    if (!refs.valid())
        throw std::runtime_error("Object has no backend reference yet");
    return refs;
}

}; // namespace r04HDL::frontend::ast

