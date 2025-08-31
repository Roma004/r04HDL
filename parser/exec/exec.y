
%{
%}

%language "c++"
%skeleton "lalr1.cc"
%require  "3.8.2"
%header
%define api.prefix {yy_exec}
%define api.value.type variant
%define api.token.constructor
%code requires {
#include "parser/exec/definitions.hpp"

namespace r04HDL::executor {
class Parser;
};

}

%param { r04HDL::executor::Parser &p }

// %define parse.trace
%define parse.error detailed
%define parse.lac full

%code {

#include "parser/exec/parser.hpp"
#include "parser/exec/yy-defs.hpp"
#include "parser/exec/definitions.hpp"

#define PR(msg) \
    std::cout << "DEBUG: " << msg << std::endl;

#define PRF(msg, ...) \
    std::cout << "DEBUG: " << std::format(msg, __VA_ARGS__) << std::endl;

#define PRINT(msg) \
    std::cout << msg << std::endl;

#define WFORM p.exec.wform
}

%printer { [&yyo](auto &arg) { yyo << arg; }($$); } <*>;

%token <std::string> NAME LITERAL
%token <int> NUM
%token UNIT NEXT NEXT2 PRINT QUIT ASSIGN WATCH UNWATCH HIDE UNHIDE
%token GCLK
%nonassoc '='
%nonassoc '[' ']' '.'
%type <Executor::Signal> token inp_token

%%
input: %empty
     | input cmd
     ;

cmd: UNIT NAME                    { p.exec.set_unit(mv($2)); }
   | PRINT token                  { PRINT($2.get_value()); }
   | NEXT                         { p.exec.step(); }
   | NEXT2                        { p.exec.step(2); }
   | NEXT NUM                     { p.exec.step($2); }
   | ASSIGN inp_token '=' LITERAL { $2.assign($4); p.exec.wform.redraw(); }
   | ASSIGN inp_token '=' GCLK    { $2.assign(p.exec._sig_gclk); p.exec.wform.redraw(); }
   | WATCH token                  { p.exec.watch($2); }
   | UNWATCH token                { p.exec.unwatch($2); }
   | HIDE token                   { p.exec.hide($2); }
   | UNHIDE token                 { p.exec.unhide($2); }
   | QUIT                         { p.quit(true); }
   ;

token: NAME                      { $$ = p.exec.get_signal($1); }
     | token '[' NUM ']'         { $1.push($3); $$ = mv($1); }
     | token '.' NAME            { $1.push(mv($3)); $$ = mv($1); }
     | token '[' NUM ':' NUM ']' { $1.slice($3, $5); $$ = mv($1); }
     ;

inp_token: NAME                      { $$ = p.exec.get_input_signal($1); }
         | token '[' NUM ']'         { $1.push($3); $$ = mv($1); }
         | token '[' NUM ':' NUM ']' { $1.slice($3, $5); $$ = mv($1); }
         ;

%%
