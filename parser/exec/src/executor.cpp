#include "parser/exec/executor.hpp"
#include "backend/objects/const-value.hpp"
#include "backend/objects/wire.hpp"
#include "frontend/ast/const.hpp"
#include "frontend/ast/unit-instance.hpp"
#include "frontend/engine/id.hpp"
#include "frontend/engine/unit-schema.hpp"
#include "frontend/exceptions.hpp"
#include "frontend/unit.hpp"
#include "parser/exec/exceptions.hpp"
#include "parser/exec/waves/waves-view.hpp"
#include <iostream>
#include <ostream>
#include <ranges>
#include <string>
#include <sys/types.h>

namespace r04HDL::executor {

namespace ast = frontend::ast;
using name_id = frontend::Unit::name_id;

const Executor::object_id &Executor::real_signal(backend::engine::Value val
) const {
    switch ((char)val) {
    case '0': return _sig_0;
    case '1': return _sig_1;
    case 'z': return _sig_z;
    default: return _sig_x;
    }
}

Executor::Executor(engine::UnitsRegistry &reg) :
    _reg(reg), _unit(wform.warnings_stream) {}

void Executor::watch(const Signal &sig) { sig.watch(wform); }
void Executor::unwatch(const Signal &sig) { sig.unwatch(wform); }
void Executor::hide(const Signal &sig) { sig.hide(wform); }
void Executor::unhide(const Signal &sig) { sig.unhide(wform); }

void Executor::set_unit(std::string &&name) {
    if (_unit_name != "") throw exceptions::UnitAlreadySelected();
    if (!_reg.schemas().contains(name)) throw exceptions::UnknownUnit(name);
    _unit_name = std::move(name);
    const engine::UnitSchema &main_schema = _reg.get_schema(_unit_name);
    ast::UnitInstance main_obj(main_schema);
    _base = main_obj.make_self(_unit);

    wform.set_unit_name(_unit_name);
    for (auto &key : std::views::keys(main_schema.names())) {
        if (_base[key].is_object() && main_schema.is_input(key))
            wform.add_watchpoint(key, _base[key].obj());
    }
    wform.redraw();

    _sig_0 = _unit.make_object<backend::objects::ConstValue>('0');
    _sig_1 = _unit.make_object<backend::objects::ConstValue>('1');
    _sig_x = _unit.make_object<backend::objects::ConstValue>('x');
    _sig_z = _unit.make_object<backend::objects::ConstValue>('z');
    _sig_gclk = _unit.make_object<backend::objects::Wire>();
    _sig_gclk.assign(_sig_0);
}

void Executor::step(unsigned steps) {
    for (unsigned i : std::views::iota(0u, steps)) {
        _base.dict().top_blk().get().execute();
        _unit.sync();
        wform.step();
        _sig_gclk.assign(real_signal(!_sig_gclk.get_value()));
    }
    wform.redraw();
    wform.output_warnings();
}

const std::string &Executor::unit_name() const noexcept { return _unit_name; }

Executor::Signal Executor::get_signal(std::string_view name) const {
    if (!_base.has_attr(name))
        throw exceptions::UnknownSignal(std::string(name));
    return Signal(*this, name, const_cast<name_id &>(_base[name]));
}

Executor::Signal Executor::get_input_signal(std::string_view name) const {
    if (!_base.has_attr(name))
        throw exceptions::UnknownSignal(std::string(name));
    if (!_reg.get_schema(_unit_name).is_input(name))
        throw exceptions::IncorrectAssignment();
    return Signal(*this, name, const_cast<name_id &>(_base[name]));
}

Executor::Signal::Signal(
    const Executor &exec, std::string_view name, name_id &base
) : _id(name), _sig_id(&base), _exec(&exec) {}

const engine::ID &Executor::Signal::get_id() const noexcept { return _id; }

std::string Executor::Signal::get_value() const {
    if (_sig_id->is_object())
        return std::string(1, (char)_sig_id->obj().get_value());
    else if (_sig_id->is_array()) {
        if (!_sig_id->arr().begin()->is_object())
            throw exceptions::NotPrintableSignal();
        return std::to_string(_sig_id->arr().size()) + "b'"
             + (_sig_id->arr()
                | std::views::transform([](const name_id &arg) -> char {
                      return (char)arg.obj().get_value();
                  })
                | std::views::reverse | std::ranges::to<std::string>());
    }
    throw exceptions::NotPrintableSignal();
}

void Executor::Signal::slice(unsigned high, unsigned low) {
    if (!_sig_id->is_array())
        throw exceptions::ExecutorError("Object is not sliceable");
    if (!_sig_id->arr().valid_index(high))
        throw exceptions::ExecutorError("Invalid slice high index");
    if (!_sig_id->arr().valid_index(low))
        throw exceptions::ExecutorError("Invalid slice low index");
    _slice = {high, low};
}

void Executor::Signal::watch(waves::WavesView &wform) const {
    if (_sig_id->is_object()) {
        wform.add_watchpoint(_id.as_string(), _sig_id->obj());
    } else if (_sig_id->is_array()) {
        if (!_sig_id->arr().begin()->is_object())
            throw exceptions::NotWatchableSignal();
        std::string name = _id.as_string();
        for (int idx : index_range()) {
            auto &id = _sig_id->arr()[idx];
            wform.add_watchpoint(
                name + "[" + std::to_string(idx) + "]", id.obj()
            );
        }
    } else throw exceptions::NotWatchableSignal();
}

void Executor::Signal::unwatch(waves::WavesView &wform) const {
    if (_sig_id->is_object()) {
        wform.remove_watchpoint(_id.as_string());
    } else if (_sig_id->is_array()) {
        if (!_sig_id->arr().begin()->is_object())
            throw exceptions::NotWatchableSignal();
        std::string name = _id.as_string();
        for (int idx : index_range()) {
            auto &id = _sig_id->arr()[idx];
            wform.remove_watchpoint(name + "[" + std::to_string(idx) + "]");
        }
    } else throw exceptions::NotWatchableSignal();
}

void Executor::Signal::hide(waves::WavesView &wform) const {
    if (_sig_id->is_object()) {
        wform.hide_watchpoint(_id.as_string());
    } else if (_sig_id->is_array()) {
        if (!_sig_id->arr().begin()->is_object())
            throw exceptions::NotWatchableSignal();
        std::string name = _id.as_string();
        for (int idx : index_range()) {
            auto &id = _sig_id->arr()[idx];
            wform.hide_watchpoint(name + "[" + std::to_string(idx) + "]");
        }
    } else throw exceptions::NotWatchableSignal();
}

void Executor::Signal::unhide(waves::WavesView &wform) const {
    if (_sig_id->is_object()) {
        wform.unhide_watchpoint(_id.as_string());
    } else if (_sig_id->is_array()) {
        if (!_sig_id->arr().begin()->is_object())
            throw exceptions::NotWatchableSignal();
        std::string name = _id.as_string();
        for (int idx : index_range()) {
            auto &id = _sig_id->arr()[idx];
            wform.unhide_watchpoint(name + "[" + std::to_string(idx) + "]");
        }
    } else throw exceptions::NotWatchableSignal();
}

std::ranges::iota_view<unsigned, unsigned>
Executor::Signal::index_range() const {
    using std::ranges::iota_view;
    unsigned fir = _slice.first;
    unsigned sec = _slice.second;
    if (fir == 0 && sec == 0) fir = _sig_id->arr().size() - 1;
    if (fir <= sec) return iota_view(fir, sec + 1);
    else return iota_view(sec, fir + 1);
};

void Executor::Signal::push(unsigned idx) {
    if (!_sig_id->has_attr(idx))
        throw exceptions::UnknownSignal(_id.as_string(), std::to_string(idx));
    _sig_id = &(*_sig_id)[idx];
    _id.push(idx);
    _slice = {};
}

void Executor::Signal::push(std::string &&idx) {
    if (!_sig_id->has_attr(idx))
        throw exceptions::UnknownSignal(_id.as_string(), idx);
    _sig_id = &(*_sig_id)[idx];
    _id.push(std::move(idx));
    _slice = {};
}

void Executor::Signal::assign(std::string_view literal) {
    try {
        if (_sig_id->is_dict()) throw exceptions::NotAssignableSignal();
        ast::Const::Literal cv(literal);
        if (_sig_id->is_object()) {
            if (cv.values.size() != 1)
                throw exceptions::LiteralLengthMismatch(1);
            _sig_id->obj().assign(_exec->real_signal(cv.values[0].get_value()));
            return;
        }
        if (!_sig_id->arr().begin()->is_object())
            throw exceptions::NotAssignableSignal();
        if (cv.values.size() != _sig_id->arr().size())
            throw exceptions::LiteralLengthMismatch(_sig_id->arr().size());
        for (auto &&[sig, val] : std::views::zip(_sig_id->arr(), cv.values)) {
            sig.obj().assign(_exec->real_signal(val.get_value()));
        }
    } catch (const frontend::exceptions::LiteralFormatError &e) {
        throw exceptions::LiteralFormat(e.what());
    }
}

void Executor::Signal::assign(frontend::Unit::object_id &value) {
    if (_sig_id->is_object()) {
        _sig_id->obj().assign(value);
        return;
    }
    throw exceptions::NotAssignableSignal();
}

}; // namespace r04HDL::executor
