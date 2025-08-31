#pragma oce
#include "parser/r04hdl/r04hdl_parser.hpp"

#define YY_DECL symbol_t yylex(r04HDL::parser::Parser &p)

namespace r04HDL::parser {
class Parser;
};

using rtype = yy_hdl::parser::token_kind_type;
using value_t = yy_hdl::parser::value_type;
using symbol_t = yy_hdl::parser::symbol_type;

YY_DECL;

