#include "frontend/common.hpp"
#include "frontend/ast/object.hpp"
#include "frontend/engine/unit-schema.hpp"

namespace r04HDL::frontend {

const engine::ID &
check_op_argument(const engine::UnitSchema &u, const engine::ID &id) {
    const ast::Object &obj = u.get_object(id);
    auto &st = obj.stats();
    if (st.iterable) {
        obj[st.low_idx].try_get();
        return id;
    }
    obj.try_get();
    return id;
}

Unit::name_id &
get_refs_by_id(const engine::UnitSchema &u, const engine::ID &id) {
    Unit::name_id &base_ref =
        const_cast<ast::Object &>(u.get_object(id.value())).get_refs();
    if (id.size() == 1) return base_ref;
    return base_ref[id.subid()];
}

}; // namespace r04HDL::frontend
