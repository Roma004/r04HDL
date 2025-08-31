#pragma once
#include "backend/fpga.hpp"

namespace r04HDL::backend::objects {

class Trigger {
  public:
    Trigger(object_id watch, Value change_to) noexcept :
        change_to(change_to), prev(!change_to), watch_id(watch) {}

    Value get(const FPGA &f) const noexcept {
        return Value::from_bool(
            (prev == !change_to) && (f.get_value(watch_id) == change_to)
        );
    }
    void assign(const FPGA &, object_id) noexcept {}
    void sync(const FPGA &f) noexcept { prev = f.get_value(watch_id); }

    constexpr static SyncronizeOrder sync_type = LevelWire;

  private:
    Value change_to;
    Value prev = Value::X;
    unsigned watch_id;
};

static_assert(ObjectType<Trigger>);

}; // namespace r04HDL::backend::objects

