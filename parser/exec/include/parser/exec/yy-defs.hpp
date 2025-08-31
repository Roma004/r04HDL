#pragma once
#include "parser/exec/exec_parser.hpp"

#define YY_DECL symbol_t yylex(r04HDL::executor::Parser &p)

namespace r04HDL::executor {
class Parser;
};

using rtype = yy_exec::parser::token_kind_type;
using value_t = yy_exec::parser::value_type;
using symbol_t = yy_exec::parser::symbol_type;

YY_DECL;

