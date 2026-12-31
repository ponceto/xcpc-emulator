/*
 * vga-core.h - Copyright (c) 2001-2026 - Olivier Poncet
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
#ifndef __XCPC_VGA_CORE_H__
#define __XCPC_VGA_CORE_H__

// ---------------------------------------------------------------------------
// forward declarations
// ---------------------------------------------------------------------------

namespace vga {

struct State;
class  Instance;
class  Interface;

}

// ---------------------------------------------------------------------------
// vga::Colormap
// ---------------------------------------------------------------------------

namespace vga {

struct Colormap
{
    uint32_t pixel0[32];
    uint32_t pixel1[32];
};

}

// ---------------------------------------------------------------------------
// vga::Cell
// ---------------------------------------------------------------------------

namespace vga {

struct Cell
{
    uint8_t byte0;
    uint8_t byte1;
    uint8_t flags;
};

}

// ---------------------------------------------------------------------------
// vga::InkEvent
// ---------------------------------------------------------------------------

namespace vga {

struct InkEvent
{
    uint16_t y;
    uint8_t  x;
    uint8_t  pen;
    uint8_t  ink;
};

}

// ---------------------------------------------------------------------------
// vga::Frame
// ---------------------------------------------------------------------------

namespace vga {

struct Frame
{
    uint16_t height;
    uint16_t events;
    uint8_t  ink[17];
    InkEvent event[8192];
    Cell     cell[384][64];
};

}

// ---------------------------------------------------------------------------
// vga::State
// ---------------------------------------------------------------------------

namespace vga {

struct State
{
    uint8_t  pen;
    uint8_t  ink[17];
    uint8_t  rmr;
    uint8_t  mode;
    uint8_t  r52;
    uint8_t  r02;
    uint8_t  hsync;
    uint8_t  hsync_count;
    uint8_t  hsync_blank;
    uint8_t  vsync_delay;
    uint8_t  vsync_count;
    uint16_t beam_x;
    uint16_t beam_y;
    int16_t  beam_phase;
    uint8_t  frame_id;
    uint8_t  mode0[256];
    uint8_t  mode1[256];
    uint8_t  mode2[256];
    uint8_t  mode3[256];
    Colormap colormap;
    Frame    frame[2];
};

}

// ---------------------------------------------------------------------------
// vga::Instance
// ---------------------------------------------------------------------------

namespace vga {

class Instance
{
public: // public interface
    Instance(Interface& interface);

    Instance(Instance&&) = delete;

    Instance(const Instance&) = delete;

    Instance& operator=(Instance&&) = delete;

    Instance& operator=(const Instance&) = delete;

    virtual ~Instance();

    auto reset() -> void;

    auto clock() -> void;

    auto get_value(uint8_t value) -> uint8_t;

    auto set_value(uint8_t value) -> uint8_t;

    auto ack_interrupt() -> void;

    auto assert_hsync(uint8_t hsync) -> void;

    auto assert_vsync(uint8_t hsync) -> void;

    auto assert_cell(const uint8_t enabled, const uint8_t byte0, const uint8_t byte1) -> void;

    auto clear_frames() -> void;

    auto operator->() -> State*
    {
        return &_state;
    }

public: // public types
    static constexpr int     FRAME_LINES  =  384;
    static constexpr int     FRAME_CELLS  =   64;
    static constexpr int     FRAME_EVENTS = 8192;
    static constexpr uint8_t CELL_MODE    = 0x03;
    static constexpr uint8_t CELL_DISPLAY = 0x04;
    static constexpr uint8_t CELL_BLANK   = 0x08;
    static constexpr uint8_t PEN_BORDER   = 0x10;
    static constexpr uint8_t INK_BLACK    = 0x14;

protected: // protected data
    Interface& _interface;
    State      _state;
};

}

// ---------------------------------------------------------------------------
// vga::Interface
// ---------------------------------------------------------------------------

namespace vga {

class Interface
{
public: // public interface
    Interface() = default;

    Interface(const Interface&) = default;

    Interface& operator=(const Interface&) = default;

    virtual ~Interface() = default;

    virtual auto vga_raise_nmi(Instance& instance, uint8_t value) -> uint8_t = 0;

    virtual auto vga_raise_int(Instance& instance, uint8_t value) -> uint8_t = 0;

    virtual auto vga_setup_ram(Instance& instance, uint8_t value) -> uint8_t = 0;

    virtual auto vga_setup_rom(Instance& instance, uint8_t value) -> uint8_t = 0;

    virtual auto vga_setup_rmr(Instance& instance, uint8_t value) -> uint8_t = 0;
};

}

// ---------------------------------------------------------------------------
// End-Of-File
// ---------------------------------------------------------------------------

#endif /* __XCPC_VGA_CORE_H__ */
