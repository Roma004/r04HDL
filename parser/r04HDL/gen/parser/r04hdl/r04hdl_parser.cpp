// A Bison parser, made by GNU Bison 3.8.2.

// Skeleton implementation for Bison LALR(1) parsers in C++

// Copyright (C) 2002-2015, 2018-2021 Free Software Foundation, Inc.

// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.

// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.

// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

// As a special exception, you may create a larger work that contains
// part or all of the Bison parser skeleton and distribute that work
// under terms of your choice, so long as that work isn't itself a
// parser generator using the skeleton or a modified version thereof
// as a parser skeleton.  Alternatively, if you modify or redistribute
// the parser skeleton itself, you may (at your option) remove this
// special exception, which will cause the skeleton and the resulting
// Bison output files to be licensed under the GNU General Public
// License without this special exception.

// This special exception was added by the Free Software Foundation in
// version 2.2 of Bison.

// DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
// especially those whose name start with YY_ or yy_.  They are
// private implementation details that can be changed or removed.


// Take the name prefix into account.
#define yylex   yy_hdllex

// First part of user prologue.
#line 2 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"


#line 46 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"


#include "r04hdl_parser.hpp"


// Unqualified %code blocks.
#line 28 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"


#include "parser/r04hdl/parser.hpp"
#include "parser/r04hdl/yy-defs.hpp"
#include "parser/r04hdl/definitions.hpp"

#define E(_action)                                               \
    try {                                                        \
        _action;                                                 \
    } catch (const exceptions::BadExpressionError &e) {          \
        throw yy_hdl::parser::syntax_error(p.location, e.what()); \
    }


#line 68 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"


#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> // FIXME: INFRINGES ON USER NAME SPACE.
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif


// Whether we are compiled with exception support.
#ifndef YY_EXCEPTIONS
# if defined __GNUC__ && !defined __EXCEPTIONS
#  define YY_EXCEPTIONS 0
# else
#  define YY_EXCEPTIONS 1
# endif
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K].location)
/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

# ifndef YYLLOC_DEFAULT
#  define YYLLOC_DEFAULT(Current, Rhs, N)                               \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).begin  = YYRHSLOC (Rhs, 1).begin;                   \
          (Current).end    = YYRHSLOC (Rhs, N).end;                     \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).begin = (Current).end = YYRHSLOC (Rhs, 0).end;      \
        }                                                               \
    while (false)
# endif


// Enable debugging if requested.
#if YY_HDLDEBUG

// A pseudo ostream that takes yydebug_ into account.
# define YYCDEBUG if (yydebug_) (*yycdebug_)

# define YY_SYMBOL_PRINT(Title, Symbol)         \
  do {                                          \
    if (yydebug_)                               \
    {                                           \
      *yycdebug_ << Title << ' ';               \
      yy_print_ (*yycdebug_, Symbol);           \
      *yycdebug_ << '\n';                       \
    }                                           \
  } while (false)

# define YY_REDUCE_PRINT(Rule)          \
  do {                                  \
    if (yydebug_)                       \
      yy_reduce_print_ (Rule);          \
  } while (false)

# define YY_STACK_PRINT()               \
  do {                                  \
    if (yydebug_)                       \
      yy_stack_print_ ();                \
  } while (false)

#else // !YY_HDLDEBUG

# define YYCDEBUG if (false) std::cerr
# define YY_SYMBOL_PRINT(Title, Symbol)  YY_USE (Symbol)
# define YY_REDUCE_PRINT(Rule)           static_cast<void> (0)
# define YY_STACK_PRINT()                static_cast<void> (0)

#endif // !YY_HDLDEBUG

#define yyerrok         (yyerrstatus_ = 0)
#define yyclearin       (yyla.clear ())

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYRECOVERING()  (!!yyerrstatus_)

namespace yy_hdl {
#line 160 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"

  /// Build a parser object.
  parser::parser (r04HDL::parser::Parser &p_yyarg)
#if YY_HDLDEBUG
    : yydebug_ (false),
      yycdebug_ (&std::cerr),
#else
    :
#endif
      yy_lac_established_ (false),
      p (p_yyarg)
  {}

  parser::~parser ()
  {}

  parser::syntax_error::~syntax_error () YY_NOEXCEPT YY_NOTHROW
  {}

  /*---------.
  | symbol.  |
  `---------*/



  // by_state.
  parser::by_state::by_state () YY_NOEXCEPT
    : state (empty_state)
  {}

  parser::by_state::by_state (const by_state& that) YY_NOEXCEPT
    : state (that.state)
  {}

  void
  parser::by_state::clear () YY_NOEXCEPT
  {
    state = empty_state;
  }

  void
  parser::by_state::move (by_state& that)
  {
    state = that.state;
    that.clear ();
  }

  parser::by_state::by_state (state_type s) YY_NOEXCEPT
    : state (s)
  {}

  parser::symbol_kind_type
  parser::by_state::kind () const YY_NOEXCEPT
  {
    if (state == empty_state)
      return symbol_kind::S_YYEMPTY;
    else
      return YY_CAST (symbol_kind_type, yystos_[+state]);
  }

  parser::stack_symbol_type::stack_symbol_type ()
  {}

  parser::stack_symbol_type::stack_symbol_type (YY_RVREF (stack_symbol_type) that)
    : super_type (YY_MOVE (that.state), YY_MOVE (that.location))
  {
    switch (that.kind ())
    {
      case symbol_kind::S_lref: // lref
      case symbol_kind::S_lvalue: // lvalue
      case symbol_kind::S_rvalue: // rvalue
        value.YY_MOVE_OR_COPY< ID > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_NUM: // NUM
        value.YY_MOVE_OR_COPY< int > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_trg_args: // trg_args
      case symbol_kind::S_decl_wire: // decl_wire
      case symbol_kind::S_decl_reg: // decl_reg
      case symbol_kind::S_decl: // decl
      case symbol_kind::S_decl_const: // decl_const
        value.YY_MOVE_OR_COPY< object_id > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_NAME: // NAME
      case symbol_kind::S_LITERAL: // LITERAL
        value.YY_MOVE_OR_COPY< std::string > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_switch_cond: // switch_cond
        value.YY_MOVE_OR_COPY< switch_t > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_condition: // condition
        value.YY_MOVE_OR_COPY< trigger_cond > (YY_MOVE (that.value));
        break;

      default:
        break;
    }

#if 201103L <= YY_CPLUSPLUS
    // that is emptied.
    that.state = empty_state;
#endif
  }

  parser::stack_symbol_type::stack_symbol_type (state_type s, YY_MOVE_REF (symbol_type) that)
    : super_type (s, YY_MOVE (that.location))
  {
    switch (that.kind ())
    {
      case symbol_kind::S_lref: // lref
      case symbol_kind::S_lvalue: // lvalue
      case symbol_kind::S_rvalue: // rvalue
        value.move< ID > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_NUM: // NUM
        value.move< int > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_trg_args: // trg_args
      case symbol_kind::S_decl_wire: // decl_wire
      case symbol_kind::S_decl_reg: // decl_reg
      case symbol_kind::S_decl: // decl
      case symbol_kind::S_decl_const: // decl_const
        value.move< object_id > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_NAME: // NAME
      case symbol_kind::S_LITERAL: // LITERAL
        value.move< std::string > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_switch_cond: // switch_cond
        value.move< switch_t > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_condition: // condition
        value.move< trigger_cond > (YY_MOVE (that.value));
        break;

      default:
        break;
    }

    // that is emptied.
    that.kind_ = symbol_kind::S_YYEMPTY;
  }

#if YY_CPLUSPLUS < 201103L
  parser::stack_symbol_type&
  parser::stack_symbol_type::operator= (const stack_symbol_type& that)
  {
    state = that.state;
    switch (that.kind ())
    {
      case symbol_kind::S_lref: // lref
      case symbol_kind::S_lvalue: // lvalue
      case symbol_kind::S_rvalue: // rvalue
        value.copy< ID > (that.value);
        break;

      case symbol_kind::S_NUM: // NUM
        value.copy< int > (that.value);
        break;

      case symbol_kind::S_trg_args: // trg_args
      case symbol_kind::S_decl_wire: // decl_wire
      case symbol_kind::S_decl_reg: // decl_reg
      case symbol_kind::S_decl: // decl
      case symbol_kind::S_decl_const: // decl_const
        value.copy< object_id > (that.value);
        break;

      case symbol_kind::S_NAME: // NAME
      case symbol_kind::S_LITERAL: // LITERAL
        value.copy< std::string > (that.value);
        break;

      case symbol_kind::S_switch_cond: // switch_cond
        value.copy< switch_t > (that.value);
        break;

      case symbol_kind::S_condition: // condition
        value.copy< trigger_cond > (that.value);
        break;

      default:
        break;
    }

    location = that.location;
    return *this;
  }

