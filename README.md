# R04HDL

R04HDL is a very simple HDL language with Verilog-like syntax, implemented
with C++ and Bison. This project is the exmple of how such languages may be
implemented. There is no claims to be better, or even as good as verilog in
cases of hardware development. The aim of the poject is just to implement
HDL language and to learn how languare parsers like Bison works.

## Build & Run

To build the project you need `bison` and `flex` to be installed. Also you need
the compiler with support of `c++23` is required.

To build the project:
```
make build
```

now you can se `./build/hdlexec` file. It is the language interpreter.

## Examples

language examples could be found in `./examples` directory.

## Language Docs

comming soon...
