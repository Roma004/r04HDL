
%{
%}

%language "c++"
%skeleton "lalr1.cc"
%require  "3.8.2"
%header
%define api.prefix {yy_hdl}
%define api.value.type variant
%define api.token.constructor
%code requires {
#include "parser/r04hdl/definitions.hpp"

namespace r04HDL::parser {
class Parser;
};

}

%param { r04HDL::parser::Parser &p }

%locations
// %define parse.trace
%define parse.error detailed
%define parse.lac full

%code {

#include "parser/r04hdl/parser.hpp"
#include "parser/r04hdl/yy-defs.hpp"
#include "parser/r04hdl/definitions.hpp"

#define E(_action)                                               \
    try {                                                        \
        _action;                                                 \
    } catch (const exceptions::BadExpressionError &e) {          \
        throw yy_hdl::parser::syntax_error(p.location, e.what()); \
    }

}

%printer { [&yyo](auto &arg) { yyo << arg; }($$); } <*>;

%token <std::string> NAME LITERAL
%token <int> NUM
%token TRIGGER IF UNIT SWITCH
%token POSEDGE NEGEDGE
%token WIRE CONST REG
%token INPUT OUTPUT CASE DEFAULT
%nonassoc IFX
%nonassoc ELSE
%nonassoc ':' '?'
%nonassoc '='
%left '|'
%left '&' '^'
%left LOR
%left LAND CONCAT
%nonassoc '!' '~'
%nonassoc '[' ']' '.' EDGE
%nonassoc '(' ')'
%type <object_id> decl decl_const decl_reg decl_wire trg_args
%type <ID> rvalue lvalue lref
%type <trigger_cond> condition
%type <switch_t> switch_cond

%%
program: /* NULL */
       | program unit
       ;

unit: UNIT NAME                           {E( p.reg.add_unit($2); )}
      '(' args_list ')' '{' stmt_list '}' {E( p.reg.pop_blk(); )}
    ;

args_list: arg
         | args_list ',' arg
         ;

arg: INPUT  decl_wire {E( p.reg.set_input($2);  )}
   | OUTPUT decl_reg  {E( p.reg.set_output($2); )}
   | OUTPUT decl_wire {E( p.reg.set_output($2); )}
   ;

trigger: TRIGGER '(' trg_args ')' {E( p.reg.make_trigger($3); )}
         '{' blk_stmt_list '}'    {E( p.reg.pop_blk(); )}

trg_args: condition              {E( $$ = p.reg.make_trigger_condition(mv($1)); )}
        | trg_args ',' condition {E( $$ = p.reg.add_trigger_condition($1, mv($3)); )}
        ;

condition: POSEDGE rvalue {E( $$ = trigger_cond(TriggerAt::POSEDGE, mv($2)); )}
         | NEGEDGE rvalue {E( $$ = trigger_cond(TriggerAt::NEGEDGE, mv($2)); )}
         ;

lref: NAME                     {E( $$ = mv(p.reg.make_id($1)); )}
    | '(' lref ')'             {E( $$ = mv($2); )}
    | lref '[' NUM ':' NUM ']' {E( $$ = p.reg.make_slice(mv($1), $3, $5); )}
    | lref '[' NUM ']'         {E( $$ = mv(p.reg.update_id(mv($1), $3)); )}
    | lref '.' NAME            {E( $$ = mv(p.reg.update_id(mv($1), $3)); )}
    ;

decl_wire: WIRE NAME                     {E( $$ = p.reg.make_wire($2); )}
         | WIRE '[' NUM ':' NUM ']' NAME {E( $$ = p.reg.make_bus($7, $3, $5); )}
         ;

decl_reg: REG '[' NUM ':' NUM ']' NAME {E( $$ = p.reg.make_register($7, $3, $5, p.get_line_no()); )}
        ;

decl: decl '[' NUM ']' {E( $$ = p.reg.make_array($1, $3); )}
    | decl_wire        {E( $$ = $1; )}
    | decl_reg         {E( $$ = $1; )}
    | NAME NAME        {E( $$ = p.reg.make_subunit($2, $1); )}
    ;

lvalue: lref {E( $$ = mv($1); )}
      | decl {E( $$ = mv($1); )}
      ;