  parser::stack_symbol_type&
  parser::stack_symbol_type::operator= (stack_symbol_type& that)
  {
    state = that.state;
    switch (that.kind ())
    {
      case symbol_kind::S_lref: // lref
      case symbol_kind::S_lvalue: // lvalue
      case symbol_kind::S_rvalue: // rvalue
        value.move< ID > (that.value);
        break;

      case symbol_kind::S_NUM: // NUM
        value.move< int > (that.value);
        break;

      case symbol_kind::S_trg_args: // trg_args
      case symbol_kind::S_decl_wire: // decl_wire
      case symbol_kind::S_decl_reg: // decl_reg
      case symbol_kind::S_decl: // decl
      case symbol_kind::S_decl_const: // decl_const
        value.move< object_id > (that.value);
        break;

      case symbol_kind::S_NAME: // NAME
      case symbol_kind::S_LITERAL: // LITERAL
        value.move< std::string > (that.value);
        break;

      case symbol_kind::S_switch_cond: // switch_cond
        value.move< switch_t > (that.value);
        break;

      case symbol_kind::S_condition: // condition
        value.move< trigger_cond > (that.value);
        break;

      default:
        break;
    }

    location = that.location;
    // that is emptied.
    that.state = empty_state;
    return *this;
  }
#endif

  template <typename Base>
  void
  parser::yy_destroy_ (const char* yymsg, basic_symbol<Base>& yysym) const
  {
    if (yymsg)
      YY_SYMBOL_PRINT (yymsg, yysym);
  }

#if YY_HDLDEBUG
  template <typename Base>
  void
  parser::yy_print_ (std::ostream& yyo, const basic_symbol<Base>& yysym) const
  {
    std::ostream& yyoutput = yyo;
    YY_USE (yyoutput);
    if (yysym.empty ())
      yyo << "empty symbol";
    else
      {
        symbol_kind_type yykind = yysym.kind ();
        yyo << (yykind < YYNTOKENS ? "token" : "nterm")
            << ' ' << yysym.name () << " ("
            << yysym.location << ": ";
        switch (yykind)
    {
      case symbol_kind::S_NAME: // NAME
#line 43 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                 { [&yyo](auto &arg) { yyo << arg; }(yysym.value.template as < std::string > ()); }
#line 436 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
        break;

      case symbol_kind::S_LITERAL: // LITERAL
#line 43 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                 { [&yyo](auto &arg) { yyo << arg; }(yysym.value.template as < std::string > ()); }
#line 442 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
        break;

      case symbol_kind::S_NUM: // NUM
#line 43 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                 { [&yyo](auto &arg) { yyo << arg; }(yysym.value.template as < int > ()); }
#line 448 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
        break;

      case symbol_kind::S_trg_args: // trg_args
#line 43 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                 { [&yyo](auto &arg) { yyo << arg; }(yysym.value.template as < object_id > ()); }
#line 454 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
        break;

      case symbol_kind::S_condition: // condition
#line 43 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                 { [&yyo](auto &arg) { yyo << arg; }(yysym.value.template as < trigger_cond > ()); }
#line 460 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
        break;

      case symbol_kind::S_lref: // lref
#line 43 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                 { [&yyo](auto &arg) { yyo << arg; }(yysym.value.template as < ID > ()); }
#line 466 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
        break;

      case symbol_kind::S_decl_wire: // decl_wire
#line 43 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                 { [&yyo](auto &arg) { yyo << arg; }(yysym.value.template as < object_id > ()); }
#line 472 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
        break;

      case symbol_kind::S_decl_reg: // decl_reg
#line 43 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                 { [&yyo](auto &arg) { yyo << arg; }(yysym.value.template as < object_id > ()); }
#line 478 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
        break;

      case symbol_kind::S_decl: // decl
#line 43 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                 { [&yyo](auto &arg) { yyo << arg; }(yysym.value.template as < object_id > ()); }
#line 484 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
        break;

      case symbol_kind::S_lvalue: // lvalue
#line 43 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                 { [&yyo](auto &arg) { yyo << arg; }(yysym.value.template as < ID > ()); }
#line 490 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
        break;

      case symbol_kind::S_rvalue: // rvalue
#line 43 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                 { [&yyo](auto &arg) { yyo << arg; }(yysym.value.template as < ID > ()); }
#line 496 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
        break;

      case symbol_kind::S_decl_const: // decl_const
#line 43 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                 { [&yyo](auto &arg) { yyo << arg; }(yysym.value.template as < object_id > ()); }
#line 502 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
        break;

      case symbol_kind::S_switch_cond: // switch_cond
#line 43 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                 { [&yyo](auto &arg) { yyo << arg; }(yysym.value.template as < switch_t > ()); }
#line 508 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
        break;

      default:
        break;
    }
        yyo << ')';
      }
  }
#endif

  void
  parser::yypush_ (const char* m, YY_MOVE_REF (stack_symbol_type) sym)
  {
    if (m)
      YY_SYMBOL_PRINT (m, sym);
    yystack_.push (YY_MOVE (sym));
  }

  void
  parser::yypush_ (const char* m, state_type s, YY_MOVE_REF (symbol_type) sym)
  {
#if 201103L <= YY_CPLUSPLUS
    yypush_ (m, stack_symbol_type (s, std::move (sym)));
#else
    stack_symbol_type ss (s, sym);
    yypush_ (m, ss);
#endif
  }

  void
  parser::yypop_ (int n) YY_NOEXCEPT
  {
    yystack_.pop (n);
  }

#if YY_HDLDEBUG
  std::ostream&
  parser::debug_stream () const
  {
    return *yycdebug_;
  }

  void
  parser::set_debug_stream (std::ostream& o)
  {
    yycdebug_ = &o;
  }


  parser::debug_level_type
  parser::debug_level () const
  {
    return yydebug_;
  }

  void
  parser::set_debug_level (debug_level_type l)
  {
    yydebug_ = l;
  }
#endif // YY_HDLDEBUG

  parser::state_type
  parser::yy_lr_goto_state_ (state_type yystate, int yysym)
  {
    int yyr = yypgoto_[yysym - YYNTOKENS] + yystate;
    if (0 <= yyr && yyr <= yylast_ && yycheck_[yyr] == yystate)
      return yytable_[yyr];
    else
      return yydefgoto_[yysym - YYNTOKENS];
  }

  bool
  parser::yy_pact_value_is_default_ (int yyvalue) YY_NOEXCEPT
  {
    return yyvalue == yypact_ninf_;
  }

  bool
  parser::yy_table_value_is_error_ (int yyvalue) YY_NOEXCEPT
  {
    return yyvalue == yytable_ninf_;
  }

