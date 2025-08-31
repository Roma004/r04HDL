#pragma once
#include "backend/fpga.hpp"

namespace r04HDL::backend::objects {

using ValueFunc = Value(Value, Value) noexcept;

template <ValueFunc _Fn> class Operation {
  public:
    Operation(unsigned a, unsigned b) noexcept;

    Value get(const FPGA &) const noexcept;
    void assign(const FPGA &, object_id) noexcept;
    void sync(const FPGA &) noexcept;

    constexpr static SyncronizeOrder sync_type = NonSyncable;

  private:
    unsigned a_id;
    unsigned b_id;
};

template <ValueFunc _Fn>
Operation<_Fn>::Operation(unsigned a, unsigned b) noexcept : a_id(a), b_id(b) {}

template <ValueFunc _Fn>
Value Operation<_Fn>::get(const FPGA &f) const noexcept {
    return _Fn(f.get_value(a_id), f.get_value(b_id));
}

template <ValueFunc _Fn>
void Operation<_Fn>::assign(const FPGA &, object_id) noexcept {}

template <ValueFunc _Fn> void Operation<_Fn>::sync(const FPGA &) noexcept {}

static_assert(ObjectType<Operation<_and>>);
static_assert(ObjectType<Operation<_or>>);
static_assert(ObjectType<Operation<_xor>>);

}; // namespace r04HDL::backend::objects
