#pragma once
#include "backend/fpga.hpp"

namespace r04HDL::backend::objects {

class Wire {
  public:
    Wire() = default;

    Value get(const FPGA &f) const noexcept {
        if (conn_id == -1) return Value::Z;
        return f.get_value(conn_id);
    }
    void assign(const FPGA &, object_id o) noexcept { conn_id = o; }
    void sync(const FPGA &) noexcept {}

    constexpr static SyncronizeOrder sync_type = NonSyncable;

  private:
    unsigned conn_id = -1;
};

static_assert(ObjectType<Wire>);

}; // namespace r04HDL::backend::objects
