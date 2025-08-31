#include "parser/exec/waves/waves-view.hpp"
#include "parser/exec/waves/winutil/window.hpp"
#include <backend/backend.hpp>
#include <iostream>
#include <string_view>
#include <vector>

namespace r04HDL::executor::waves {

WavesView::WavesView() : _w(MainWindow::max_width(), 20) {
    auto &base_w = _w.make_window<WindowsRow>();
    _names_w = &base_w.make_window<Window>(10);
    _waves_w = &base_w.make_window<Window>(WINDOW_MAX_SIZE);
}

void WavesView::set_unit_name(std::string_view name) { _unit_name = name; }

void WavesView::add_watchpoint(
    std::string_view name, const object_id &view_obj
) {
    _watch.emplace_back(WatchPoint(std::string(name), &view_obj, {}));
    if (_watch.size() == 1) return;
    _watch.back().history = std::string(_watch.front().history.size(), '~');
    unsigned max_len = 0;
    redraw();
}

void WavesView::remove_watchpoint(std::string_view name) {
    auto it = std::ranges::find_if(_watch, [&name](const auto &w) {
        return w.name == name;
    });
    if (it == _watch.end()) return;
    _watch.erase(it);
    redraw();
}

void WavesView::hide_watchpoint(std::string_view name) {
    auto it = std::ranges::find_if(_watch, [&name](const auto &w) {
        return w.name == name;
    });
    if (it == _watch.end()) return;
    it->hidden = true;
    redraw();
}

void WavesView::unhide_watchpoint(std::string_view name) {
    auto it = std::ranges::find_if(_watch, [&name](const auto &w) {
        return w.name == name;
    });
    if (it == _watch.end()) return;
    it->hidden = false;
    redraw();
}

void WavesView::step() {
    for (auto &w : _watch) { w.history.push_back((char)w.obj->get_value()); }
    redraw();
}

void WavesView::output_warnings() {
    std::cout << warnings_stream.str() << std::endl;
}

void WavesView::update_names() {
    _names_w->clear();

    unsigned max_len = 6 + _unit_name.size();
    unsigned shown = 0;
    for (auto &w : _watch) {
        if (w.hidden) continue;
        if (w.name.size() > max_len) max_len = w.name.size();
        shown += 1;
    }

    if (max_len + 1 != _names_w->info().width) _w.resize_child(0, max_len + 1);
    if (shown + 3 != _w.info().height)
        _w.resize(0, shown + 3 - _w.info().height);

    _names_w->write("unit ");
    _names_w->write(COLOR_BLUE);
    _names_w->write(_unit_name);
    _names_w->write(NO_COLOR);
    _names_w->write("\n\n");

    for (auto &w : _watch) {
        if (w.hidden) continue;
        _names_w->write(COLOR_GREEN);
        _names_w->write(w.name);
        _names_w->write(NO_COLOR "\n");
    }
}

void WavesView::update_waves() {
    _waves_w->clear();

    _waves_w->write("\n\n");

    auto print_sig = [this](char c) {
        switch (c) {
        case '0': _waves_w->write(COLOR_WHITE "__"); break;
        case '1': _waves_w->write(COLOR_WHITE "**"); break;
        case 'z': _waves_w->write(COLOR_YELLOW "--"); break;
        case 'x': _waves_w->write(COLOR_RED "XX"); break;
        default: _waves_w->write(COLOR_BLUE "~~"); break;
        }
    };

    for (auto &w : _watch) {
        if (w.hidden) continue;
        unsigned width = _waves_w->info().width / 2 - 2;
        unsigned base = width > w.history.size() ? 0 : w.history.size() - width;
        for (char c : std::string_view(w.history).substr(base)) print_sig(c);
        _waves_w->write(NO_COLOR ":");
        print_sig((char)w.obj->get_value());
        _waves_w->write(NO_COLOR "\n");
    }
}

void WavesView::redraw() {
    update_waves();
    update_names();

    _w.redraw(std::cout);
}

}; // namespace r04HDL::executor::waves

