#include "frontend/ast/slice.hpp"
#include "frontend/ast/object.hpp"
#include "frontend/common.hpp"
#include "frontend/exceptions.hpp"
#include "frontend/unit.hpp"
#include <algorithm>
#include <format>
#include <ranges>
#include <stdexcept>
#include <variant>

namespace r04HDL::frontend::ast {

Slice::Slice(
    engine::UnitSchema &u, engine::ID &&id, signed high_idx, signed low_idx
) :
    st({
        .length = (unsigned)std::abs(high_idx - low_idx) + 1,
        .low_idx = (unsigned)low_idx,
        .high_idx = (unsigned)high_idx,
        .iterable = true,
    }),
    u(u), inner(std::move(id)) {
    const Object &obj = u.get_object(inner);
    st.assignable = obj.stats().assignable;
    st.classname = std::format(
        "slice [{}:{}] of {}", high_idx, low_idx, obj.stats().classname
    );
    // low and high slice idxex must be valid inner object idxes
    obj[low_idx];
    obj[high_idx];
}

std::unique_ptr<Object> Slice::copy() const {
    return std::make_unique<Slice>(*this);
}

const ObjectDesc &Slice::stats() const { return st; }

const Object &Slice::operator[](const engine::ID::value_type &id) const {
    if (id.is_attribute())
        throw exceptions::AttributeError(st, id.as_attribute());
    auto idx = id.as_index();
    signed lsb = std::min(st.low_idx, st.high_idx);
    signed msb = std::max(st.low_idx, st.high_idx);

    if (idx < lsb || idx > msb) throw exceptions::IndexError(st, idx);
    return u.get_object(inner)[id];
}

void Slice::set_attr(ObjectDesc::AttributeType attr, uint8_t val) {
    switch (attr) {
    case ObjectDesc::ASSIGNED:
        st.attributes.assigned = val;
        const_cast<Object &>(u.get_object(inner)).set_attr(attr, val);
        break;
    default:
        // кроме assign для slice нет аттрибутов
        break;
    }
}

void Slice::try_get() const {
    if (st.length == 1) return;
    throw exceptions::BadValueConversionError(st);
}

Unit::name_id &Slice::make_self(Unit &fr_u) {
    using namespace std::ranges;
    auto arr = fr_u.make_array(st.low_idx);
    auto slice_range = [](const ObjectDesc &a, const ObjectDesc &b) {
        int sa = a.low_idx, ea = a.high_idx;
        int sb = b.low_idx, eb = b.high_idx;
        using view_t = iota_view<int, int>;
        using rev_view_t = reverse_view<view_t>;
        using ret_t = std::variant<view_t, rev_view_t>;
        if (sa <= ea) {
            if (sb <= eb) return ret_t(iota_view(sa, ea + 1));
            else return ret_t(iota_view(sa, ea + 1) | views::reverse);
        } else {
            if (sb <= eb) return ret_t(iota_view(ea, sa + 1));
            else return ret_t(iota_view(ea, sa + 1) | views::reverse);
        }
    };

    Unit::name_id obj_refs = get_refs_by_id(u, inner);
    std::visit(
        [this, &arr, &obj_refs](auto &&range) {
            for (int i : range) arr.add_ref(obj_refs.arr()[i]);
        },
        slice_range(st, u.get_object(inner).stats())
    );
    return refs = arr;
}

Unit::name_id &Slice::get_refs() {
    if (!refs.valid())
        throw std::runtime_error("Object has no backend reference yet");
    return refs;
}

}; // namespace r04HDL::frontend::ast
