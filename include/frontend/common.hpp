#pragma once

#include "frontend/engine/id.hpp"
#include "frontend/engine/unit-schema.hpp"

namespace r04HDL::frontend {

const engine::ID &
check_op_argument(const engine::UnitSchema &, const engine::ID &);

Unit::name_id &
get_refs_by_id(const engine::UnitSchema &u, const engine::ID &id);

}; // namespace r04HDL::frontend::ast
