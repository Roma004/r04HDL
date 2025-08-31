#pragma once
#include <stdexcept>

namespace r04HDL::backend::exceptions {

class ValueError : public std::logic_error {
  public:
    explicit ValueError(const std::string &msg) noexcept :
        std::logic_error(msg) {}
};

} // namespace r04HDL::backend::exceptions
