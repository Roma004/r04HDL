#include "parser/exec/exceptions.hpp"
#include "parser/exec/parser.hpp"
#include "parser/r04hdl/parser.hpp"
#include <iostream>

int main(int argc, char **argv) {
    using namespace r04HDL;
    if (argc < 2) {
        std::cerr << "USAGE: " << argv[0] << " <hdl-file>.sv" << std::endl;
        return 1;
    }

    parser::Parser hdl_parser;

    if (!hdl_parser.parse(argv[1])) return 1;

    executor::Parser exec_parser(hdl_parser.reg);

    while (!exec_parser.quit()) {
        try {
            exec_parser.parse();
        } catch (const executor::exceptions::ExecutorError &e) {
            std::cerr << e.what() << std::endl;
        }
    }

    std::cout << "Exit!" << std::endl;
}
