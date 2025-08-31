#pragma once
#include "backend/fpga.hpp"

namespace r04HDL::backend::objects {

class Invertor {
  public:
    Invertor(object_id in) noexcept : input_id(in) {}

    Value get(const FPGA &f) const noexcept { return ~f.get_value(input_id); }
    void assign(const FPGA &, object_id) noexcept {}
    void sync(const FPGA &) noexcept {}

    constexpr static SyncronizeOrder sync_type = NonSyncable;

  private:
    unsigned input_id;
};

static_assert(ObjectType<Invertor>);

}; // namespace r04HDL::backend::objects
