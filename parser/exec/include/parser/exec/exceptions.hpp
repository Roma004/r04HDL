#pragma once

#include <stdexcept>
namespace r04HDL::executor::exceptions {

class ExecutorError : public std::runtime_error {
  public:
    explicit ExecutorError(const std::string &msg) noexcept :
        std::runtime_error(msg) {}
};

class UnitNotSelected : public ExecutorError {
  public:
    UnitNotSelected() noexcept :
        ExecutorError("Unit to execute need to be selected!") {};
};

class UnitAlreadySelected : public ExecutorError {
  public:
    UnitAlreadySelected() noexcept :
        ExecutorError("Unit to execute is already selected!") {};
};

class UnknownUnit : public ExecutorError {
  public:
    UnknownUnit(const std::string &name) noexcept :
        ExecutorError("Unit with name " + name + " does not exist!") {};
};

class UnknownSignal : public ExecutorError {
  public:
    UnknownSignal(const std::string &name, const std::string &sig) noexcept :
        ExecutorError("Object `" + name + "` has no signal `" + sig + "`") {};
    UnknownSignal(const std::string &name) noexcept :
        ExecutorError("Target unit has no signal `" + name + "`") {};
};

class NotPrintableSignal : public ExecutorError {
  public:
    NotPrintableSignal() noexcept :
        ExecutorError("Composire signals are not printable") {};
};

class NotAssignableSignal : public ExecutorError {
  public:
    NotAssignableSignal() noexcept :
        ExecutorError("Composire signals are not assignable") {};
};

class NotWatchableSignal : public ExecutorError {
  public:
    NotWatchableSignal() noexcept :
        ExecutorError("Composire signals are not watchable") {};
};

class IncorrectAssignment : public ExecutorError {
  public:
    IncorrectAssignment() noexcept :
        ExecutorError("Only target unit input signals could be assigned") {};
};

class LiteralLengthMismatch : public ExecutorError {
  public:
    explicit LiteralLengthMismatch(unsigned len) noexcept :
        ExecutorError(
            "Literal length is invalid. Target has length "
            + std::to_string(len)
        ) {};
};

class LiteralFormat : public ExecutorError {
  public:
    explicit LiteralFormat(const std::string &msg) noexcept :
        ExecutorError(msg) {};
};

}; // namespace r04HDL::executor::exceptions