  int
  parser::operator() ()
  {
    return parse ();
  }

  int
  parser::parse ()
  {
    int yyn;
    /// Length of the RHS of the rule being reduced.
    int yylen = 0;

    // Error handling.
    int yynerrs_ = 0;
    int yyerrstatus_ = 0;

    /// The lookahead symbol.
    symbol_type yyla;

    /// The locations where the error started and ended.
    stack_symbol_type yyerror_range[3];

    /// The return value of parse ().
    int yyresult;

    // Discard the LAC context in case there still is one left from a
    // previous invocation.
    yy_lac_discard_ ("init");

#if YY_EXCEPTIONS
    try
#endif // YY_EXCEPTIONS
      {
    YYCDEBUG << "Starting parse\n";


    /* Initialize the stack.  The initial state will be set in
       yynewstate, since the latter expects the semantical and the
       location values to have been already stored, initialize these
       stacks with a primary value.  */
    yystack_.clear ();
    yypush_ (YY_NULLPTR, 0, YY_MOVE (yyla));

  /*-----------------------------------------------.
  | yynewstate -- push a new symbol on the stack.  |
  `-----------------------------------------------*/
  yynewstate:
    YYCDEBUG << "Entering state " << int (yystack_[0].state) << '\n';
    YY_STACK_PRINT ();

    // Accept?
    if (yystack_[0].state == yyfinal_)
      YYACCEPT;

    goto yybackup;


  /*-----------.
  | yybackup.  |
  `-----------*/
  yybackup:
    // Try to take a decision without lookahead.
    yyn = yypact_[+yystack_[0].state];
    if (yy_pact_value_is_default_ (yyn))
      goto yydefault;

    // Read a lookahead token.
    if (yyla.empty ())
      {
        YYCDEBUG << "Reading a token\n";
#if YY_EXCEPTIONS
        try
#endif // YY_EXCEPTIONS
          {
            symbol_type yylookahead (yylex (p));
            yyla.move (yylookahead);
          }
#if YY_EXCEPTIONS
        catch (const syntax_error& yyexc)
          {
            YYCDEBUG << "Caught exception: " << yyexc.what() << '\n';
            error (yyexc);
            goto yyerrlab1;
          }
#endif // YY_EXCEPTIONS
      }
    YY_SYMBOL_PRINT ("Next token is", yyla);

    if (yyla.kind () == symbol_kind::S_YYerror)
    {
      // The scanner already issued an error message, process directly
      // to error recovery.  But do not keep the error token as
      // lookahead, it is too special and may lead us to an endless
      // loop in error recovery. */
      yyla.kind_ = symbol_kind::S_YYUNDEF;
      goto yyerrlab1;
    }

    /* If the proper action on seeing token YYLA.TYPE is to reduce or
       to detect an error, take that action.  */
    yyn += yyla.kind ();
    if (yyn < 0 || yylast_ < yyn || yycheck_[yyn] != yyla.kind ())
      {
        if (!yy_lac_establish_ (yyla.kind ()))
          goto yyerrlab;
        goto yydefault;
      }

    // Reduce or error.
    yyn = yytable_[yyn];
    if (yyn <= 0)
      {
        if (yy_table_value_is_error_ (yyn))
          goto yyerrlab;
        if (!yy_lac_establish_ (yyla.kind ()))
          goto yyerrlab;

        yyn = -yyn;
        goto yyreduce;
      }

    // Count tokens shifted since error; after three, turn off error status.
    if (yyerrstatus_)
      --yyerrstatus_;

    // Shift the lookahead token.
    yypush_ ("Shifting", state_type (yyn), YY_MOVE (yyla));
    yy_lac_discard_ ("shift");
    goto yynewstate;


  /*-----------------------------------------------------------.
  | yydefault -- do the default action for the current state.  |
  `-----------------------------------------------------------*/
  yydefault:
    yyn = yydefact_[+yystack_[0].state];
    if (yyn == 0)
      goto yyerrlab;
    goto yyreduce;


  /*-----------------------------.
  | yyreduce -- do a reduction.  |
  `-----------------------------*/
  yyreduce:
    yylen = yyr2_[yyn];
    {
      stack_symbol_type yylhs;
      yylhs.state = yy_lr_goto_state_ (yystack_[yylen].state, yyr1_[yyn]);
      /* Variants are always initialized to an empty instance of the
         correct type. The default '$$ = $1' action is NOT applied
         when using variants.  */
      switch (yyr1_[yyn])
    {
      case symbol_kind::S_lref: // lref
      case symbol_kind::S_lvalue: // lvalue
      case symbol_kind::S_rvalue: // rvalue
        yylhs.value.emplace< ID > ();
        break;

      case symbol_kind::S_NUM: // NUM
        yylhs.value.emplace< int > ();
        break;

      case symbol_kind::S_trg_args: // trg_args
      case symbol_kind::S_decl_wire: // decl_wire
      case symbol_kind::S_decl_reg: // decl_reg
      case symbol_kind::S_decl: // decl
      case symbol_kind::S_decl_const: // decl_const
        yylhs.value.emplace< object_id > ();
        break;

      case symbol_kind::S_NAME: // NAME
      case symbol_kind::S_LITERAL: // LITERAL
        yylhs.value.emplace< std::string > ();
        break;

      case symbol_kind::S_switch_cond: // switch_cond
        yylhs.value.emplace< switch_t > ();
        break;

      case symbol_kind::S_condition: // condition
        yylhs.value.emplace< trigger_cond > ();
        break;

      default:
        break;
    }


      // Default location.
      {
        stack_type::slice range (yystack_, yylen);
        YYLLOC_DEFAULT (yylhs.location, range, yylen);
        yyerror_range[1].location = yylhs.location;
      }

      // Perform the reduction.
      YY_REDUCE_PRINT (yyn);
#if YY_EXCEPTIONS
      try
#endif // YY_EXCEPTIONS
        {
          switch (yyn)
            {
  case 4: // $@1: %empty
#line 72 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                          {E( p.reg.add_unit(yystack_[0].value.as < std::string > ()); )}
#line 802 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 5: // unit: UNIT NAME $@1 '(' args_list ')' '{' stmt_list '}'
#line 73 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                          {E( p.reg.pop_blk(); )}
#line 808 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 8: // arg: INPUT decl_wire
#line 80 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                      {E( p.reg.set_input(yystack_[0].value.as < object_id > ());  )}
#line 814 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 9: // arg: OUTPUT decl_reg
#line 81 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                      {E( p.reg.set_output(yystack_[0].value.as < object_id > ()); )}
#line 820 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 10: // arg: OUTPUT decl_wire
#line 82 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                      {E( p.reg.set_output(yystack_[0].value.as < object_id > ()); )}
#line 826 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 11: // $@2: %empty
#line 85 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                  {E( p.reg.make_trigger(yystack_[1].value.as < object_id > ()); )}
#line 832 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 12: // trigger: TRIGGER '(' trg_args ')' $@2 '{' blk_stmt_list '}'
#line 86 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                  {E( p.reg.pop_blk(); )}
#line 838 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 13: // trg_args: condition
#line 88 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                 {E( yylhs.value.as < object_id > () = p.reg.make_trigger_condition(mv(yystack_[0].value.as < trigger_cond > ())); )}
#line 844 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 14: // trg_args: trg_args ',' condition
#line 89 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                 {E( yylhs.value.as < object_id > () = p.reg.add_trigger_condition(yystack_[2].value.as < object_id > (), mv(yystack_[0].value.as < trigger_cond > ())); )}
#line 850 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 15: // condition: POSEDGE rvalue
#line 92 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                          {E( yylhs.value.as < trigger_cond > () = trigger_cond(TriggerAt::POSEDGE, mv(yystack_[0].value.as < ID > ())); )}
#line 856 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 16: // condition: NEGEDGE rvalue
#line 93 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                          {E( yylhs.value.as < trigger_cond > () = trigger_cond(TriggerAt::NEGEDGE, mv(yystack_[0].value.as < ID > ())); )}
#line 862 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 17: // lref: NAME
#line 96 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                               {E( yylhs.value.as < ID > () = mv(p.reg.make_id(yystack_[0].value.as < std::string > ())); )}
#line 868 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 18: // lref: '(' lref ')'
#line 97 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                               {E( yylhs.value.as < ID > () = mv(yystack_[1].value.as < ID > ()); )}
#line 874 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 19: // lref: lref '[' NUM ':' NUM ']'
#line 98 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                               {E( yylhs.value.as < ID > () = p.reg.make_slice(mv(yystack_[5].value.as < ID > ()), yystack_[3].value.as < int > (), yystack_[1].value.as < int > ()); )}
#line 880 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 20: // lref: lref '[' NUM ']'
#line 99 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                               {E( yylhs.value.as < ID > () = mv(p.reg.update_id(mv(yystack_[3].value.as < ID > ()), yystack_[1].value.as < int > ())); )}
#line 886 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 21: // lref: lref '.' NAME
#line 100 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                               {E( yylhs.value.as < ID > () = mv(p.reg.update_id(mv(yystack_[2].value.as < ID > ()), yystack_[0].value.as < std::string > ())); )}
#line 892 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 22: // decl_wire: WIRE NAME
#line 103 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                         {E( yylhs.value.as < object_id > () = p.reg.make_wire(yystack_[0].value.as < std::string > ()); )}
#line 898 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 23: // decl_wire: WIRE '[' NUM ':' NUM ']' NAME
#line 104 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                         {E( yylhs.value.as < object_id > () = p.reg.make_bus(yystack_[0].value.as < std::string > (), yystack_[4].value.as < int > (), yystack_[2].value.as < int > ()); )}
#line 904 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 24: // decl_reg: REG '[' NUM ':' NUM ']' NAME
#line 107 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                       {E( yylhs.value.as < object_id > () = p.reg.make_register(yystack_[0].value.as < std::string > (), yystack_[4].value.as < int > (), yystack_[2].value.as < int > (), p.get_line_no()); )}
#line 910 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 25: // decl: decl '[' NUM ']'
#line 110 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                       {E( yylhs.value.as < object_id > () = p.reg.make_array(yystack_[3].value.as < object_id > (), yystack_[1].value.as < int > ()); )}
#line 916 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 26: // decl: decl_wire
#line 111 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                       {E( yylhs.value.as < object_id > () = yystack_[0].value.as < object_id > (); )}
#line 922 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 27: // decl: decl_reg
#line 112 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                       {E( yylhs.value.as < object_id > () = yystack_[0].value.as < object_id > (); )}
#line 928 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 28: // decl: NAME NAME
#line 113 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                       {E( yylhs.value.as < object_id > () = p.reg.make_subunit(yystack_[0].value.as < std::string > (), yystack_[1].value.as < std::string > ()); )}
#line 934 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 29: // lvalue: lref
#line 116 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
             {E( yylhs.value.as < ID > () = mv(yystack_[0].value.as < ID > ()); )}
#line 940 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 30: // lvalue: decl
#line 117 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
             {E( yylhs.value.as < ID > () = mv(yystack_[0].value.as < object_id > ()); )}
#line 946 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 31: // rvalue: NAME
#line 120 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                   {E( yylhs.value.as < ID > () = mv(p.reg.make_id(yystack_[0].value.as < std::string > ())); )}
#line 952 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 32: // rvalue: LITERAL
#line 121 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                   {E( yylhs.value.as < ID > () = p.reg.make_tmp_const(yystack_[0].value.as < std::string > ()); )}
#line 958 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 33: // rvalue: '(' rvalue ')'
#line 122 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                   {E( yylhs.value.as < ID > () = mv(yystack_[1].value.as < ID > ()); )}
#line 964 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 34: // rvalue: rvalue '[' NUM ':' NUM ']'
#line 123 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                   {E( yylhs.value.as < ID > () = p.reg.make_slice(mv(yystack_[5].value.as < ID > ()), yystack_[3].value.as < int > (), yystack_[1].value.as < int > ()); )}
#line 970 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 35: // rvalue: rvalue '[' NUM ']'
#line 124 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                   {E( yylhs.value.as < ID > () = mv(p.reg.update_id(mv(yystack_[3].value.as < ID > ()), yystack_[1].value.as < int > ())); )}
#line 976 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 36: // rvalue: rvalue '.' NAME
#line 125 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                   {E( yylhs.value.as < ID > () = mv(p.reg.update_id(mv(yystack_[2].value.as < ID > ()), yystack_[0].value.as < std::string > ())); )}
#line 982 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 37: // rvalue: '!' rvalue
#line 126 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                   {E( yylhs.value.as < ID > () = p.reg.make_unary<LogicNot>(mv(yystack_[0].value.as < ID > ())); )}
#line 988 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 38: // rvalue: '~' rvalue
#line 127 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                   {E( yylhs.value.as < ID > () = p.reg.make_unary<BitwiseNot>(mv(yystack_[0].value.as < ID > ())); )}
#line 994 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 39: // rvalue: rvalue CONCAT rvalue
#line 128 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                   {E( yylhs.value.as < ID > () = p.reg.make_binary<Concatenation>(mv(yystack_[2].value.as < ID > ()), mv(yystack_[0].value.as < ID > ())); )}
#line 1000 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 40: // rvalue: rvalue LOR rvalue
#line 129 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                   {E( yylhs.value.as < ID > () = p.reg.make_binary<LogicOr>(mv(yystack_[2].value.as < ID > ()), mv(yystack_[0].value.as < ID > ())); )}
#line 1006 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 41: // rvalue: rvalue LAND rvalue
#line 130 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                   {E( yylhs.value.as < ID > () = p.reg.make_binary<LogicAnd>(mv(yystack_[2].value.as < ID > ()), mv(yystack_[0].value.as < ID > ())); )}
#line 1012 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 42: // rvalue: rvalue '|' rvalue
#line 131 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                   {E( yylhs.value.as < ID > () = p.reg.make_binary<BitwiseOr>(mv(yystack_[2].value.as < ID > ()), mv(yystack_[0].value.as < ID > ())); )}
#line 1018 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 43: // rvalue: rvalue '&' rvalue
#line 132 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                   {E( yylhs.value.as < ID > () = p.reg.make_binary<BitwiseAnd>(mv(yystack_[2].value.as < ID > ()), mv(yystack_[0].value.as < ID > ())); )}
#line 1024 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 44: // rvalue: rvalue '^' rvalue
#line 133 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                   {E( yylhs.value.as < ID > () = p.reg.make_binary<BitwiseXor>(mv(yystack_[2].value.as < ID > ()), mv(yystack_[0].value.as < ID > ())); )}
#line 1030 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 45: // rvalue: rvalue '?' rvalue ':' rvalue
#line 134 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                     {E( yylhs.value.as < ID > () = p.reg.make_ternary(mv(yystack_[4].value.as < ID > ()), mv(yystack_[2].value.as < ID > ()), mv(yystack_[0].value.as < ID > ())); )}
#line 1036 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 46: // rvalue: switch_cond '{' cases_list '}'
#line 135 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                       {E( yylhs.value.as < ID > () = mv(p.reg.make_switch(mv(yystack_[3].value.as < switch_t > ()))); )}
#line 1042 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 47: // decl_const: CONST NAME '=' LITERAL
#line 138 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                   {E( yylhs.value.as < object_id > () = p.reg.make_const(yystack_[2].value.as < std::string > (), yystack_[0].value.as < std::string > ()); )}
#line 1048 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 48: // $@3: %empty
#line 141 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                         {E( p.reg.make_subunit(yystack_[1].value.as < std::string > (), yystack_[2].value.as < std::string > ()); )}
#line 1054 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 50: // unit_assign_in_stmt: '.' NAME '=' rvalue
#line 145 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                         {E( p.reg.make_assign(p.reg.subunit_id(yystack_[2].value.as < std::string > ()), mv(yystack_[0].value.as < ID > ())); )}
#line 1060 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 51: // unit_assign_out_stmt: '.' NAME EDGE rvalue
#line 149 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                      {E( p.reg.make_assign(mv(yystack_[0].value.as < ID > ()), p.reg.subunit_id(yystack_[2].value.as < std::string > ())); )}
#line 1066 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 52: // switch_cond: SWITCH '(' rvalue ')'
#line 152 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                   {E( yylhs.value.as < switch_t > () = p.reg.make_switch(mv(yystack_[1].value.as < ID > ())); )}
#line 1072 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 53: // switch_case: CASE LITERAL ':' rvalue
#line 155 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                     {E( p.reg.add_switch_case(mv(yystack_[2].value.as < std::string > ()), mv(yystack_[0].value.as < ID > ())); )}
#line 1078 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 54: // switch_case: CASE NAME ':' rvalue
#line 156 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                     {E( p.reg.add_switch_case(p.reg.make_id(yystack_[2].value.as < std::string > ()), mv(yystack_[0].value.as < ID > ())); )}
#line 1084 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 55: // switch_case: DEFAULT ':' rvalue
#line 157 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                     {E( p.reg.add_switch_default(mv(yystack_[0].value.as < ID > ())); )}
#line 1090 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 60: // stmt: lvalue '=' rvalue ';'
#line 164 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                            {E( p.reg.make_assign(mv(yystack_[3].value.as < ID > ()), mv(yystack_[1].value.as < ID > ())); )}
#line 1096 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 62: // blk_stmt: lref '=' rvalue ';'
#line 168 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                           {E( p.reg.make_sentence(mv(yystack_[3].value.as < ID > ()), mv(yystack_[1].value.as < ID > ())); )}
#line 1102 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 63: // blk_stmt: if_cond blk_stmt ELSE blk_stmt
#line 169 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                           {E( p.reg.pop_blk(); )}
#line 1108 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 64: // blk_stmt: if_cond blk_stmt
#line 170 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                           {E( p.reg.pop_blk(); )}
#line 1114 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 65: // $@4: %empty
#line 171 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
              {E( p.reg.make_block(); )}
#line 1120 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 66: // blk_stmt: '{' $@4 blk_stmt_list '}'
#line 171 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                                                           {E( p.reg.pop_blk(); )}
#line 1126 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;

  case 67: // if_cond: IF '(' rvalue ')'
#line 174 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"
                            {E( p.reg.make_conditional_stmt(mv(yystack_[1].value.as < ID > ())); )}
#line 1132 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"
    break;


#line 1136 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"

            default:
              break;
            }
        }
#if YY_EXCEPTIONS
      catch (const syntax_error& yyexc)
        {
          YYCDEBUG << "Caught exception: " << yyexc.what() << '\n';
          error (yyexc);
          YYERROR;
        }
#endif // YY_EXCEPTIONS
      YY_SYMBOL_PRINT ("-> $$ =", yylhs);
      yypop_ (yylen);
      yylen = 0;

      // Shift the result of the reduction.
      yypush_ (YY_NULLPTR, YY_MOVE (yylhs));
    }
    goto yynewstate;


  /*--------------------------------------.
  | yyerrlab -- here on detecting error.  |
  `--------------------------------------*/
  yyerrlab:
    // If not already recovering from an error, report this error.
    if (!yyerrstatus_)
      {
        ++yynerrs_;
        context yyctx (*this, yyla);
        std::string msg = yysyntax_error_ (yyctx);
        error (yyla.location, YY_MOVE (msg));
      }


    yyerror_range[1].location = yyla.location;
    if (yyerrstatus_ == 3)
      {
        /* If just tried and failed to reuse lookahead token after an
           error, discard it.  */

        // Return failure if at end of input.
        if (yyla.kind () == symbol_kind::S_YYEOF)
          YYABORT;
        else if (!yyla.empty ())
          {
            yy_destroy_ ("Error: discarding", yyla);
            yyla.clear ();
          }
      }

    // Else will try to reuse lookahead token after shifting the error token.
    goto yyerrlab1;


  /*---------------------------------------------------.
  | yyerrorlab -- error raised explicitly by YYERROR.  |
  `---------------------------------------------------*/
  yyerrorlab:
    /* Pacify compilers when the user code never invokes YYERROR and
       the label yyerrorlab therefore never appears in user code.  */
    if (false)
      YYERROR;

    /* Do not reclaim the symbols of the rule whose action triggered
       this YYERROR.  */
    yypop_ (yylen);
    yylen = 0;
    YY_STACK_PRINT ();
    goto yyerrlab1;


  /*-------------------------------------------------------------.
  | yyerrlab1 -- common code for both syntax error and YYERROR.  |
  `-------------------------------------------------------------*/
  yyerrlab1:
    yyerrstatus_ = 3;   // Each real token shifted decrements this.
    // Pop stack until we find a state that shifts the error token.
    for (;;)
      {
        yyn = yypact_[+yystack_[0].state];
        if (!yy_pact_value_is_default_ (yyn))
          {
            yyn += symbol_kind::S_YYerror;
            if (0 <= yyn && yyn <= yylast_
                && yycheck_[yyn] == symbol_kind::S_YYerror)
              {
                yyn = yytable_[yyn];
                if (0 < yyn)
                  break;
              }
          }

        // Pop the current state because it cannot handle the error token.
        if (yystack_.size () == 1)
          YYABORT;

        yyerror_range[1].location = yystack_[0].location;
        yy_destroy_ ("Error: popping", yystack_[0]);
        yypop_ ();
        YY_STACK_PRINT ();
      }
    {
      stack_symbol_type error_token;

      yyerror_range[2].location = yyla.location;
      YYLLOC_DEFAULT (error_token.location, yyerror_range, 2);

      // Shift the error token.
      yy_lac_discard_ ("error recovery");
      error_token.state = state_type (yyn);
      yypush_ ("Shifting", YY_MOVE (error_token));
    }
    goto yynewstate;


  /*-------------------------------------.
  | yyacceptlab -- YYACCEPT comes here.  |
  `-------------------------------------*/
  yyacceptlab:
    yyresult = 0;
    goto yyreturn;


  /*-----------------------------------.
  | yyabortlab -- YYABORT comes here.  |
  `-----------------------------------*/
  yyabortlab:
    yyresult = 1;
    goto yyreturn;


  /*-----------------------------------------------------.
  | yyreturn -- parsing is finished, return the result.  |
  `-----------------------------------------------------*/
  yyreturn:
    if (!yyla.empty ())
      yy_destroy_ ("Cleanup: discarding lookahead", yyla);

    /* Do not reclaim the symbols of the rule whose action triggered
       this YYABORT or YYACCEPT.  */
    yypop_ (yylen);
    YY_STACK_PRINT ();
    while (1 < yystack_.size ())
      {
        yy_destroy_ ("Cleanup: popping", yystack_[0]);
        yypop_ ();
      }

    return yyresult;
  }
#if YY_EXCEPTIONS
    catch (...)
      {
        YYCDEBUG << "Exception caught: cleaning lookahead and stack\n";
        // Do not try to display the values of the reclaimed symbols,
        // as their printers might throw an exception.
        if (!yyla.empty ())
          yy_destroy_ (YY_NULLPTR, yyla);

        while (1 < yystack_.size ())
          {
            yy_destroy_ (YY_NULLPTR, yystack_[0]);
            yypop_ ();
          }
        throw;
      }
#endif // YY_EXCEPTIONS
  }

