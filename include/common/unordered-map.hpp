#pragma once
#include <string_view>
#include <unordered_map>

struct StringHash {
    using is_transparent = void;
    size_t operator()(std::string_view s) const {
        return std::hash<std::string_view>{}(s);
    }
};

struct StringEqual {
    using is_transparent = void;
    bool operator()(std::string_view a, std::string_view b) const {
        return a == b;
    }
};

template <typename _Val>
using StringUMap =
    std::unordered_map<std::string, _Val, StringHash, StringEqual>;
