#pragma once
#include "backend/fpga.hpp"

namespace r04HDL::backend::objects {

class ConstValue {
  public:
    ConstValue(Value v = Value::ZERO) : val(v) {}

    Value get(const FPGA &) const noexcept { return val; }
    void assign(const FPGA &, object_id) noexcept {}
    void sync(const FPGA &) noexcept {}

    constexpr static SyncronizeOrder sync_type = NonSyncable;

  private:
    Value val = Value::ZERO;
};

static_assert(ObjectType<ConstValue>);

}; // namespace r04HDL::backend::objects
