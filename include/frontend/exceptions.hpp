#pragma once
#include "frontend/ast/object.hpp"
#include <stdexcept>
#include <string_view>

namespace r04HDL::frontend::exceptions {

class BadExpressionError : public std::logic_error {
  public:
    explicit BadExpressionError(const std::string &msg) noexcept :
        std::logic_error(msg) {}
};

class BadValueConversionError : public BadExpressionError {
  public:
    BadValueConversionError(const ast::ObjectDesc &obj) noexcept :
        BadExpressionError(std::format(
            "Object of type `{}` is not convertible to `value`. Use [] "
            "operator.",
            obj.classname
        )) {}
};

class LiteralFormatError : public BadExpressionError {
  public:
    explicit LiteralFormatError(std::string_view msg) noexcept :
        BadExpressionError(std::format("Illegal literal: `{}`.", msg)) {}
    explicit LiteralFormatError(
        std::string_view literal, std::string_view msg
    ) noexcept :
        BadExpressionError(
            std::format("Illegal literal `{}`: `{}`.", literal, msg)
        ) {}
};

class UndeclaredUnitError : public BadExpressionError {
  public:
    UndeclaredUnitError(std::string_view unit_name) noexcept :
        BadExpressionError(std::format(
            "Unit with name `{}` was not declared in this scope", unit_name
        )) {}
};

class InvalidInputType : public BadExpressionError {
  public:
    InvalidInputType(std::string_view type) noexcept :
        BadExpressionError(
            std::format("Type {} is not a valid input type", type)
        ) {}
};

class InvalidOutputType : public BadExpressionError {
  public:
    InvalidOutputType(std::string_view type) noexcept :
        BadExpressionError(
            std::format("Type {} is not a valid output type", type)
        ) {}
};

class NotAssignableError : public BadExpressionError {
  public:
    NotAssignableError(const ast::ObjectDesc &obj) noexcept :
        BadExpressionError(
            std::format("Object of type `{}` is not assignable.", obj.classname)
        ) {}
};

class NotIterableError : public BadExpressionError {
  public:
    NotIterableError(const ast::ObjectDesc &obj) noexcept :
        BadExpressionError(
            std::format("Object of type `{}` is not iterable.", obj.classname)
        ) {}
};

class AssignLengthMismatchError : public BadExpressionError {
  public:
    AssignLengthMismatchError(
        const ast::ObjectDesc &src, const ast::ObjectDesc &target
    ) noexcept :
        BadExpressionError(std::format(
            "Length mismatch within assignment object of type `{}` with object "
            "of type `{}`",
            src.classname,
            target.classname
        )) {}
};

class AssignScopeInvalid : public BadExpressionError {
  public:
    AssignScopeInvalid(const ast::ObjectDesc &obj) noexcept :
        BadExpressionError(std::format(
            "Object of type `{}` is not assignable in this scope", obj.classname
        )) {}
};

class InvalidOperationError : public BadExpressionError {
  public:
    InvalidOperationError(
        const ast::ObjectDesc &op,
        const ast::ObjectDesc &obj1,
        const ast::ObjectDesc &obj2
    ) noexcept :
        BadExpressionError(std::format(
            "Ivalid binary {} with arguments: {} and {}`",
            op.classname,
            obj1.classname,
            obj2.classname
        )) {}
};

class SwitchConditionLengthMismatch : public BadExpressionError {
  public:
    SwitchConditionLengthMismatch(
        unsigned expected, std::string_view literal
    ) noexcept :
        BadExpressionError(std::format(
            "In operation switch: Expected literal of size {}, got: {}",
            expected,
            literal
        )) {}
};

class SwitchCaseConditionInvalid : public BadExpressionError {
  public:
    SwitchCaseConditionInvalid() noexcept :
        BadExpressionError("Only numeric literals and constants are allowed "
                           "for case conditions") {}
};

class SwitchDuplicateCases : public BadExpressionError {
  public:
    SwitchDuplicateCases(const std::string &_case) noexcept :
        BadExpressionError(
            "In operation switch: Case `" + _case + "` is duplicated"
        ) {}
};

class TypeLengthMismatch : public BadExpressionError {
  public:
    TypeLengthMismatch(
        const ast::ObjectDesc &op, const ast::ObjectDesc &obj
    ) noexcept :
        BadExpressionError(std::format(
            "In operation {}: length of type {} differs from previously "
            "deducted",
            op.classname,
            obj.classname
        )) {}
};

class TypeIterableMismatch : public BadExpressionError {
  public:
    TypeIterableMismatch(
        const ast::ObjectDesc &op, const ast::ObjectDesc &obj
    ) noexcept :
        BadExpressionError(
            obj.iterable
                ? std::format(
                      "In operation {}: object of type {} is iterable, though "
                      "previous variant object is not!",
                      op.classname,
                      obj.classname
                  )
                : std::format(
                      "In operation {}: object of type {} is not iterable, "
                      "though previous variant object is!",
                      op.classname,
                      obj.classname
                  )
        ) {}
};

class NonSliceableTypeError : public BadExpressionError {
  public:
    NonSliceableTypeError(const ast::ObjectDesc &obj) noexcept :
        BadExpressionError(std::format(
            "Attempt to get a slice of non-sliceable type `{}`", obj.classname
        )) {}
};

class SliceLengthMismatchError : public BadExpressionError {
  public:
    SliceLengthMismatchError(
        const ast::ObjectDesc &slice, const ast::ObjectDesc &target
    ) noexcept :
        BadExpressionError(std::format(
            "Attempt to get a slice [{}:{}] of type {}",
            slice.high_idx,
            slice.low_idx,
            target.classname
        )) {}
};

class AttributeError : public BadExpressionError {
  public:
    AttributeError(const ast::ObjectDesc &obj, std::string_view attr) noexcept :
        AttributeError(obj.classname, attr) {}
    AttributeError(const std::string &classname, std::string_view attr) noexcept
        :
        BadExpressionError(std::format(
            "Object of type `{}` has no attribute `{}`.", classname, attr
        )) {}
};

class UnknownName : public BadExpressionError {
  public:
    UnknownName(std::string_view name) noexcept :
        BadExpressionError(
            std::format("Name `{}` was not declared in this scope.", name)
        ) {}
};

class PrivateAttributeError : public BadExpressionError {
  public:
    PrivateAttributeError(
        const ast::ObjectDesc &obj, std::string_view attr
    ) noexcept :
        BadExpressionError(std::format(
            "Attribute `{}` is a private member of `{}`.", attr, obj.classname
        )) {}
};

class AttributeDuplicateError : public BadExpressionError {
  public:
    AttributeDuplicateError(
        const std::string &obj, std::string_view attr_name
    ) noexcept :
        BadExpressionError(std::format(
            "Object `{}`: Attempt to reasociate name `{}`.", obj, attr_name
        )) {}
};

class IndexError : public BadExpressionError {
  public:
    IndexError(const ast::ObjectDesc &obj, int idx) noexcept :
        BadExpressionError(std::format(
            "Index `{}` is not allowed with object of type `{}`.",
            idx,
            obj.classname
        )) {}
};

class BadAssignmentError : public BadExpressionError {
  public:
    explicit BadAssignmentError(const std::string &what) noexcept :
        BadExpressionError(
            std::string("Incorrect assignment: `") + what + "`"
        ) {}
};

class AlreadyAssigned : public BadAssignmentError {
  public:
    explicit AlreadyAssigned(const std::string &classname) noexcept :
        BadAssignmentError(
            "Object of type `" + classname + "` is already assigned"
        ) {}
};

class InvalidObject : public BadExpressionError {
  public:
    explicit InvalidObject(const std::string &name) noexcept :
        BadExpressionError(
            std::string("Can not build an object of type `") + name + "`"
        ) {}
};

class ExpressionError : public BadExpressionError {
  public:
    explicit ExpressionError(const std::string &msg) noexcept :
        BadExpressionError(
            std::string("Ill-fromed expression: `") + msg + "`"
        ) {}
};

} // namespace r04HDL::frontend::exceptions

namespace r04HDL::backend::objects {

using namespace exceptions;

}; // namespace r04HDL::backend::objects

