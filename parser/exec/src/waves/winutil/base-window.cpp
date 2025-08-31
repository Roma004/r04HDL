#include "parser/exec/waves/winutil/base-window.hpp"
#include <stdexcept>
#include <string>
#include <string_view>

namespace r04HDL::executor::waves {

BaseWindow::BaseWindow(unsigned width, unsigned height) :
    _desc({.width = width, .height = height}) {
    _lines.resize(_desc.height);
    clear();
}

const WindowDesc &BaseWindow::info() const noexcept { return _desc; }

void BaseWindow::clear() {
    for (auto &line : _lines) line = std::string(_desc.width, ' ');
    _wrchar_pos = 0;
    _wrline_pos = 0;
    read_reset();
}

void BaseWindow::resize(signed w_ext, signed h_ext) {
    _desc.height += h_ext;
    _desc.width += w_ext;
    _lines.resize(_lines.size() + h_ext);
    for (auto &line : _lines) {
        if (line.empty()) line = std::string(_desc.width, ' ');
        else if (w_ext > 0) line += std::string(w_ext, ' ');
        else line.resize(line.size() + w_ext);
    }
}

void BaseWindow::read_reset() noexcept { _getline_pos = 0; }

void BaseWindow::update_line(std::string_view str) {
    if (_wrline_pos == _desc.height) return;
    auto &line = _lines[_wrline_pos];
    if (_wrchar_pos >= line.size()) return;
    auto to_write = str.substr(0, line.size() - _wrchar_pos);
    std::ranges::copy(
        str.substr(0, line.size() - _wrchar_pos),
        _lines[_wrline_pos].data() + _wrchar_pos
    );
    _wrchar_pos += to_write.size();
}

void BaseWindow::insert_color(std::string_view color) {
    if (_wrline_pos == _desc.height) return;
    auto &line = _lines[_wrline_pos];
    line.insert(_wrchar_pos, color);
    _wrchar_pos += color.size();
}

void BaseWindow::newline() {
    if (_wrline_pos == _desc.height) return;
    _wrchar_pos = 0;
    _wrline_pos += 1;
}

void BaseWindow::write(std::string_view str) {
    if (_wrline_pos == _desc.height) return;
    while (!str.empty()) {
        auto br_pos = str.find('\n');
        std::string_view line = str.substr(0, br_pos);
        auto e_pos = line.find('\033');
        while (e_pos != std::string_view::npos) {
            update_line(line.substr(0, e_pos));
            line = line.substr(e_pos);
            auto m_pos = line.find('m');
            if (m_pos == std::string_view::npos)
                throw std::runtime_error("Invalid color escacpe!");
            insert_color(line.substr(0, m_pos + 1));
            line = line.substr(m_pos + 1);
            e_pos = line.find('\033');
        }
        update_line(line);
        if (br_pos != std::string_view::npos) {
            newline();
            str = str.substr(br_pos + 1);
        } else str = "";
    }
}

std::string_view BaseWindow::getline() noexcept {
    if (_getline_pos == _desc.height) return "";
    return _lines[_getline_pos++];
}

}; // namespace r04HDL::executor::waves
