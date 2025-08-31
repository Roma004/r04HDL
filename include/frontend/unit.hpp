#pragma once
#include "backend/objects/multiplexor.hpp"
#include "common/unordered-map.hpp"
#include "frontend/engine/id.hpp"
#include <backend/backend.hpp>
#include <concepts>
#include <istream>
#include <ranges>
#include <stdexcept>
#include <utility>
#include <variant>
#include <vector>

namespace r04HDL::frontend {
namespace backobj = backend::objects;

class Unit {
  public:
    struct name_id;
    struct object_id;
    struct array_id;
    struct dict_id;
    struct stmt_id;

    Unit(std::ostream &warn_out);

    name_id &get_name(const engine::ID &);
    dict_id names();
    array_id get_root() noexcept;

    void sync() noexcept { _main.sync(); }

    dict_id make_dict();
    array_id make_array(unsigned low_idx = 0);

    template <backend::ObjectType _Type, typename... Args>
        requires(std::constructible_from<_Type, Args...>)
    object_id make_object(Args &&...args);

  private:
    struct dict_t;
    struct array_t {
        using iterator = std::vector<name_id>::iterator;

        std::vector<name_id> arr;
        unsigned low_idx;
    };
    struct sentence_t;
    struct block_t;
    struct cond_t;
    struct stmt_t;

    friend struct Unit::object_id;
    friend struct Unit::array_id;
    friend struct Unit::dict_id;

    dict_t &get_dict(dict_id);
    array_t &get_array(array_id);
    stmt_t &get_stmt(stmt_id);

    template <typename T, typename... Args>
        requires(std::constructible_from<T, Args...>)
    stmt_id make_stmt(Args &&...args);

    backend::FPGA _main;
    std::vector<dict_t> _dicts;
    std::vector<array_t> _arrays;
    std::vector<stmt_t> _stmts;
};

struct Unit::object_id {
    object_id() = default;
    backobj::Value get_value() const noexcept;
    void assign(Unit::object_id) noexcept;
    void sync() noexcept;
    constexpr bool valid() const noexcept { return u != nullptr; }

    operator backend::object_id() const noexcept { return _id; }

  private:
    friend class Unit;
    object_id(Unit *u, unsigned id) : u(u), _id(id) {}

    Unit *u = nullptr;
    unsigned _id = -1;
};

struct Unit::array_id {
    using iterator = Unit::array_t::iterator;

    array_id() = default;

    array_id make_array(unsigned low_idx);
    dict_id make_dict();
    name_id &add_ref(const name_id &);
    size_t size() const;
    bool valid_index(unsigned idx) const noexcept;

    Unit &unit() noexcept { return *u; }
    const Unit &unit() const noexcept { return *u; }

    iterator begin() noexcept { return u->get_array(*this).arr.begin(); }
    iterator end() noexcept { return u->get_array(*this).arr.end(); }

    name_id &operator[](unsigned);
    const name_id &operator[](unsigned) const;

    constexpr bool valid() const noexcept { return u != nullptr; }

  private:
    friend class Unit;
    array_id(Unit *u, unsigned id) : u(u), _id(id) {}

    Unit *u = nullptr;
    unsigned _id = -1;
};

struct Unit::dict_id {
    dict_id() = default;

    array_id make_array(std::string_view name, unsigned low_idx);
    void add_ref(std::string_view, const name_id &);
    auto keys() const;
    stmt_id &top_blk();

    name_id &operator[](std::string_view);
    const name_id &operator[](std::string_view) const;

    constexpr bool valid() const noexcept { return u != nullptr; }

  private:
    friend class Unit;
    dict_id(Unit *u, unsigned id) : u(u), _id(id) {}

    Unit *u = nullptr;
    unsigned _id = -1;
};

struct Unit::name_id {
    name_id() noexcept = default;
    name_id(const name_id &) noexcept = default;
    name_id(name_id &&) noexcept = default;
    constexpr name_id(object_id &&o) : _id(std::move(o)) {}
    constexpr name_id(array_id &&o) : _id(std::move(o)) {}
    constexpr name_id(dict_id &&o) : _id(std::move(o)) {}
    constexpr name_id(const object_id &o) : _id(o) {}
    constexpr name_id(const array_id &o) : _id(o) {}
    constexpr name_id(const dict_id &o) : _id(o) {}

    object_id &obj() { return std::get<object_id>(_id); }
    array_id &arr() { return std::get<array_id>(_id); }
    dict_id &dict() { return std::get<dict_id>(_id); }

    const object_id &obj() const { return std::get<object_id>(_id); }
    const array_id &arr() const { return std::get<array_id>(_id); }
    const dict_id &dict() const { return std::get<dict_id>(_id); }