  void
  parser::error (const syntax_error& yyexc)
  {
    error (yyexc.location, yyexc.what ());
  }

  const char *
  parser::symbol_name (symbol_kind_type yysymbol)
  {
    static const char *const yy_sname[] =
    {
    "end of file", "error", "invalid token", "NAME", "LITERAL", "NUM",
  "TRIGGER", "IF", "UNIT", "SWITCH", "POSEDGE", "NEGEDGE", "WIRE", "CONST",
  "REG", "INPUT", "OUTPUT", "CASE", "DEFAULT", "IFX", "ELSE", "':'", "'?'",
  "'='", "'|'", "'&'", "'^'", "LOR", "LAND", "CONCAT", "'!'", "'~'", "'['",
  "']'", "'.'", "EDGE", "'('", "')'", "'{'", "'}'", "','", "';'",
  "$accept", "program", "unit", "$@1", "args_list", "arg", "trigger",
  "$@2", "trg_args", "condition", "lref", "decl_wire", "decl_reg", "decl",
  "lvalue", "rvalue", "decl_const", "decl_unit", "$@3",
  "unit_assign_in_stmt", "unit_assign_out_stmt", "switch_cond",
  "switch_case", "stmt", "blk_stmt", "$@4", "if_cond", "blk_stmt_list",
  "stmt_list", "stmt_list_ne", "cases_list", "unit_assign_in_stmt_list",
  "unit_assign_out_stmt_list", YY_NULLPTR
    };
    return yy_sname[yysymbol];
  }



