%top{
extern bool exec_is_cmd;

#define exec_make_NAME yypar::make_NAME(yytext)
#define exec_ctx_off exec_is_cmd = false;
#define exec_ctx_on exec_is_cmd = true;
#define exec_check_ctx \
    if (!exec_is_cmd) return exec_make_NAME; \
    exec_ctx_off;
}

%{

#include <cstdlib>
#include <cstdio>
#include <string>
#include <vector>
#include <optional>

#include "parser/exec/definitions.hpp"
#include "parser/exec/yy-defs.hpp"
#include "parser/exec/parser.hpp"

using yypar = yy_exec::parser;

%}

%option noyywrap nounput noinput
%option prefix="yy_exec"

DIGIT    [0-9]
ID       [[:alpha:]_][[:alnum:]_$]*
LITERAL  [[:digit:]]+[bodh]\'[[:xdigit:]xzXZ_]+
SIGN     [\[\]:=]

%%

{LITERAL}   return yypar::make_LITERAL(yytext);
{DIGIT}+    return yypar::make_NUM(atoi(yytext));

"unit"      exec_check_ctx return yypar::make_UNIT();
"u"         exec_check_ctx return yypar::make_UNIT();

"next"      exec_check_ctx return yypar::make_NEXT();
"n"         exec_check_ctx return yypar::make_NEXT();
"nn"        exec_check_ctx return yypar::make_NEXT2();

"print"     exec_check_ctx return yypar::make_PRINT();
"p"         exec_check_ctx return yypar::make_PRINT();

"quit"      exec_check_ctx return yypar::make_QUIT();
"q"         exec_check_ctx return yypar::make_QUIT();

"assign"    exec_check_ctx return yypar::make_ASSIGN();

"watch"     exec_check_ctx return yypar::make_WATCH();
"unwatch"   exec_check_ctx return yypar::make_UNWATCH();

"hide"      exec_check_ctx return yypar::make_HIDE();
"unhide"    exec_check_ctx return yypar::make_UNHIDE();

"GCLK"      return yypar::make_GCLK();

"."         exec_ctx_off; return symbol_t(*yytext);

{SIGN}      return symbol_t(*yytext);
{ID}        return yypar::make_NAME(yytext);

[ \t\n]+    /* skip spaces */;
.           { throw yypar::syntax_error(
                  "invalid character: " + std::string(yytext)); }
<<EOF>>     return yypar::make_YY_EXECEOF();
%%

bool exec_is_cmd;
