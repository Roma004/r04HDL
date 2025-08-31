#include "frontend/unit.hpp"
#include <ranges>
#include <stdexcept>
#include <variant>
#include <vector>

namespace r04HDL::frontend {

Unit::Unit(std::ostream &warn_out) : _main(warn_out), _arrays(1) {}

Unit::array_id Unit::make_array(unsigned low_idx) {
    _arrays.emplace_back();
    _arrays.back().low_idx = low_idx;
    return array_id(this, _arrays.size() - 1);
}

Unit::array_id Unit::get_root() noexcept { return array_id(this, 0); }

Unit::dict_id Unit::make_dict() {
    _dicts.emplace_back();
    _dicts.back().top_blk = make_stmt<block_t>();
    return dict_id(this, _dicts.size() - 1);
}

Unit::dict_t &Unit::get_dict(dict_id id) { return _dicts[id._id]; }

Unit::array_t &Unit::get_array(array_id id) { return _arrays[id._id]; }

backobj::Value Unit::object_id::get_value() const noexcept {
    return u->_main.get_value(_id);
}

void Unit::object_id::assign(Unit::object_id o) noexcept {
    return u->_main.assign(_id, o._id);
}

void Unit::object_id::sync() noexcept { return u->_main.sync(); }

Unit::array_id Unit::array_id::make_array(unsigned low_idx) {
    auto res = u->make_array(low_idx);
    add_ref(res);
    return res;
}

Unit::dict_id Unit::array_id::make_dict() {
    auto res = u->make_dict();
    add_ref(res);
    return res;
}

Unit::name_id &Unit::array_id::add_ref(const name_id &id) {
    u->_arrays[_id].arr.push_back(id);
    return const_cast<name_id &>(id);
}

size_t Unit::array_id::size() const { return u->_arrays[_id].arr.size(); }

Unit::name_id &Unit::array_id::operator[](unsigned idx) {
    auto &arr = u->_arrays[_id];
    if (idx < arr.low_idx || idx >= size() + arr.low_idx)
        throw std::runtime_error("Invalid index passed!");
    return u->_arrays[_id].arr[idx - arr.low_idx];
}

const Unit::name_id &Unit::array_id::operator[](unsigned idx) const {
    auto &arr = u->_arrays[_id];
    if (idx < arr.low_idx || idx >= size() + arr.low_idx)
        throw std::runtime_error("Invalid index passed!");
    return u->_arrays[_id].arr[idx - arr.low_idx];
}

bool Unit::array_id::valid_index(unsigned idx) const noexcept {
    auto &arr = u->_arrays[_id];
    if (idx < arr.low_idx || idx >= size() + arr.low_idx) return false;
    return true;
}

Unit::array_id
Unit::dict_id::make_array(std::string_view name, unsigned low_idx) {
    auto res = u->make_array(low_idx);
    add_ref(name, res);
    return res;
}

void Unit::dict_id::add_ref(std::string_view name, const name_id &id) {
    u->_dicts[_id].value.emplace(name, id);
}

Unit::stmt_id &Unit::dict_id::top_blk() { return u->get_dict(*this).top_blk; }

Unit::name_id &Unit::dict_id::operator[](std::string_view name) {
    auto it = u->_dicts[_id].value.find(name);
    if (it == u->_dicts[_id].value.end())
        throw std::runtime_error("Invalid name passed!");
    return it->second;
}

const Unit::name_id &Unit::dict_id::operator[](std::string_view name) const {
    auto it = u->_dicts[_id].value.find(name);
    if (it == u->_dicts[_id].value.end())
        throw std::runtime_error("Invalid name passed!");
    return it->second;
}

Unit::name_id &Unit::name_id::operator[](unsigned idx) {
    if (is_array()) return arr()[idx];
    if (is_object()) {
        if (idx == 0) return *this;
        throw std::runtime_error("Attempt to iterate over object");
    }
    throw std::runtime_error("Attempt to iterate over dict");
}

Unit::name_id &Unit::name_id::operator[](std::string_view name) {
    if (is_dict()) return dict()[name];
    if (is_object())
        throw std::runtime_error("Attempt to get member of object");
    throw std::runtime_error("Attempt to get member of array");
}

const Unit::name_id &Unit::name_id::operator[](unsigned idx) const {
    if (is_array()) return arr()[idx];
    if (is_object()) {
        if (idx == 0) return *this;
        throw std::runtime_error("Attempt to iterate over object");
    }
    throw std::runtime_error("Attempt to iterate over dict");
}

const Unit::name_id &Unit::name_id::operator[](std::string_view name) const {
    if (is_dict()) return dict()[name];
    if (is_object())
        throw std::runtime_error("Attempt to get member of object");
    throw std::runtime_error("Attempt to get member of array");
}

Unit::name_id &Unit::name_id::operator[](const engine::ID &idx) {
    Unit::name_id *res = this;
    for (int i = 0; i < idx.size(); ++i) {
        if (idx[i].is_index()) res = &(*res)[idx[i].as_index()];
        else res = &(*res)[idx[i].as_attribute()];
    }
    return *res;
}

const Unit::name_id &Unit::name_id::operator[](const engine::ID &idx) const {
    const Unit::name_id *res = this;
    for (int i = 0; i < idx.size(); ++i) {
        if (idx[i].is_index()) res = &(*res)[idx[i].as_index()];
        else res = &(*res)[idx[i].as_attribute()];
    }
    return *res;
}

bool Unit::name_id::has_attr(unsigned idx) const noexcept {
    if (is_array() && idx < arr().size()) return true;
    return false;
}
bool Unit::name_id::has_attr(std::string_view idx) const noexcept {
    if (!is_dict()) return false;
    auto keys = dict().keys();
    if (std::ranges::find(keys, idx) == keys.end()) return false;
    return true;
}

Unit::stmt_t &Unit::get_stmt(stmt_id id) { return _stmts[id._id]; }

void Unit::sentence_t::execute() {
    using std::views::zip;
    if (left.is_object()) left.obj().assign(right.obj());
    else {
        for (auto &&[l, r] : zip(left.arr(), right.arr()))
            l.obj().assign(r.obj());
    }
}

void Unit::block_t::execute() {
    if (condition && !(bool)condition->obj().get_value()) return;
    for (auto &id : _stmts) id.get().execute();
}

void Unit::cond_t::execute() {
    if ((bool)condition.obj().get_value()) _if.get().execute();
    else if (_else.valid()) _else.get().execute();
}

void Unit::stmt_t::execute() {
    std::visit([](auto &st) { st.execute(); }, value);
}

Unit::stmt_id
Unit::stmt_id::make_sentence(const name_id &left, const name_id &right) {
    stmt_id res = u->make_stmt<sentence_t>(left, right);
    add_ref(res);
    return res;
}

Unit::stmt_id Unit::stmt_id::make_block() {
    auto res = u->make_stmt<block_t>();
    add_ref(res);
    return res;
}

Unit::stmt_id Unit::stmt_id::make_trigger(const name_id &condition) {
    auto res = u->make_stmt<block_t>(condition);
    add_ref(res);
    return res;
}

Unit::stmt_id Unit::stmt_id::make_conditional(const name_id &condition) {
    auto res = u->make_stmt<cond_t>(condition);
    add_ref(res);
    return res;
}

void Unit::stmt_id::add_ref(stmt_id ref) {
    stmt_t &self = u->_stmts[_id];
    if (std::holds_alternative<block_t>(self.value)) {
        std::get<block_t>(self.value)._stmts.push_back(ref);
        return;
    }
    if (std::holds_alternative<cond_t>(self.value)) {
        cond_t &c = std::get<cond_t>(self.value);
        if (!c._if.u) c._if = ref;
        else c._else = ref;
        return;
    }
    throw std::runtime_error("Attempt to add expression into sentence");
}

}; // namespace r04HDL::frontend