    // if is_array() return name_id on index
    // if is_object() and idx == 0 return this
    // if is_dict() throws
    name_id &operator[](unsigned idx);
    name_id &operator[](std::string_view idx);
    name_id &operator[](const engine::ID &idx);

    bool has_attr(unsigned) const noexcept;
    bool has_attr(std::string_view) const noexcept;

    const name_id &operator[](unsigned idx) const;
    const name_id &operator[](std::string_view idx) const;
    const name_id &operator[](const engine::ID &idx) const;

    name_id &operator=(const name_id &) noexcept = default;

    constexpr bool valid() const noexcept {
        return std::visit([](const auto &arg) { return arg.valid(); }, _id);
    }
    constexpr bool is_object() const noexcept {
        return std::holds_alternative<object_id>(_id);
    }
    constexpr bool is_array() const noexcept {
        return std::holds_alternative<array_id>(_id);
    }
    constexpr bool is_dict() const noexcept {
        return std::holds_alternative<dict_id>(_id);
    }

  private:
    std::variant<object_id, array_id, dict_id> _id;
};

struct Unit::stmt_id {
    stmt_id() = default;
    stmt_id make_sentence(const name_id &left, const name_id &right);
    stmt_id make_block();
    stmt_id make_trigger(const name_id &condition);
    stmt_id make_conditional(const name_id &condition);
    void add_ref(stmt_id);

    Unit::stmt_t &get() { return u->get_stmt(*this); }
    bool valid() const noexcept { return u != nullptr; }
    Unit &unit() { return *u; }

  private:
    friend class Unit;

    stmt_id(Unit *u, unsigned id) : u(u), _id(id) {}

    Unit *u = nullptr;
    unsigned _id = -1;
};

struct Unit::sentence_t {
    void execute();

    name_id left;
    name_id right;
};

struct Unit::block_t {
    void execute();

    std::optional<name_id> condition;
    std::vector<stmt_id> _stmts;
};

struct Unit::cond_t {
    void execute();

    name_id condition;
    stmt_id _if;
    stmt_id _else;
};

struct Unit::stmt_t {
    void execute();

    stmt_t(cond_t &&s) : value(std::move(s)) {}
    stmt_t(sentence_t &&s) : value(std::move(s)) {}
    stmt_t(block_t &&s) : value(std::move(s)) {}

    std::variant<sentence_t, block_t, cond_t> value;
};

struct Unit::dict_t {
    StringUMap<name_id> value;
    stmt_id top_blk;
};

template <backend::ObjectType _Type, typename... Args>
    requires(std::constructible_from<_Type, Args...>)
Unit::object_id Unit::make_object(Args &&...args) {
    object_id res(this, _main.make_object<_Type>(std::forward<Args>(args)...));
    return res;
}

template <typename _Type, typename... Args>
    requires(std::constructible_from<_Type, Args...>)
Unit::stmt_id Unit::make_stmt(Args &&...args) {
    _stmts.push_back(_Type(std::forward<Args>(args)...));
    return stmt_id(this, _stmts.size() - 1);
}

inline auto Unit::dict_id::keys() const {
    return std::views::keys(u->get_dict(*this).value);
}

template <typename R>
concept NameIdRange = std::ranges::forward_range<R> && requires {
    requires std::same_as<Unit::name_id, std::ranges::range_value_t<R>>;
};

namespace util {
template <backend::ObjectType _Type, NameIdRange R>
    requires(std::constructible_from<
             _Type,
             backend::object_id,
             backend::object_id>)
Unit::object_id make_reduce(Unit &u, R &&seq) {
    Unit::object_id res = {};
    for (auto sub : seq)
        if (res.valid()) res = u.make_object<_Type>(res, sub.obj());
        else res = sub.obj();
    return res;
}

template <NameIdRange CondR, NameIdRange CaseR>
Unit::object_id make_multiplexor(Unit &u, CondR &&cond_seq, CaseR &&case_seq) {
    using std::ranges::to;
    using std::views::chunk;
    using std::views::drop;
    using std::views::transform;
    using cases_t = std::vector<Unit::name_id>;
    auto cases = case_seq | to<cases_t>();
    for (auto &cond : cond_seq) {
        auto create = [&u, &cond](auto &&case_seq) -> Unit::name_id {
            auto &cond_obj = cond.obj();
            auto it = case_seq.begin();
            auto &case0_obj = (*it).obj();
            auto &case1_obj = (*(++it)).obj();
            return u.make_object<backobj::Multiplexor>(
                cond_obj, case1_obj, case0_obj
            );
        };
        cases = std::move(cases | chunk(2) | transform(create) | to<cases_t>());
    }
    return cases[0].obj();
}

}; // namespace util
}; // namespace r04HDL::frontend
