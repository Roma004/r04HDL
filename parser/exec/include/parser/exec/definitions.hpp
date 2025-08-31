#pragma once
#include <backend/backend.hpp>
#include <frontend/ast.hpp>
#include <frontend/engine/units-registry.hpp>
#include <parser/exec/executor.hpp>

#define mv std::move

std::ostream &
operator<<(std::ostream &out, const r04HDL::frontend::engine::ID &);

using namespace r04HDL::frontend;
using namespace r04HDL::frontend::engine;
using namespace r04HDL::frontend::ast;
using namespace r04HDL::frontend::ast::operators;
using namespace r04HDL::executor;
