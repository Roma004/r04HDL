#include "parser/exec/waves/winutil/base-window.hpp"
#include "parser/exec/waves/winutil/window.hpp"
#include <algorithm>
#include <numeric>
#include <ostream>
#include <stdexcept>
#include <ranges>

namespace r04HDL::executor::waves {

void WindowsColumn::output_line(std::ostream &out) {
    if (_rows.empty())
        throw std::runtime_error("Attempt to output an empty window");
    unsigned base = 0;
    for (auto &row : _rows) {
        auto &row_info = row->info();
        if (base <= _out_lineno && _out_lineno < base + row_info.height) {
            row->output_line(out);
            _out_lineno += 1;
            break;
        } else if (_out_lineno == base + row_info.height) {
            out << std::string(_desc.width, '-');
            _out_lineno += 1;
            break;
        }
        base += row_info.height + 1;
    }
}

const WindowDesc &WindowsColumn::info() const noexcept { return _desc; }

void WindowsColumn::clear() {
    for (auto &row : _rows) row->clear();
    _out_lineno = 0;
}

void WindowsColumn::reset() noexcept {
    for (auto &row : _rows) row->reset();
    _out_lineno = 0;
};

WindowInterface &WindowsColumn::get_child(unsigned idx) {
    if (idx >= _rows.size())
        throw std::runtime_error("Invalid window id passed!");
    return *_rows[idx];
}

void WindowsColumn::resize(signed w_ext, signed h_ext) {
    _desc.height += h_ext;
    _desc.width += w_ext;
    if (h_ext > 0) {
        _rows.back()->resize(0, h_ext);
        for (auto &r : _rows) r->resize(w_ext, 0);
    } else {
        for (auto &r : _rows | std::views::reverse) {
            unsigned diff = std::min((unsigned)(-h_ext), r->info().height - 1);
            r->resize(w_ext, -diff);
            h_ext += diff;
        }
    }
}

void WindowsColumn::resize_child(unsigned child_id, unsigned new_size) {
    if (child_id >= _rows.size())
        throw std::runtime_error("Invalid window id passed!");
    auto &row = *_rows[child_id];
    if (_rows.size() == 1) {
        if (row.info().height == _desc.height) return;
        if (new_size > row.info().height) return;
        const_cast<WindowDesc &>(row.info()).height = new_size;
    }
    auto &swap_row = child_id == _rows.size() - 1 ? *_rows[child_id - 1]
                                                  : *_rows[child_id + 1];
    unsigned full_size = std::accumulate(
        _rows.begin(),
        _rows.end(),
        (unsigned)_rows.size() - 1,
        [](unsigned sum, const auto &r) { return sum + r->info().height; }
    );
    unsigned new_full_size = full_size - row.info().height + new_size;
    if (new_full_size > _desc.height) {
        unsigned diff = new_full_size - _desc.height;
        diff = std::min(diff, swap_row.info().height - 1);
        swap_row.resize(0, -diff);
        row.resize(0, diff);
    } else {
        unsigned diff = _desc.height - new_full_size;
        swap_row.resize(0, diff);
        row.resize(0, -diff);
    }
}

}; // namespace r04HDL::executor::waves
