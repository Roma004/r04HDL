#include "parser/exec/waves/winutil/base-window.hpp"
#include "parser/exec/waves/winutil/window.hpp"
#include <asm-generic/ioctls.h>
#include <ranges>
#include <sys/ioctl.h>
#include <unistd.h>

namespace r04HDL::executor::waves {

MainWindow::MainWindow(unsigned width, unsigned height) :
    _desc(width, height) {}

unsigned MainWindow::max_width() noexcept {
    winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    return w.ws_col;
}

unsigned MainWindow::max_height() noexcept {
    winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    return w.ws_row;
}

void MainWindow::output_line(std::ostream &out) { _main->output_line(out); }

const WindowDesc &MainWindow::info() const noexcept { return _desc; }

void MainWindow::clear() {
    _main->clear();
    _main->reset();
}

void MainWindow::reset() noexcept { _main->reset(); }

void MainWindow::redraw(std::ostream &out) {
    reset();
    out << "\ec";
    for (auto i : std::views::iota(0u, _desc.height)) {
        _main->output_line(out);
        out << "\n";
    }
    out.flush();
}

WindowInterface &MainWindow::get_child(unsigned idx) {
    return _main->get_child(idx);
}

void MainWindow::resize_child(unsigned child_id, unsigned new_size) {
    _main->resize_child(child_id, new_size);
}

void MainWindow::resize(signed w_ext, signed h_ext) {
    unsigned max_w = max_width();
    unsigned max_h = max_height();
    if (w_ext < 0 && _desc.width + w_ext <= 0) w_ext = -(_desc.width - 1);
    else if (w_ext > 0 && _desc.width + w_ext >= max_w)
        w_ext = max_w - _desc.width;

    if (h_ext < 0 && _desc.height + h_ext <= 0) h_ext = -(_desc.height - 1);
    else if (h_ext > 0 && _desc.height + h_ext >= max_h)
        h_ext = max_h - _desc.height;

    _desc.height += h_ext;
    _desc.width += w_ext;
    _main->resize(w_ext, h_ext);
}

}; // namespace r04HDL::executor::waves
