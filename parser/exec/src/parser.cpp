#include "parser/exec/parser.hpp"
#include "frontend/engine/units-registry.hpp"
#include "parser/exec/exec_lexer.hpp"
#include "parser/exec/executor.hpp"
#include "parser/exec/yy-defs.hpp"
#include <iostream>

#include "readline/history.h"
#include "readline/readline.h"

void yy_exec::parser::error(const std::string &msg) {
    std::cerr << msg << std::endl;
}

namespace r04HDL::executor {

struct Parser::lexer_context {
    lexer_context(char *inp) : input(inp) {
        if (!input) {
            eof = true;
            return;
        }
        if (!*input) {
            auto list = history_list();
            if (list && *list) {
                input = list[history_length - 1]->line;
                to_free = false;
            }
        } else add_history(input);
        buf = yy_exec_scan_string(input);
    }
    ~lexer_context() {
        yy_exec_delete_buffer(buf);
        if (to_free) free(input);
    }

    char *input;
    YY_BUFFER_STATE buf;
    bool eof = false;
    bool to_free = true;
};

Parser::Parser(engine::UnitsRegistry &reg) : exec(reg) {}

Parser::~Parser() {
    if (_lctx) delete _lctx;
}

void Parser::parse() {
    if (scan_begin()) yy_exec::parser (*this)();
    else _quit = true;
    scan_end();
}

bool Parser::scan_begin() {
    exec_ctx_on;
    yy_execset_debug(false);
    _lctx = new lexer_context(readline(">>> "));
    if (_lctx->eof) {
        clear_history();
        return false;
    }
    return true;
}

void Parser::scan_end() {
    delete _lctx;
    _lctx = nullptr;
}

}; // namespace r04HDL::executor
