#include "frontend/engine/id.hpp"
#include <span>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <variant>
#include <vector>

namespace r04HDL::frontend::engine {

ID::ID(std::string_view s) : _data(storage_t(1, s)) {}
ID::ID(unsigned i) : _data(storage_t(1, i)) {}
ID::ID(span_t &&sp) noexcept : _data(std::move(sp)) {}

ID &ID::operator=(unsigned i) { return *this = std::move(ID(i)); }
ID &ID::operator=(std::string_view s) { return *this = std::move(ID(s)); }

void ID::push(unsigned idx) { std::get<storage_t>(_data).emplace_back(idx); }

void ID::push(std::string_view name) {
    std::get<storage_t>(_data).emplace_back(std::string(name));
}

void ID::extend(const value_type &ext) {
    auto &data = std::get<storage_t>(_data);
    data.insert(data.begin(), ext);
}

ID ID::subid() const {
    if (size() == 1)
        throw std::runtime_error("Attempt to get subid of trivial ID");
    return std::visit(
        [](auto &&data) {
            using T = std::decay_t<decltype(data)>;
            if constexpr (std::is_same_v<T, span_t>) {
                return ID(data.subspan(1));
            } else {
                return ID(std::span(data).subspan(1));
            }
        },
        _data
    );
}

size_t ID::size() const noexcept {
    return std::visit([](const auto &data) { return data.size(); }, _data);
}

const ID::value_type &ID::value() const noexcept { return (*this)[0]; }

const ID::value_type &ID::operator[](unsigned idx) const {
    return std::visit(
        [idx](const auto &data) -> const value_type & { return data[idx]; },
        _data
    );
}

std::string ID::as_string() const {
    std::string res = "";
    auto to_str = [](const value_type &arg) {
                if (arg.is_index())
                    return "[" + std::to_string(arg.as_index()) + "]";
                else return "." + arg.as_attribute();
            };
    for (int i = 0; i < size(); ++i) {
        res += to_str((*this)[i]);
    }
    return res;
}

ID::value_type::value_type(unsigned idx) noexcept : value(idx) {}
ID::value_type::value_type(std::string_view name) noexcept :
    value(std::string(name)) {}

unsigned ID::value_type::as_index() const { return std::get<unsigned>(value); }

const std::string &ID::value_type::as_attribute() const {
    return std::get<std::string>(value);
}

}; // namespace r04HDL::frontend::engine

