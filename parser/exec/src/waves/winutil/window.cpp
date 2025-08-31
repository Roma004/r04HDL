#include "parser/exec/waves/winutil/window.hpp"
#include <ostream>
#include <stdexcept>
#include <string_view>

namespace r04HDL::executor::waves {

void Window::output_line(std::ostream &out) { out << _win.getline(); }

const WindowDesc &Window::info() const noexcept { return _win.info(); }

void Window::clear() { _win.clear(); }

void Window::reset() noexcept { _win.read_reset(); };

void Window::write(std::string_view str) { _win.write(str); }

WindowInterface &Window::get_child(unsigned) {
    throw std::runtime_error("Can't get child of basic window");
}

void Window::resize_child(unsigned child_id, unsigned new_size) {
    throw std::runtime_error("Can't get child of basic window");
}

void Window::resize(signed w_ext, signed h_ext) {
    _win.resize(w_ext, h_ext);
}

}; // namespace r04HDL::executor::waves
