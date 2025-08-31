#include <fstream>
#include "parser/r04hdl/parser.hpp"

std::vector<std::string> source_lines;

void yy_hdl::parser::error(const location_type &loc, const std::string &msg) {
    std::cerr << "\033[1m";
    std::cerr << *loc.begin.filename << ":" << loc.begin.line << ":"
              << loc.begin.column << ": ";
    std::cerr << "\033[1;31merror: \033[0m" << msg << "\n";

    // Вывод контекста строки
    if (loc.begin.line <= source_lines.size()) {
        const auto &line = source_lines[loc.begin.line - 1];
        std::cerr << "  " << loc.begin.line << " | " << line << "\n";
        std::cerr << "      ";

        // Подсветка места ошибки
        for (int i = 1; i < loc.begin.column; ++i) { std::cerr << " "; }
        std::cerr << "\033[1;31m^";

        // Подчеркивание всего токена
        if (loc.begin.line == loc.end.line) {
            for (int i = loc.begin.column; i < loc.end.column; ++i) {
                std::cerr << "~";
            }
        }
        std::cerr << "\033[0m\n";
    }
}

void load_source(const std::string& filename) {
    std::ifstream file(filename);
    std::string line;
    while (std::getline(file, line)) {
        source_lines.push_back(line);
    }
}

namespace r04HDL::parser {

Parser::Parser() : reg() {}

bool Parser::parse(const std::string &f) {
    filename = f;
    load_source(filename);
    location.initialize(&filename);
    scan_begin();
    yy_hdl::parser parse_cls(*this);
    bool res = !parse_cls();
    scan_end();
    return res;
}

void scan_begin();
void scan_end();

}; // namespace r04HDL::parser
