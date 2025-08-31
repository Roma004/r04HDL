#include "backend/fpga.hpp"
#include "backend/engine/value.hpp"
#include "backend/objects/const-value.hpp"
#include <backend/backend.hpp>
#include <ostream>
#include <stdexcept>
#include <string>
#include <variant>

namespace r04HDL::backend {

FPGA::FPGA(std::ostream &warn_out) : _objects(4), _warn_out(warn_out) {
    _objects[(int)engine::Value::STATE::ONE].emplace<objects::ConstValue>('1');
    _objects[(int)engine::Value::STATE::ZERO].emplace<objects::ConstValue>('0');
    _objects[(int)engine::Value::STATE::Z].emplace<objects::ConstValue>('z');
    _objects[(int)engine::Value::STATE::X].emplace<objects::ConstValue>('x');
}

engine::Value FPGA::get_value(object_id o) const {
    if (o >= _objects.size())
        throw std::runtime_error(
            "Attempt to get value of objects with invalid id "
            + std::to_string(o)
        );
    return std::visit(
        [this](const auto &obj) { return obj.get(*this); }, _objects[o]
    );
}

void FPGA::assign(object_id a, object_id b) noexcept {
    std::visit([this, b](auto &obj) { obj.assign(*this, b); }, _objects[a]);
}

void FPGA::sync() noexcept {
    for (auto obj_id : _syncable_wire)
        std::visit([this](auto &obj) { obj.sync(*this); }, _objects[obj_id]);
    for (auto obj_id : _syncable_cell)
        std::visit([this](auto &obj) { obj.sync(*this); }, _objects[obj_id]);
}

object_id FPGA::make_const(engine::Value val) {
    return (object_id)(engine::Value::STATE)val;
}

void FPGA::init_warning(const std::string &what) const {
    _warn_out << "WARNING: " << what << "\n";
}

}; // namespace r04HDL::backend
