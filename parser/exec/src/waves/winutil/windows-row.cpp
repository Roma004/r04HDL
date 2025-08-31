#include "parser/exec/waves/winutil/base-window.hpp"
#include "parser/exec/waves/winutil/window.hpp"
#include <numeric>
#include <ranges>

namespace r04HDL::executor::waves {

void WindowsRow::output_line(std::ostream &out) {
    if (_cols.empty())
        throw std::runtime_error("Attempt to output an empty window");
    _cols[0]->output_line(out);
    for (auto &col : _cols | std::views::drop(1)) {
        out << "|";
        col->output_line(out);
    }
}

const WindowDesc &WindowsRow::info() const noexcept { return _desc; }

void WindowsRow::clear() {
    for (auto &col : _cols) col->clear();
}

void WindowsRow::reset() noexcept {
    for (auto &col : _cols) col->reset();
};

WindowInterface &WindowsRow::get_child(unsigned idx) {
    if (idx >= _cols.size())
        throw std::runtime_error("Invalid window id passed!");
    return *_cols[idx];
}

void WindowsRow::resize(signed w_ext, signed h_ext) {
    _desc.height += h_ext;
    _desc.width += w_ext;
    if (w_ext > 0) {
        _cols.back()->resize(w_ext, 0);
        for (auto &c : _cols) c->resize(0, h_ext);
    } else {
        for (auto &c : _cols | std::views::reverse) {
            unsigned diff = std::min((unsigned)(-w_ext), c->info().width - 1);
            c->resize(-diff, h_ext);
            w_ext += diff;
        }
    }
}

void WindowsRow::resize_child(unsigned child_id, unsigned new_size) {
    if (child_id >= _cols.size())
        throw std::runtime_error("Invalid window id passed!");
    auto &col = *_cols[child_id];
    if (_cols.size() == 1) {
        if (col.info().width == _desc.width) return;
        if (new_size > col.info().width) return;
        const_cast<WindowDesc &>(col.info()).width = new_size;
    }
    auto &swap_col = child_id == _cols.size() - 1 ? *_cols[child_id - 1]
                                                  : *_cols[child_id + 1];
    unsigned full_size = std::accumulate(
        _cols.begin(),
        _cols.end(),
        (unsigned)_cols.size() - 1,
        [](unsigned sum, const auto &r) { return sum + r->info().width; }
    );
    unsigned new_full_size = full_size - col.info().width + new_size;
    if (new_full_size > _desc.width) {
        unsigned diff = new_full_size - _desc.width;
        diff = std::min(diff, swap_col.info().width - 1);
        swap_col.resize(-diff, 0);
        col.resize(diff, 0);
    } else {
        unsigned diff = _desc.width - new_full_size;
        swap_col.resize(diff, 0);
        col.resize(-diff, 0);
    }
}

}; // namespace r04HDL::executor::waves
