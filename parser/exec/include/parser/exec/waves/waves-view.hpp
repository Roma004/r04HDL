#pragma once
#include "parser/exec/waves/winutil/window.hpp"
#include <frontend/unit.hpp>
#include <sstream>
#include <string_view>
#include <vector>

namespace r04HDL::executor::waves {

class WavesView {
  public:
    using object_id = frontend::Unit::object_id;

    WavesView();
    void set_unit_name(std::string_view);
    void add_watchpoint(std::string_view name, const object_id &view_obj);
    void remove_watchpoint(std::string_view name);
    void hide_watchpoint(std::string_view name);
    void unhide_watchpoint(std::string_view name);
    void step();
    void redraw();
    void output_warnings();

    std::stringstream warnings_stream;
  private:
    void update_names();
    void update_waves();

    struct WatchPoint {
        std::string name;
        const object_id *obj;
        std::string history;
        bool hidden = false;
    };
    MainWindow _w;
    Window *_names_w;
    Window *_waves_w;
    std::vector<WatchPoint> _watch;
    std::string _unit_name;
};

}; // namespace r04HDL::executor::waves