  // parser::context.
  parser::context::context (const parser& yyparser, const symbol_type& yyla)
    : yyparser_ (yyparser)
    , yyla_ (yyla)
  {}

  int
  parser::context::expected_tokens (symbol_kind_type yyarg[], int yyargn) const
  {
    // Actual number of expected tokens
    int yycount = 0;

#if YY_HDLDEBUG
    // Execute LAC once. We don't care if it is successful, we
    // only do it for the sake of debugging output.
    if (!yyparser_.yy_lac_established_)
      yyparser_.yy_lac_check_ (yyla_.kind ());
#endif

    for (int yyx = 0; yyx < YYNTOKENS; ++yyx)
      {
        symbol_kind_type yysym = YY_CAST (symbol_kind_type, yyx);
        if (yysym != symbol_kind::S_YYerror
            && yysym != symbol_kind::S_YYUNDEF
            && yyparser_.yy_lac_check_ (yysym))
          {
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = yysym;
          }
      }
    if (yyarg && yycount == 0 && 0 < yyargn)
      yyarg[0] = symbol_kind::S_YYEMPTY;
    return yycount;
  }




  bool
  parser::yy_lac_check_ (symbol_kind_type yytoken) const
  {
    // Logically, the yylac_stack's lifetime is confined to this function.
    // Clear it, to get rid of potential left-overs from previous call.
    yylac_stack_.clear ();
    // Reduce until we encounter a shift and thereby accept the token.
#if YY_HDLDEBUG
    YYCDEBUG << "LAC: checking lookahead " << symbol_name (yytoken) << ':';
#endif
    std::ptrdiff_t lac_top = 0;
    while (true)
      {
        state_type top_state = (yylac_stack_.empty ()
                                ? yystack_[lac_top].state
                                : yylac_stack_.back ());
        int yyrule = yypact_[+top_state];
        if (yy_pact_value_is_default_ (yyrule)
            || (yyrule += yytoken) < 0 || yylast_ < yyrule
            || yycheck_[yyrule] != yytoken)
          {
            // Use the default action.
            yyrule = yydefact_[+top_state];
            if (yyrule == 0)
              {
                YYCDEBUG << " Err\n";
                return false;
              }
          }
        else
          {
            // Use the action from yytable.
            yyrule = yytable_[yyrule];
            if (yy_table_value_is_error_ (yyrule))
              {
                YYCDEBUG << " Err\n";
                return false;
              }
            if (0 < yyrule)
              {
                YYCDEBUG << " S" << yyrule << '\n';
                return true;
              }
            yyrule = -yyrule;
          }
        // By now we know we have to simulate a reduce.
        YYCDEBUG << " R" << yyrule - 1;
        // Pop the corresponding number of values from the stack.
        {
          std::ptrdiff_t yylen = yyr2_[yyrule];
          // First pop from the LAC stack as many tokens as possible.
          std::ptrdiff_t lac_size = std::ptrdiff_t (yylac_stack_.size ());
          if (yylen < lac_size)
            {
              yylac_stack_.resize (std::size_t (lac_size - yylen));
              yylen = 0;
            }
          else if (lac_size)
            {
              yylac_stack_.clear ();
              yylen -= lac_size;
            }
          // Only afterwards look at the main stack.
          // We simulate popping elements by incrementing lac_top.
          lac_top += yylen;
        }
        // Keep top_state in sync with the updated stack.
        top_state = (yylac_stack_.empty ()
                     ? yystack_[lac_top].state
                     : yylac_stack_.back ());
        // Push the resulting state of the reduction.
        state_type state = yy_lr_goto_state_ (top_state, yyr1_[yyrule]);
        YYCDEBUG << " G" << int (state);
        yylac_stack_.push_back (state);
      }
  }

