#pragma once

#include "details/operations/assign.hpp"
#include "details/operations/bcd.hpp"
#include "details/operations/bitwise.hpp"
#include "details/operations/call.hpp"
#include "details/operations/conditional.hpp"
#include "details/operations/display.hpp"
#include "details/operations/flow.hpp"
#include "details/operations/invalid.hpp"
#include "details/operations/key_operation.hpp"
#include "details/operations/math.hpp"
#include "details/operations/mem.hpp"
#include "details/operations/timer.hpp"
#include "details/resources.hpp"
#include "utils.hpp"

#include <memory>

namespace chip8 {

struct quirks_t {
    bool reset_vf_on_logic{false};
    bool shift_uses_vy{false};
    bool increment_i_on_dump_load{false};
    bool wrap_sprites{false};
};

struct operations_t {
    call_t call;
    display_t display;
    flow_t flow;
    conditional_t conditional;
    assign_t assign;
    math_t math;
    bitwise_t bitwise;
    key_operation_t keyop;
    mem_t mem;
    timer_t timer;
    bcd_t bcd;
    invalid_t invalid;

    auto resources(std::shared_ptr<resources_t> res) -> void {
        call.resources(res);
        display.resources(res);
        flow.resources(res);
        conditional.resources(res);
        assign.resources(res);
        math.resources(res);
        bitwise.resources(res);
        keyop.resources(res);
        mem.resources(res);
        timer.resources(res);
        bcd.resources(res);
    }

    auto apply_quirks(quirks_t const& quirks) -> void {
        bitwise.set_reset_vf_on_logic(quirks.reset_vf_on_logic);
        bitwise.set_shift_uses_vy(quirks.shift_uses_vy);
        mem.set_increment_i_on_dump_load(quirks.increment_i_on_dump_load);
        display.set_wrap_sprites(quirks.wrap_sprites);
    }
};

static_assert(SupportsChip8Ops<operations_t>);

} // namespace chip8
