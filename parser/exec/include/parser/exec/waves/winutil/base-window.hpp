#pragma once
#include <string_view>
#include <vector>

namespace r04HDL::executor::waves {

struct WindowPos {
    unsigned row;
    unsigned col;
};

struct WindowDesc {
    unsigned width;
    unsigned height;
};

class BaseWindow {
  public:
    BaseWindow(unsigned width, unsigned height);

    const WindowDesc &info() const noexcept;
    void clear();
    void resize(signed w_ext, signed h_ext);
    void read_reset() noexcept;
    void write(std::string_view);
    std::string_view getline() noexcept;

  private:
    void update_line(std::string_view);
    void insert_color(std::string_view);
    void newline();

    std::vector<std::string> _lines;
    WindowDesc _desc;
    unsigned _getline_pos = 0;
    unsigned _wrline_pos = 0; // текущая строка записи
    unsigned _wrchar_pos = 0; // текущая позиция записи (без учёта цветов)
};

}; // namespace r04HDL::executor::waves

