%{

#include <cstdlib>
#include <cstdio>
#include <string>
#include <vector>
#include <optional>

#include "parser/r04hdl/definitions.hpp"
#include "parser/r04hdl/yy-defs.hpp"
#include "parser/r04hdl/parser.hpp"

#define YY_USER_ACTION  loc.columns(yyleng);
extern std::vector<std::string> source_lines;

using yypar = yy_hdl::parser;

%}

%option noyywrap nounput noinput batch debug
%option prefix="yy_hdl"

DIGIT    [0-9]
ID       [[:alpha:]_][[:alnum:]_$]*
LITERAL  [[:digit:]]+[bodh]\'[[:xdigit:]xzXZ_]+
SIGN     [\[\]()=|&^;:{}~!,.?]

%%
%{
    yy_hdl::location &loc = p.location;
    loc.step();
%}

"//".*      loc.step();
{LITERAL}   return yypar::make_LITERAL(yytext, loc);
{DIGIT}+    return yypar::make_NUM(atoi(yytext), loc);

"trigger"   return yypar::make_TRIGGER(loc);
"if"        return yypar::make_IF(loc);
"else"      return yypar::make_ELSE(loc);
"unit"      return yypar::make_UNIT(loc);
"wire"      return yypar::make_WIRE(loc);
"const"     return yypar::make_CONST(loc);
"register"  return yypar::make_REG(loc);
"input"     return yypar::make_INPUT(loc);
"output"    return yypar::make_OUTPUT(loc);
"posedge"   return yypar::make_POSEDGE(loc);
"negedge"   return yypar::make_NEGEDGE(loc);
"switch"    return yypar::make_SWITCH(loc);
"case"      return yypar::make_CASE(loc);
"default"   return yypar::make_DEFAULT(loc);
"><"        return yypar::make_CONCAT(loc);
"||"        return yypar::make_LOR(loc);
"&&"        return yypar::make_LAND(loc);
"->"        return yypar::make_EDGE(loc);

{SIGN}      return symbol_t(*yy_hdltext, loc);

{ID}        return yypar::make_NAME(yy_hdltext, loc);

[ \t]+      loc.step();
\n+         loc.lines(yyleng); loc.step();
.           { throw yypar::syntax_error(
                  loc, "invalid character: " + std::string(yytext)); }
<<EOF>>     return yypar::make_YY_HDLEOF(loc);
%%

void r04HDL::parser::Parser::scan_begin() {
    yyset_debug(false);
    if (filename.empty() || filename == "-") yyin = stdin;
    else if (!(yyin = fopen(filename.c_str (), "r"))) {
        std::cerr << "cannot open " << filename << ": " << strerror(errno) << '\n';
        exit(EXIT_FAILURE);
    }
}

void r04HDL::parser::Parser::scan_end() {
    fclose(yyin);
}
