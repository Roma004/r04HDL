#pragma once
#include "frontend/ast/const-value.hpp"
#include "frontend/ast/object.hpp"
#include <cstdint>
#include <vector>

namespace r04HDL::frontend::ast {

class Const : public Object {
  public:
    struct Literal {
        std::vector<ConstValue> values;
        ObjectDesc st;

        Literal(std::string_view literal);

        explicit operator uint8_t() const;

        const std::string &get_literal() const noexcept {
            return literal_string;
        }

      private:
        std::string literal_string;
        void from_bin(std::string_view val_str);
        void from_oct(std::string_view val_str);
        void from_hex(std::string_view val_str);
        void from_dec(std::string_view val_str);
    };

    Const(std::string_view literal);
    std::unique_ptr<Object> copy() const override;
    const ObjectDesc &stats() const override;
    const Object &operator[](const engine::ID::value_type &) const override;
    void try_get() const override;
    void set_attr(ObjectDesc::AttributeType, uint8_t) override;
    Unit::name_id &make_self(Unit &) override;
    Unit::name_id &get_refs() override;

    const Literal &get_literal() const noexcept { return literal; }

  private:
    Literal literal;
    Unit::name_id refs;
};

}; // namespace r04HDL::frontend::ast

