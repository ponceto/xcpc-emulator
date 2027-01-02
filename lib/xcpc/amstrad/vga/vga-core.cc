/*
 * vga-core.cc - Copyright (c) 2001-2026 - Olivier Poncet
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
#ifdef HAVE_CONFIG_H
#include "config.h"
#endif
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <cstdarg>
#include <memory>
#include <string>
#include <vector>
#include <iostream>
#include <stdexcept>
#include <xcpc/libxcpc-priv.h>
#include "vga-core.h"

// ---------------------------------------------------------------------------
// <anonymous>::BasicTraits
// ---------------------------------------------------------------------------

namespace {

struct BasicTraits
{
    using State     = vga::State;
    using Colormap  = vga::Colormap;
    using Cell      = vga::Cell;
    using InkEvent  = vga::InkEvent;
    using Frame     = vga::Frame;
    using Instance  = vga::Instance;
    using Interface = vga::Interface;

    static constexpr uint8_t BIT0 = 0x01;
    static constexpr uint8_t BIT1 = 0x02;
    static constexpr uint8_t BIT2 = 0x04;
    static constexpr uint8_t BIT3 = 0x08;
    static constexpr uint8_t BIT4 = 0x10;
    static constexpr uint8_t BIT5 = 0x20;
    static constexpr uint8_t BIT6 = 0x40;
    static constexpr uint8_t BIT7 = 0x80;

    static constexpr uint8_t  HSYNC_DELAY = 2;
    static constexpr uint8_t  HSYNC_WIDTH = 4;
    static constexpr uint8_t  VSYNC_DELAY = 2;
    static constexpr uint8_t  VSYNC_WIDTH = 4;
    static constexpr uint16_t BEAM_X0     = 6;
    static constexpr uint16_t BEAM_Y0     = 2;
    static constexpr uint16_t BEAM_YMIN   = 128;
    static constexpr uint16_t BEAM_XMAX   = 128;
    static constexpr int      BEAM_CELLS  = 64;
    static constexpr int      PLL_SCALE   = 16;
    static constexpr int      PLL_GAIN    = 4;
    static constexpr int      PLL_RANGE   = (6 * PLL_SCALE);
};

}

// ---------------------------------------------------------------------------
// <anonymous>::StateTraits
// ---------------------------------------------------------------------------

namespace {

struct StateTraits final
    : public BasicTraits
{
    static inline auto construct(State& state) -> void
    {
        setup_mode0(state);
        setup_mode1(state);
        setup_mode2(state);
        setup_mode3(state);
    }

    static inline auto destruct(State& state) -> void
    {
    }

    static inline auto setup_mode0(State& state) -> void
    {
        uint32_t index = 0;
        for(auto& value : state.mode0) {
            value = ((index & BIT7) >> 7) | ((index & BIT3) >> 2)
                  | ((index & BIT5) >> 3) | ((index & BIT1) << 2)
                  | ((index & BIT6) >> 2) | ((index & BIT2) << 3)
                  | ((index & BIT4) << 2) | ((index & BIT0) << 7)
                  ;
            ++index;
        }
    }

    static inline auto setup_mode1(State& state) -> void
    {
        uint32_t index = 0;
        for(auto& value : state.mode1) {
            value = ((index & BIT7) >> 7) | ((index & BIT3) >> 2)
                  | ((index & BIT6) >> 4) | ((index & BIT2) << 1)
                  | ((index & BIT5) >> 1) | ((index & BIT1) << 4)
                  | ((index & BIT4) << 2) | ((index & BIT0) << 7)
                  ;
            ++index;
        }
    }

    static inline auto setup_mode2(State& state) -> void
    {
        uint32_t index = 0;
        for(auto& value : state.mode2) {
            value = ((index & BIT7) >> 7) | ((index & BIT6) >> 5)
                  | ((index & BIT5) >> 3) | ((index & BIT4) >> 1)
                  | ((index & BIT3) << 1) | ((index & BIT2) << 3)
                  | ((index & BIT1) << 5) | ((index & BIT0) << 7)
                  ;
            ++index;
        }
    }

    static inline auto setup_mode3(State& state) -> void
    {
        uint32_t index = 0;
        for(auto& value : state.mode3) {
            value = ((index & BIT7) >> 7) | ((index & BIT3) >> 2)
                  | ((index & BIT6) >> 2) | ((index & BIT2) << 3)
                  ;
            ++index;
        }
    }

    static inline auto reset(State& state) -> void
    {
        state.pen &= 0;
        for(auto& ink : state.ink) {
            ink &= 0;
        }
        state.rmr &= 0;
        state.mode &= 0;
        state.r52 &= 0;
        state.r02 &= 0;
        state.hsync &= 0;
        state.hsync_count &= 0;
        state.hsync_blank &= 0;
        state.vsync_delay &= 0;
        state.vsync_count &= 0;
        state.beam_x = BEAM_X0;
        state.beam_y &= 0;
        state.beam_phase &= 0;
        state.frame_id &= 0;
        clear_frames(state);
    }

    static inline auto clock(State& state) -> void
    {
        if(state.hsync != 0) {
            if(state.hsync_count < 0xff) {
                ++state.hsync_count;
            }
            if(state.hsync_count == (HSYNC_DELAY + 1)) {
                state.hsync_blank = 1;
            }
            else if((state.hsync_count == (HSYNC_DELAY + HSYNC_WIDTH + 1)) && (state.hsync_blank != 0)) {
                state.hsync_blank = 0;
                next_line(state);
            }
        }
    }

    static inline auto clear_frames(State& state) -> void
    {
        for(auto& frame : state.frame) {
            frame.height &= 0;
            frame.events &= 0;
            static_cast<void>(::memcpy(frame.ink, state.ink, sizeof(frame.ink)));
            for(auto& line : frame.cell) {
                for(auto& cell : line) {
                    cell.byte0 = 0x00;
                    cell.byte1 = 0x00;
                    cell.flags = Instance::CELL_BLANK;
                }
            }
        }
    }

    static inline auto fill_cells(State& state, const int y, const int first, const int last, const uint8_t flags) -> void
    {
        if(y < Instance::FRAME_LINES) {
            Cell* const line = state.frame[state.frame_id].cell[y];
            for(int x = first; (x < last) && (x < Instance::FRAME_CELLS); ++x) {
                line[x].byte0 = 0x00;
                line[x].byte1 = 0x00;
                line[x].flags = flags;
            }
        }
    }

    static inline auto put_event(State& state) -> void
    {
        Frame& frame(state.frame[state.frame_id]);

        if(frame.events < Instance::FRAME_EVENTS) {
            InkEvent& event(frame.event[frame.events++]);
            event.y   = state.beam_y;
            event.x   = (state.beam_x < Instance::FRAME_CELLS ? state.beam_x : Instance::FRAME_CELLS);
            event.pen = state.pen;
            event.ink = state.ink[state.pen];
        }
    }

    static inline auto next_frame(State& state, const uint16_t beam_y) -> void
    {
        /* terminate the current frame */ {
            Frame& frame(state.frame[state.frame_id]);
            fill_cells(state, state.beam_y, state.beam_x, Instance::FRAME_CELLS, 0x00);
            frame.height = (state.beam_y < Instance::FRAME_LINES ? (state.beam_y + 1) : Instance::FRAME_LINES);
        }
        /* start the next frame */ {
            state.frame_id ^= 1;
            state.beam_y    = beam_y;
            Frame& frame(state.frame[state.frame_id]);
            frame.events &= 0;
            static_cast<void>(::memcpy(frame.ink, state.ink, sizeof(frame.ink)));
            for(int y = 0; y < beam_y; ++y) {
                fill_cells(state, y, 0, Instance::FRAME_CELLS, Instance::CELL_BLANK);
            }
            fill_cells(state, state.beam_y, 0, state.beam_x, Instance::CELL_BLANK);
        }
    }

    static inline auto lock_beam(State& state) -> uint16_t
    {
        const int error = (((state.beam_x - BEAM_CELLS - BEAM_X0) * PLL_SCALE) + state.beam_phase);

        if((error <= -PLL_RANGE) || (error >= PLL_RANGE)) {
            state.beam_phase = 0;
            return BEAM_X0;
        }
        else {
            const int phase = ((BEAM_X0 * PLL_SCALE) + (error - (error / PLL_GAIN)));
            const int cell  = ((phase + (PLL_SCALE / 2)) / PLL_SCALE);
            state.beam_phase = (phase - (cell * PLL_SCALE));
            return cell;
        }
    }

    static inline auto next_line(State& state) -> void
    {
        fill_cells(state, state.beam_y, state.beam_x, Instance::FRAME_CELLS, 0x00);
        state.beam_x = lock_beam(state);
        if(++state.beam_y < Instance::FRAME_LINES) {
            fill_cells(state, state.beam_y, 0, state.beam_x, Instance::CELL_BLANK);
        }
        else {
            next_frame(state, 0);
        }
    }

    static inline auto next_field(State& state) -> void
    {
        if(state.beam_y > BEAM_YMIN) {
            next_frame(state, (BEAM_Y0 - 1));
        }
        else if(state.beam_y <= BEAM_Y0) {
            state.beam_y = (BEAM_Y0 - 1);
        }
    }
};

}

