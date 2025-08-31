#pragma once
#include "frontend/engine/units-registry.hpp"
#include "parser/exec/executor.hpp"
#include "parser/exec/waves/waves-view.hpp"

namespace r04HDL::executor {

class Parser {
  public:
    Parser(frontend::engine::UnitsRegistry &reg);
    ~Parser();

    void parse();
    bool quit() const noexcept { return _quit; }
    void quit(bool) noexcept { _quit = true; }

    Executor exec;

  private:
    struct lexer_context;

    bool scan_begin();
    void scan_end();

    lexer_context *_lctx = nullptr;
    bool _quit = false;
};

}; // namespace r04HDL::executor