  // Establish the initial context if no initial context currently exists.
  bool
  parser::yy_lac_establish_ (symbol_kind_type yytoken)
  {
    /* Establish the initial context for the current lookahead if no initial
       context is currently established.

       We define a context as a snapshot of the parser stacks.  We define
       the initial context for a lookahead as the context in which the
       parser initially examines that lookahead in order to select a
       syntactic action.  Thus, if the lookahead eventually proves
       syntactically unacceptable (possibly in a later context reached via a
       series of reductions), the initial context can be used to determine
       the exact set of tokens that would be syntactically acceptable in the
       lookahead's place.  Moreover, it is the context after which any
       further semantic actions would be erroneous because they would be
       determined by a syntactically unacceptable token.

       yy_lac_establish_ should be invoked when a reduction is about to be
       performed in an inconsistent state (which, for the purposes of LAC,
       includes consistent states that don't know they're consistent because
       their default reductions have been disabled).

       For parse.lac=full, the implementation of yy_lac_establish_ is as
       follows.  If no initial context is currently established for the
       current lookahead, then check if that lookahead can eventually be
       shifted if syntactic actions continue from the current context.  */
    if (yy_lac_established_)
      return true;
    else
      {
#if YY_HDLDEBUG
        YYCDEBUG << "LAC: initial context established for "
                 << symbol_name (yytoken) << '\n';
#endif
        yy_lac_established_ = true;
        return yy_lac_check_ (yytoken);
      }
  }

  // Discard any previous initial lookahead context.
  void
  parser::yy_lac_discard_ (const char* event)
  {
   /* Discard any previous initial lookahead context because of Event,
      which may be a lookahead change or an invalidation of the currently
      established initial context for the current lookahead.

      The most common example of a lookahead change is a shift.  An example
      of both cases is syntax error recovery.  That is, a syntax error
      occurs when the lookahead is syntactically erroneous for the
      currently established initial context, so error recovery manipulates
      the parser stacks to try to find a new initial context in which the
      current lookahead is syntactically acceptable.  If it fails to find
      such a context, it discards the lookahead.  */
    if (yy_lac_established_)
      {
        YYCDEBUG << "LAC: initial context discarded due to "
                 << event << '\n';
        yy_lac_established_ = false;
      }
  }