// ---------------------------------------------------------------------------
// vga::Instance
// ---------------------------------------------------------------------------

namespace vga {

Instance::Instance(Interface& interface)
    : _interface(interface)
    , _state()
{
    StateTraits::construct(_state);

    reset();
}

Instance::~Instance()
{
    StateTraits::destruct(_state);
}

auto Instance::reset() -> void
{
    StateTraits::reset(_state);
}

auto Instance::clock() -> void
{
    StateTraits::clock(_state);
}

auto Instance::get_value(uint8_t value) -> uint8_t
{
    return 0xff;
}

auto Instance::set_value(uint8_t value) -> uint8_t
{
    const uint8_t function = ((value >> 6) & 0x03);

    switch(function) {
        case 0: /* pen */
            _state.pen = ((value & 0x10) != 0 ? (value & 0x10) : (value & 0x0f));
            break;
        case 1: /* ink */
            _state.ink[_state.pen] = (value & 0x1f);
            StateTraits::put_event(_state);
            break;
        case 2: /* interrupt control, rom configuration and screen mode */
            _state.rmr = (value & 0x1f);
            if((value & 0x10) != 0) {
                _state.r52 = 0;
            }
            _interface.vga_setup_rmr(*this, value);
            break;
        case 3: /* ram memory management */
            _interface.vga_setup_ram(*this, value);
            break;
    }
    return value;
}

auto Instance::ack_interrupt() -> void
{
    _state.r52 &= 0b11011111;
}

auto Instance::assert_hsync(uint8_t hsync) -> void
{
    auto on_rising_edge = [&]() -> void
    {
        _state.mode        = (_state.rmr & 0x03);
        _state.hsync       = 1;
        _state.hsync_count = 0;
        if(_state.vsync_count != 0) {
            --_state.vsync_count;
        }
        if(_state.vsync_delay != 0) {
            if(--_state.vsync_delay == 0) {
                _state.vsync_count = StateTraits::VSYNC_WIDTH;
                StateTraits::next_field(_state);
            }
        }
    };

    auto on_falling_edge = [&]() -> void
    {
        _state.hsync = 0;
        if(_state.hsync_blank != 0) {
            _state.hsync_blank = 0;
            StateTraits::next_line(_state);
        }
        if(++_state.r52 == 52) {
            _state.r52 = 0;
            _interface.vga_raise_int(*this, 0);
        }
        if(_state.r02 != 0) {
            if(--_state.r02 == 0) {
                if(_state.r52 >= 32) {
                    _interface.vga_raise_int(*this, 0);
                }
                _state.r52 = 0;
            }
        }
    };

    if(hsync != 0) {
        on_rising_edge();
    }
    else {
        on_falling_edge();
    }
}

auto Instance::assert_vsync(uint8_t vsync) -> void
{
    auto on_rising_edge = [&]() -> void
    {
        _state.vsync_delay = StateTraits::VSYNC_DELAY;
        _state.r02         = 2;
    };

    auto on_falling_edge = [&]() -> void
    {
    };

    if(vsync != 0) {
        on_rising_edge();
    }
    else {
        on_falling_edge();
    }
}

auto Instance::assert_cell(const uint8_t enabled, const uint8_t byte0, const uint8_t byte1) -> void
{
    if((_state.beam_x < FRAME_CELLS) && (_state.beam_y < FRAME_LINES)) {
        Cell& cell(_state.frame[_state.frame_id].cell[_state.beam_y][_state.beam_x]);
        cell.byte0 = byte0;
        cell.byte1 = byte1;
        cell.flags = (_state.mode & CELL_MODE)
                   | (enabled != 0 ? CELL_DISPLAY : 0x00)
                   | (((_state.hsync_blank != 0) || (_state.vsync_count != 0)) ? CELL_BLANK : 0x00);
    }
    if(++_state.beam_x >= StateTraits::BEAM_XMAX) {
        StateTraits::next_line(_state);
    }
}

auto Instance::clear_frames() -> void
{
    StateTraits::clear_frames(_state);
}

}

// ---------------------------------------------------------------------------
// End-Of-File
// ---------------------------------------------------------------------------
