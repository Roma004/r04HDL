#pragma once

#include <backend/engine/value.hpp>
#include <backend/objects/cell.hpp>
#include <backend/objects/const-value.hpp>
#include <backend/objects/invertor.hpp>
#include <backend/objects/operation.hpp>
#include <backend/objects/trigger.hpp>
#include <backend/objects/wire.hpp>
#include <backend/objects/multiplexor.hpp>
#include <backend/fpga.hpp>

static_assert(sizeof(r04HDL::backend::FPGA::cell_type) == 16);