  int
  parser::yy_syntax_error_arguments_ (const context& yyctx,
                                                 symbol_kind_type yyarg[], int yyargn) const
  {
    /* There are many possibilities here to consider:
       - If this state is a consistent state with a default action, then
         the only way this function was invoked is if the default action
         is an error action.  In that case, don't check for expected
         tokens because there are none.
       - The only way there can be no lookahead present (in yyla) is
         if this state is a consistent state with a default action.
         Thus, detecting the absence of a lookahead is sufficient to
         determine that there is no unexpected or expected token to
         report.  In that case, just report a simple "syntax error".
       - Don't assume there isn't a lookahead just because this state is
         a consistent state with a default action.  There might have
         been a previous inconsistent state, consistent state with a
         non-default action, or user semantic action that manipulated
         yyla.  (However, yyla is currently not documented for users.)
         In the first two cases, it might appear that the current syntax
         error should have been detected in the previous state when
         yy_lac_check was invoked.  However, at that time, there might
         have been a different syntax error that discarded a different
         initial context during error recovery, leaving behind the
         current lookahead.
    */

    if (!yyctx.lookahead ().empty ())
      {
        if (yyarg)
          yyarg[0] = yyctx.token ();
        int yyn = yyctx.expected_tokens (yyarg ? yyarg + 1 : yyarg, yyargn - 1);
        return yyn + 1;
      }
    return 0;
  }

