#pragma once
#include "backend/engine/value.hpp"
#include "backend/fpga.hpp"

namespace r04HDL::backend::objects {

class Multiplexor {
  public:
    Multiplexor(object_id cond, object_id if_1, object_id if_0) noexcept :
        _condition(cond), _if_0(if_0), _if_1(if_1) {}

    Value get(const FPGA &f) const noexcept {
        Value cond = f.get_value(_condition);
        if (cond == Value::ONE) return f.get_value(_if_1);
        else if (cond == Value::ZERO) return f.get_value(_if_0);
        return Value::X;
    }
    void assign(const FPGA &, object_id) noexcept {}
    void sync(const FPGA &) noexcept {}

    constexpr static SyncronizeOrder sync_type = NonSyncable;

  private:
    object_id _condition;
    object_id _if_0;
    object_id _if_1;
};

static_assert(ObjectType<Multiplexor>);

}; // namespace r04HDL::backend::objects

