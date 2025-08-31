#pragma once

#include "frontend/engine/units-registry.hpp"
#include "parser/r04hdl/yy-defs.hpp"

namespace r04HDL::parser {

class Parser {
  public:
    Parser();

    bool parse(const std::string &filename);
    int get_line_no() const noexcept { return location.begin.line; }

    engine::UnitsRegistry reg;
    yy_hdl::location location;

  private:
    std::string filename;

    void scan_begin();
    void scan_end();
};

}; // namespace r04HDL::parser
