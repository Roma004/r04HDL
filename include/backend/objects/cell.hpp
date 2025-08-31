#pragma once
#include "backend/engine/value.hpp"
#include "backend/fpga.hpp"
#include <format>

namespace r04HDL::backend::objects {

class Cell {
  public:
    Cell(unsigned line_no, unsigned index) : line_no(line_no), index(index) {}

    Value get(const FPGA &) const noexcept { return current; }
    void assign(const FPGA &f, object_id o) noexcept {
        Value new_next = f.get_value(o);
        if (assigned)
            f.init_warning(std::format(
                "Cell declared at line {} with index {} is reassigned. "
                "overriding {} with {}.",
                line_no,
                index,
                (char)next,
                (char)new_next
            ));
        next = new_next;
        assigned = true;
    }
    void sync(const FPGA &) noexcept {
        current = next;
        assigned = false;
    }

    constexpr static SyncronizeOrder sync_type = LevelCell;

  private:
    unsigned line_no;
    unsigned index;
    Value current = Value::X;
    Value next = Value::X;
    bool assigned = false;
};

static_assert(ObjectType<Cell>);

}; // namespace r04HDL::backend::objects