  // Generate an error message.
  std::string
  parser::yysyntax_error_ (const context& yyctx) const
  {
    // Its maximum.
    enum { YYARGS_MAX = 5 };
    // Arguments of yyformat.
    symbol_kind_type yyarg[YYARGS_MAX];
    int yycount = yy_syntax_error_arguments_ (yyctx, yyarg, YYARGS_MAX);

    char const* yyformat = YY_NULLPTR;
    switch (yycount)
      {
#define YYCASE_(N, S)                         \
        case N:                               \
          yyformat = S;                       \
        break
      default: // Avoid compiler warnings.
        YYCASE_ (0, YY_("syntax error"));
        YYCASE_ (1, YY_("syntax error, unexpected %s"));
        YYCASE_ (2, YY_("syntax error, unexpected %s, expecting %s"));
        YYCASE_ (3, YY_("syntax error, unexpected %s, expecting %s or %s"));
        YYCASE_ (4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
        YYCASE_ (5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
      }

    std::string yyres;
    // Argument number.
    std::ptrdiff_t yyi = 0;
    for (char const* yyp = yyformat; *yyp; ++yyp)
      if (yyp[0] == '%' && yyp[1] == 's' && yyi < yycount)
        {
          yyres += symbol_name (yyarg[yyi++]);
          ++yyp;
        }
      else
        yyres += *yyp;
    return yyres;
  }


  const short parser::yypact_ninf_ = -133;

  const signed char parser::yytable_ninf_ = -1;

  const short
  parser::yypact_[] =
  {
    -133,    71,  -133,     0,  -133,  -133,   -26,    34,    12,    92,
      46,  -133,    -1,  -133,    38,  -133,  -133,    52,    34,  -133,
      80,   114,     3,  -133,    76,   111,   120,   110,   134,     5,
    -133,  -133,   101,  -133,  -133,   -11,   172,   144,   159,     3,
     164,  -133,   196,   202,   176,    64,   185,  -133,    66,   205,
     210,   209,  -133,    16,  -133,  -133,  -133,  -133,   182,   183,
    -133,    16,    16,    65,  -133,   213,  -133,    45,  -133,   186,
    -133,  -133,   184,    16,    16,    16,    35,   180,   218,   219,
     189,   141,   141,  -133,    64,  -133,   220,  -133,  -133,    16,
     115,   115,    88,    16,    16,    16,    16,    16,    16,    16,
     221,   224,  -133,   143,  -133,  -133,   225,  -133,    81,   191,
    -133,   197,   102,  -133,   130,   162,   170,   170,   177,   115,
     115,    47,  -133,   168,   203,   190,   -13,   211,   194,   189,
    -133,  -133,  -133,    16,   228,  -133,   214,   215,    16,  -133,
    -133,   198,    16,   204,  -133,     4,   152,   207,    16,    16,
     141,  -133,   141,   234,  -133,   153,   206,  -133,  -133,    50,
    -133,    20,  -133,   141,   141,   208,  -133,   204,    16,  -133,
      16,   226,    16,  -133,   116,    15,    67,    20,   141,  -133,
    -133,  -133,  -133
  };

  const signed char
  parser::yydefact_[] =
  {
       2,     0,     1,     0,     3,     4,     0,     0,     0,     0,
       0,     6,     0,     8,     0,    10,     9,     0,     0,    22,
       0,     0,    70,     7,     0,     0,    17,     0,     0,     0,
      56,    61,    29,    26,    27,    30,     0,     0,     0,    73,
       0,    71,     0,     0,    28,     0,     0,    17,     0,     0,
       0,     0,    57,     0,    58,    59,    72,     5,     0,     0,
      48,     0,     0,     0,    13,     0,    18,     0,    21,     0,
      31,    32,     0,     0,     0,     0,     0,     0,     0,     0,
      76,    15,    16,    11,     0,    47,     0,    20,    25,     0,
      37,    38,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    60,     0,    23,    24,     0,    77,     0,     0,
      14,     0,     0,    33,     0,    42,    43,    44,    40,    41,
      39,     0,    36,     0,     0,     0,     0,     0,     0,     0,
      69,    19,    52,     0,     0,    35,     0,     0,     0,    74,
      46,     0,     0,    79,    78,     0,    45,     0,     0,     0,
      55,    75,    50,     0,    80,     0,     0,    65,    12,     0,
      68,     0,    34,    54,    53,     0,    49,     0,     0,    69,
       0,    64,     0,    81,     0,     0,     0,     0,    51,    67,
      66,    62,    63
  };

  const short
  parser::yypgoto_[] =
  {
    -133,  -133,  -133,  -133,  -133,   223,  -133,  -133,  -133,   160,
      26,   174,   236,  -133,  -133,   -61,  -133,  -133,  -133,   118,
      82,  -133,   122,  -133,  -132,  -133,  -133,    83,  -133,   212,
    -133,  -133,  -133
  };

  const unsigned char
  parser::yydefgoto_[] =
  {
       0,     1,     4,     6,    10,    11,    31,   109,    63,    64,
     159,    33,    34,    35,    36,    76,    37,    38,    80,   107,
     154,    77,   125,    39,   160,   169,   161,   145,    40,    41,
     126,   108,   155
  };

  const short
  parser::yytable_[] =
  {
      81,    82,    19,     5,   123,   124,    26,    47,    47,    27,
       7,   156,    90,    91,    92,    12,    28,    14,    47,    70,
      71,    51,   156,    47,    12,    72,   140,   156,   112,   171,
      52,    20,   114,   115,   116,   117,   118,   119,   120,    29,
      29,    29,   157,   158,    30,   182,    73,    74,    32,     8,
       9,    29,    75,   157,   180,    48,    29,    93,   157,    94,
      95,    96,    97,    98,    99,    32,    86,   100,   134,   101,
      21,     2,   146,   170,    61,    62,   102,   150,    87,     3,
     135,   152,    49,    17,    50,    24,    18,   163,   164,    93,
      22,    94,    95,    96,    97,    98,    99,    42,    49,   100,
      50,   101,    83,    66,    12,    84,    14,   174,   181,   176,
      93,   178,    94,    95,    96,    97,    98,    99,   128,    25,
     100,   129,   101,    44,    93,   113,    94,    95,    96,    97,
      98,    99,    43,    49,   100,    50,   101,    46,    93,   132,
      94,    95,    96,    97,    98,    99,    45,   100,   100,   101,
     101,   133,    93,   179,    94,    95,    96,    97,    98,    99,
     123,   124,   100,    93,   101,    94,    95,    96,    97,    98,
      99,   136,   137,   100,    -1,   101,    94,    95,    96,    97,
      98,    99,    13,    15,   100,    54,   101,    95,    96,    97,
      98,    99,   166,   167,   100,    53,   101,    97,    98,    99,
      55,    58,   100,    57,   101,    98,    99,    59,    65,   100,
      67,   101,    60,    68,    69,    78,    79,    85,   103,    88,
      89,   104,   105,   106,   138,   111,   121,   122,   127,   130,
     131,   139,   143,   147,   142,   148,   149,   165,   153,   151,
     162,    23,   168,   172,   110,    16,   177,   144,   141,   173,
       0,    56,   175
  };

  const short
  parser::yycheck_[] =
  {
      61,    62,     3,     3,    17,    18,     3,     3,     3,     6,
      36,     7,    73,    74,    75,    12,    13,    14,     3,     3,
       4,    32,     7,     3,    12,     9,    39,     7,    89,   161,
      41,    32,    93,    94,    95,    96,    97,    98,    99,    36,
      36,    36,    38,    39,    41,   177,    30,    31,    22,    15,
      16,    36,    36,    38,    39,    29,    36,    22,    38,    24,
      25,    26,    27,    28,    29,    39,    21,    32,    21,    34,
      32,     0,   133,    23,    10,    11,    41,   138,    33,     8,
      33,   142,    32,    37,    34,     5,    40,   148,   149,    22,
      38,    24,    25,    26,    27,    28,    29,    21,    32,    32,
      34,    34,    37,    37,    12,    40,    14,   168,    41,   170,
      22,   172,    24,    25,    26,    27,    28,    29,    37,     5,
      32,    40,    34,     3,    22,    37,    24,    25,    26,    27,
      28,    29,    21,    32,    32,    34,    34,     3,    22,    37,
      24,    25,    26,    27,    28,    29,    36,    32,    32,    34,
      34,    21,    22,    37,    24,    25,    26,    27,    28,    29,
      17,    18,    32,    22,    34,    24,    25,    26,    27,    28,
      29,     3,     4,    32,    22,    34,    24,    25,    26,    27,
      28,    29,     8,     9,    32,    41,    34,    25,    26,    27,
      28,    29,    39,    40,    32,    23,    34,    27,    28,    29,
      41,     5,    32,    39,    34,    28,    29,     5,    23,    32,
       5,    34,    36,     3,     5,    33,    33,     4,    38,    33,
      36,     3,     3,    34,    21,     5,     5,     3,     3,    38,
      33,    41,    38,     5,    23,    21,    21,     3,    34,    41,
      33,    18,    36,    35,    84,     9,    20,   129,   126,   167,
      -1,    39,   169
  };

  const signed char
  parser::yystos_[] =
  {
       0,    43,     0,     8,    44,     3,    45,    36,    15,    16,
      46,    47,    12,    53,    14,    53,    54,    37,    40,     3,
      32,    32,    38,    47,     5,     5,     3,     6,    13,    36,
      41,    48,    52,    53,    54,    55,    56,    58,    59,    65,
      70,    71,    21,    21,     3,    36,     3,     3,    52,    32,
      34,    32,    41,    23,    41,    41,    71,    39,     5,     5,
      36,    10,    11,    50,    51,    23,    37,     5,     3,     5,
       3,     4,     9,    30,    31,    36,    57,    63,    33,    33,
      60,    57,    57,    37,    40,     4,    21,    33,    33,    36,
      57,    57,    57,    22,    24,    25,    26,    27,    28,    29,
      32,    34,    41,    38,     3,     3,    34,    61,    73,    49,
      51,     5,    57,    37,    57,    57,    57,    57,    57,    57,
      57,     5,     3,    17,    18,    64,    72,     3,    37,    40,
      38,    33,    37,    21,    21,    33,     3,     4,    21,    41,
      39,    64,    23,    38,    61,    69,    57,     5,    21,    21,
      57,    41,    57,    34,    62,    74,     7,    38,    39,    52,
      66,    68,    33,    57,    57,     3,    39,    40,    36,    67,
      23,    66,    35,    62,    57,    69,    57,    20,    57,    37,
      39,    41,    66
  };

  const signed char
  parser::yyr1_[] =
  {
       0,    42,    43,    43,    45,    44,    46,    46,    47,    47,
      47,    49,    48,    50,    50,    51,    51,    52,    52,    52,
      52,    52,    53,    53,    54,    55,    55,    55,    55,    56,
      56,    57,    57,    57,    57,    57,    57,    57,    57,    57,
      57,    57,    57,    57,    57,    57,    57,    58,    60,    59,
      61,    62,    63,    64,    64,    64,    65,    65,    65,    65,
      65,    65,    66,    66,    66,    67,    66,    68,    69,    69,
      70,    70,    71,    71,    72,    72,    73,    73,    73,    74,
      74,    74
  };

  const signed char
  parser::yyr2_[] =
  {
       0,     2,     0,     2,     0,     9,     1,     3,     2,     2,
       2,     0,     8,     1,     3,     2,     2,     1,     3,     6,
       4,     3,     2,     7,     7,     4,     1,     1,     2,     1,
       1,     1,     1,     3,     6,     4,     3,     2,     2,     3,
       3,     3,     3,     3,     3,     5,     4,     4,     0,     9,
       4,     4,     4,     4,     4,     3,     1,     2,     2,     2,
       4,     1,     4,     4,     2,     0,     4,     4,     2,     0,
       0,     1,     2,     1,     2,     3,     0,     1,     3,     0,
       1,     3
  };




#if YY_HDLDEBUG
  const unsigned char
  parser::yyrline_[] =
  {
       0,    68,    68,    69,    72,    72,    76,    77,    80,    81,
      82,    85,    85,    88,    89,    92,    93,    96,    97,    98,
      99,   100,   103,   104,   107,   110,   111,   112,   113,   116,
     117,   120,   121,   122,   123,   124,   125,   126,   127,   128,
     129,   130,   131,   132,   133,   134,   135,   138,   141,   141,
     145,   148,   152,   155,   156,   157,   160,   161,   162,   163,
     164,   165,   168,   169,   170,   171,   171,   174,   177,   178,
     181,   182,   185,   186,   189,   190,   193,   194,   195,   198,
     199,   200
  };

  void
  parser::yy_stack_print_ () const
  {
    *yycdebug_ << "Stack now";
    for (stack_type::const_iterator
           i = yystack_.begin (),
           i_end = yystack_.end ();
         i != i_end; ++i)
      *yycdebug_ << ' ' << int (i->state);
    *yycdebug_ << '\n';
  }

  void
  parser::yy_reduce_print_ (int yyrule) const
  {
    int yylno = yyrline_[yyrule];
    int yynrhs = yyr2_[yyrule];
    // Print the symbols being reduced, and their result.
    *yycdebug_ << "Reducing stack by rule " << yyrule - 1
               << " (line " << yylno << "):\n";
    // The symbols being reduced.
    for (int yyi = 0; yyi < yynrhs; yyi++)
      YY_SYMBOL_PRINT ("   $" << yyi + 1 << " =",
                       yystack_[(yynrhs) - (yyi + 1)]);
  }
#endif // YY_HDLDEBUG


} // yy_hdl
#line 1831 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/gen/parser/r04hdl/r04hdl_parser.cpp"

#line 202 "/home/roma004/Documents/Projects/labs/4_sem/ta/lab3/parser/r04HDL/r04hdl.y"


std::ostream &operator<<(
    std::ostream &out, const r04HDL::frontend::engine::ID &id
) {
    for (unsigned i = 0; i < id.size(); ++i) {
        if (id[i].is_index()) out << '[' << id[i].as_index() << ']';
        else out << '.' << id[i].as_attribute();
    }
    return out;
}
