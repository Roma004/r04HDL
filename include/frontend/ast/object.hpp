#pragma once
#include "frontend/engine/id.hpp"
#include "frontend/unit.hpp"
#include <backend/fpga.hpp>
#include <concepts>
#include <cstdint>
#include <memory>
#include <string>

namespace r04HDL::frontend::obj {
using namespace backend::objects;
};

namespace r04HDL::frontend::ast {

struct ObjectDesc {
    enum AssignType : uint8_t {
        NO,      // вызов assign невалиден
        CONNECT, // вызов возможен только при коммутации
        TRIGGER, // вызов возможен только в блоке trigger
    };
    enum AttributeType {
        ASSIGNED,         // был ли объект присвоен
        INPUT_OBJECT,     // назначить входным
        OUTPUT_OBJECT,    // назначить выходным
        INCOMING_OBJECT,  // задать входящее направление
        OUTCOMING_OBJECT, // задать исходящее направление
    };
    struct Attributes {
        uint8_t assigned: 1; // было ли совершено присваивание этого объекта
        uint8_t in_scope: 1; // можно ли присваивать объект в текущих условиях
    };

    unsigned length = 1;    ///< Length of object
    unsigned low_idx = 0;   ///< Lowest valid index (user-defined)
    unsigned high_idx = 0;  ///< Highest valid index (user-defined)
    std::string classname;  ///< Name of the object's class
    AssignType assignable;  ///< Under which conditions assing is allowed
    bool iterable = false;  ///< Wether [signed] is allowed
    Attributes attributes = ///< List of runtime AST attributes
        {.assigned = false, .in_scope = true};
};

class Object {
  public:
    virtual ~Object() = default;
    virtual const ObjectDesc &stats() const = 0;
    virtual const Object &operator[](const engine::ID::value_type &) const = 0;
    virtual void try_get() const = 0;
    virtual void set_attr(ObjectDesc::AttributeType, uint8_t) = 0;
    virtual Unit::name_id &make_self(Unit &) = 0;
    virtual Unit::name_id &get_refs() = 0;
    virtual std::unique_ptr<Object> copy() const = 0;
};

template <typename T>
concept ObjectType = std::derived_from<T, Object>;

}; // namespace r04HDL::frontend::ast
