#pragma once

#include "backend/engine/value.hpp"
#include <concepts>
#include <istream>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

namespace r04HDL::backend {

using object_id = unsigned;

namespace objects {
using engine::Value;
class Wire;
class Cell;
class Invertor;
class Trigger;
class ConstValue;
class Multiplexor;

using ValueFunc = Value(Value, Value) noexcept;
template <ValueFunc _Fn> class Operation;

inline Value _and(Value a, Value b) noexcept { return a & b; }
inline Value _or(Value a, Value b) noexcept { return a | b; }
inline Value _xor(Value a, Value b) noexcept { return a ^ b; }

enum SyncronizeOrder {
    NonSyncable,
    LevelWire,
    LevelCell,
};

}; // namespace objects

class FPGA;
using FPGA_cell_type = std::variant<
    objects::Wire,
    objects::Cell,
    objects::ConstValue,
    objects::Invertor,
    objects::Trigger,
    objects::Multiplexor,
    objects::Operation<objects::_and>,
    objects::Operation<objects::_or>,
    objects::Operation<objects::_xor>>;

template <typename Variant, typename T, std::size_t I = 0>
constexpr bool is_variant_alternative() {
    if constexpr (I >= std::variant_size_v<Variant>) {
        return false;
    } else {
        return std::is_same<std::variant_alternative_t<I, Variant>, T>::value
            || is_variant_alternative<Variant, T, I + 1>();
    }
}

template <typename _Type>
concept ObjectType = requires(_Type t, const FPGA &f) {
    { const_cast<const _Type &>(t).get(f) } -> std::same_as<engine::Value>;
    { t.assign(f, object_id{}) } -> std::same_as<void>;
    { t.sync(f) } -> std::same_as<void>;
    { _Type::sync_type } -> std::convertible_to<objects::SyncronizeOrder>;
    requires is_variant_alternative<FPGA_cell_type, _Type>();
};

class FPGA {
  public:
    FPGA(std::ostream &);

    engine::Value get_value(object_id) const;
    void assign(object_id, object_id) noexcept;
    void sync() noexcept;

    void init_warning(const std::string &what) const;

    template <ObjectType _Type, typename... Args>
        requires(std::constructible_from<_Type, Args...>)
    object_id make_object(Args &&...args);

    using cell_type = FPGA_cell_type;

  private:
    object_id make_const(engine::Value val);

    std::ostream &_warn_out;
    std::vector<cell_type> _objects;
    std::vector<object_id> _syncable_wire;
    std::vector<object_id> _syncable_cell;
};

template <ObjectType _Type, typename... Args>
    requires(std::constructible_from<_Type, Args...>)
object_id FPGA::make_object(Args &&...args) {
    if constexpr (std::is_same_v<_Type, objects::ConstValue>)
        return make_const(std::forward<Args>(args)...);
    _objects.emplace_back(_Type(std::forward<Args>(args)...));
    object_id res = _objects.size() - 1;
    if constexpr (_Type::sync_type == objects::LevelWire)
        _syncable_wire.push_back(res);
    if constexpr (_Type::sync_type == objects::LevelCell)
        _syncable_cell.push_back(res);
    return res;
}

}; // namespace r04HDL::backend
