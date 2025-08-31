#pragma once
#include "parser/exec/waves/winutil/base-window.hpp"
#include <concepts>
#include <memory>
#include <ostream>
#include <stdexcept>
#include <vector>

namespace r04HDL::executor::waves {

// TODO: more soft way to describe colors
#define COLOR_BLACK  "\e[30m"
#define COLOR_RED    "\e[31m"
#define COLOR_GREEN  "\e[32m"
#define COLOR_YELLOW "\e[33m"
#define COLOR_BLUE   "\e[34m"
#define COLOR_PURPLE "\e[35m"
#define COLOR_CYAN   "\e[36m"
#define COLOR_WHITE  "\e[37m"

#define BGCOLOR_BLACK  "\e[40m"
#define BGCOLOR_RED    "\e[41m"
#define BGCOLOR_GREEN  "\e[42m"
#define BGCOLOR_YELLOW "\e[43m"
#define BGCOLOR_BLUE   "\e[44m"
#define BGCOLOR_PURPLE "\e[45m"
#define BGCOLOR_CYAN   "\e[46m"
#define BGCOLOR_WHITE  "\e[47m"

#define NO_COLOR "\e[0m"

class Window;
class WindowsRow;
class WindowsColumn;

class WindowInterface {
  public:
    virtual ~WindowInterface() = default;

    // очистить данные в окне
    virtual void clear() = 0;

    // вывести строку в поток
    virtual void output_line(std::ostream &out) = 0;

    // обнулить буффер выведения в поток
    virtual void reset() noexcept = 0;

    // получить информацию об окне
    virtual const WindowDesc &info() const noexcept = 0;

    virtual WindowInterface &get_child(unsigned) = 0;

    virtual void resize_child(unsigned child_id, unsigned new_size) = 0;

    virtual void resize(signed w_ext, signed h_ext) = 0;
};

class Window : public WindowInterface {
  public:
    Window(unsigned width, unsigned height) : _win(width, height) {}

    void clear() override;
    void reset() noexcept override;
    void output_line(std::ostream &out) override;
    const WindowDesc &info() const noexcept override;
    WindowInterface &get_child(unsigned) override;
    void resize_child(unsigned child_id, unsigned new_size) override;
    void resize(signed w_ext, signed h_ext) override;

    void write(std::string_view);

  private:
    BaseWindow _win;
};

class WindowsColumn : public WindowInterface {
  public:
    WindowsColumn(unsigned width, unsigned height) :
        _desc(width, height), _rows_left(height) {}

    void clear() override;
    void reset() noexcept override;
    void output_line(std::ostream &out) override;
    const WindowDesc &info() const noexcept override;
    WindowInterface &get_child(unsigned) override;
    void resize_child(unsigned child_id, unsigned new_size) override;
    void resize(signed w_ext, signed h_ext) override;

    template <typename _Win>
        requires(std::derived_from<_Win, WindowInterface>)
    _Win &make_window(unsigned height);

  private:
    std::vector<std::unique_ptr<WindowInterface>> _rows;
    WindowDesc _desc;
    unsigned _rows_left;
    unsigned _out_lineno = 0;
};

class WindowsRow : public WindowInterface {
  public:
    WindowsRow(unsigned width, unsigned height) :
        _desc(width, height), _cols_left(width) {}

    void clear() override;
    void reset() noexcept override;
    void output_line(std::ostream &out) override;
    const WindowDesc &info() const noexcept override;
    WindowInterface &get_child(unsigned) override;
    void resize_child(unsigned child_id, unsigned new_size) override;
    void resize(signed w_ext, signed h_ext) override;

    template <typename _Win>
        requires(std::derived_from<_Win, WindowInterface>)
    _Win &make_window(unsigned height);

  private:
    std::vector<std::unique_ptr<WindowInterface>> _cols;
    WindowDesc _desc;
    unsigned _cols_left;
};

#define WINDOW_MAX_SIZE (-1)

class MainWindow : public WindowInterface {
  public:
    MainWindow(unsigned width, unsigned height);

    void clear() override;
    void reset() noexcept override;
    void output_line(std::ostream &out) override;
    const WindowDesc &info() const noexcept override;
    WindowInterface &get_child(unsigned) override;
    void resize_child(unsigned child_id, unsigned new_size) override;
    void resize(signed w_ext, signed h_ext) override;

    void redraw(std::ostream &out);

    template <typename _Win>
        requires(std::derived_from<_Win, WindowInterface>)
    _Win &make_window();

    static unsigned max_width() noexcept;
    static unsigned max_height() noexcept;

  private:
    std::unique_ptr<WindowInterface> _main;
    WindowDesc _desc;
};

template <typename _Win>
    requires(std::derived_from<_Win, WindowInterface>)
_Win &WindowsRow::make_window(unsigned width) {
    if (_cols_left == 0) throw std::runtime_error("Space for windows ran out!");
    if (_cols_left < width) {
        width = _cols_left;
        _cols_left = 0;
    } else _cols_left -= width + 1;
    auto res_ptr = std::make_unique<_Win>(width, _desc.height);
    auto &res = *res_ptr;
    _cols.emplace_back(std::move(res_ptr));
    return res;
}

template <typename _Win>
    requires(std::derived_from<_Win, WindowInterface>)
_Win &WindowsColumn::make_window(unsigned height) {
    if (_rows_left == 0) throw std::runtime_error("Space for windows ran out!");
    if (_rows_left < height) {
        height = _rows_left;
        _rows_left = 0;
    } else _rows_left -= height + 1;
    auto res_ptr = std::make_unique<_Win>(_desc.width, height);
    auto &res = *res_ptr;
    _rows.emplace_back(std::move(res_ptr));
    return res;
}

template <typename _Win>
    requires(std::derived_from<_Win, WindowInterface>)
_Win &MainWindow::make_window() {
    if (_main != nullptr)
        throw std::runtime_error("Only one window could be cateated into main");
    auto res_ptr = std::make_unique<_Win>(_desc.width, _desc.height);
    auto &res = *res_ptr;
    _main = std::move(res_ptr);
    return res;
}

}; // namespace r04HDL::executor::waves
