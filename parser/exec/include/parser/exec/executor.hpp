#pragma once

#include "backend/engine/value.hpp"
#include "frontend/engine/id.hpp"
#include "frontend/engine/units-registry.hpp"
#include "frontend/unit.hpp"
#include "parser/exec/waves/waves-view.hpp"
#include <string_view>

namespace r04HDL::executor {

namespace engine = frontend::engine;

class Executor {
  public:
    using object_id = frontend::Unit::object_id;
    class Signal;

    Executor(engine::UnitsRegistry &);

    void set_unit(std::string &&unit_name);
    const std::string &unit_name() const noexcept;
    Signal get_signal(std::string_view) const;
    Signal get_input_signal(std::string_view) const;
    void step(unsigned steps = 1);

    void watch(const Signal &);
    void unwatch(const Signal &);
    void hide(const Signal &);
    void unhide(const Signal &);

    const object_id &real_signal(backend::engine::Value val) const;

    waves::WavesView wform;

    frontend::Unit::object_id _sig_gclk;
  private:
    frontend::Unit _unit;
    frontend::Unit::name_id _base;
    frontend::Unit::array_id _tmps;
    engine::UnitsRegistry &_reg;

    frontend::Unit::object_id _sig_z;
    frontend::Unit::object_id _sig_x;
    frontend::Unit::object_id _sig_1;
    frontend::Unit::object_id _sig_0;

    std::string _unit_name = "";
};

class Executor::Signal {
  public:
    Signal() = default;
    const engine::ID &get_id() const noexcept;
    std::string get_value() const;

    void push(unsigned);
    void push(std::string &&);
    void assign(std::string_view literal);
    void assign(frontend::Unit::object_id &);
    void slice(unsigned high, unsigned low);

    void watch(waves::WavesView &wform) const;
    void unwatch(waves::WavesView &wform) const;
    void hide(waves::WavesView &wform) const;
    void unhide(waves::WavesView &wform) const;

  private:
    Signal(const Executor &exec, std::string_view, frontend::Unit::name_id &);

    engine::ID _id;
    frontend::Unit::name_id *_sig_id;
    std::pair<unsigned, unsigned> _slice;
    const Executor *_exec;

    std::ranges::iota_view<unsigned, unsigned> index_range() const;

    friend class Executor;
};

}; // namespace r04HDL::executor