rvalue: NAME                       {E( $$ = mv(p.reg.make_id($1)); )}
      | LITERAL                    {E( $$ = p.reg.make_tmp_const($1); )}
      | '(' rvalue ')'             {E( $$ = mv($2); )}
      | rvalue '[' NUM ':' NUM ']' {E( $$ = p.reg.make_slice(mv($1), $3, $5); )}
      | rvalue '[' NUM ']'         {E( $$ = mv(p.reg.update_id(mv($1), $3)); )}
      | rvalue '.' NAME            {E( $$ = mv(p.reg.update_id(mv($1), $3)); )}
      | '!' rvalue                 {E( $$ = p.reg.make_unary<LogicNot>(mv($2)); )}
      | '~' rvalue                 {E( $$ = p.reg.make_unary<BitwiseNot>(mv($2)); )}
      | rvalue CONCAT rvalue       {E( $$ = p.reg.make_binary<Concatenation>(mv($1), mv($3)); )}
      | rvalue LOR rvalue          {E( $$ = p.reg.make_binary<LogicOr>(mv($1), mv($3)); )}
      | rvalue LAND rvalue         {E( $$ = p.reg.make_binary<LogicAnd>(mv($1), mv($3)); )}
      | rvalue '|' rvalue          {E( $$ = p.reg.make_binary<BitwiseOr>(mv($1), mv($3)); )}
      | rvalue '&' rvalue          {E( $$ = p.reg.make_binary<BitwiseAnd>(mv($1), mv($3)); )}
      | rvalue '^' rvalue          {E( $$ = p.reg.make_binary<BitwiseXor>(mv($1), mv($3)); )}
      | rvalue '?' rvalue ':' rvalue {E( $$ = p.reg.make_ternary(mv($1), mv($3), mv($5)); )}
      | switch_cond '{' cases_list '}' {E( $$ = mv(p.reg.make_switch(mv($1))); )}
      ;

decl_const: CONST NAME '=' LITERAL {E( $$ = p.reg.make_const($2, $4); )}
          ;

decl_unit: NAME NAME '(' {E( p.reg.make_subunit($2, $1); )}
           unit_assign_in_stmt_list ')' '{' unit_assign_out_stmt_list '}'
         ;

unit_assign_in_stmt: '.' NAME '=' rvalue {E( p.reg.make_assign(p.reg.subunit_id($2), mv($4)); )}
                   ;

unit_assign_out_stmt: '.' NAME EDGE rvalue
                      {E( p.reg.make_assign(mv($4), p.reg.subunit_id($2)); )}
                    ;

switch_cond: SWITCH '(' rvalue ')' {E( $$ = p.reg.make_switch(mv($3)); )}
           ;

switch_case: CASE LITERAL ':' rvalue {E( p.reg.add_switch_case(mv($2), mv($4)); )}
           | CASE NAME ':' rvalue    {E( p.reg.add_switch_case(p.reg.make_id($2), mv($4)); )}
           | DEFAULT ':' rvalue      {E( p.reg.add_switch_default(mv($3)); )}
           ;

stmt: ';'
    | decl ';'
    | decl_const ';'
    | decl_unit ';'
    | lvalue '=' rvalue ';' {E( p.reg.make_assign(mv($1), mv($3)); )}
    | trigger
    ;

blk_stmt: lref '=' rvalue ';'              {E( p.reg.make_sentence(mv($1), mv($3)); )}
        | if_cond blk_stmt ELSE blk_stmt   {E( p.reg.pop_blk(); )}
        | if_cond blk_stmt %prec IFX       {E( p.reg.pop_blk(); )}
        | '{' {E( p.reg.make_block(); )} blk_stmt_list '}' {E( p.reg.pop_blk(); )}
        ;

if_cond: IF '(' rvalue ')'  {E( p.reg.make_conditional_stmt(mv($3)); )}
       ;

blk_stmt_list: blk_stmt_list blk_stmt
             | /* NULL */
             ;

stmt_list: /* NULL */
         | stmt_list_ne
         ;

stmt_list_ne: stmt stmt_list_ne
            | stmt
            ;

cases_list: switch_case ';'
          | cases_list switch_case ';'
          ;

unit_assign_in_stmt_list: /* empty */
                        | unit_assign_in_stmt
                        | unit_assign_in_stmt_list ',' unit_assign_in_stmt
                        ;

unit_assign_out_stmt_list: /* empty */
                         | unit_assign_out_stmt
                         | unit_assign_out_stmt_list ',' unit_assign_out_stmt
                         ;
%%

std::ostream &operator<<(
    std::ostream &out, const r04HDL::frontend::engine::ID &id
) {
    for (unsigned i = 0; i < id.size(); ++i) {
        if (id[i].is_index()) out << '[' << id[i].as_index() << ']';
        else out << '.' << id[i].as_attribute();
    }
    return out;
}
