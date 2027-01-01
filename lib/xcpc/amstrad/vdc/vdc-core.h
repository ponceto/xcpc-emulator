/*
 * vdc-core.h - Copyright (c) 2001-2026 - Olivier Poncet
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
#ifndef __XCPC_VDC_CORE_H__
#define __XCPC_VDC_CORE_H__

// ---------------------------------------------------------------------------
// forward declarations
// ---------------------------------------------------------------------------

namespace vdc {

struct State;
class  Instance;
class  Interface;

}

// ---------------------------------------------------------------------------
// vdc::State
// ---------------------------------------------------------------------------

namespace vdc {

struct State
{
    struct
    {
        uint8_t addr;
        uint8_t data[18];
    } caps;
    struct
    {
        uint8_t addr;
        uint8_t data[18];
    } mask;
    union
    {
        struct
        {
            uint8_t addr;
            uint8_t data[18];
        } array;
        struct
        {
            uint8_t address_register;
            uint8_t horizontal_total;
            uint8_t horizontal_displayed;
            uint8_t horizontal_sync_position;
            uint8_t sync_width;
            uint8_t vertical_total;
            uint8_t vertical_total_adjust;
            uint8_t vertical_displayed;
            uint8_t vertical_sync_position;
            uint8_t interlace_mode_and_skew;
            uint8_t maximum_scanline_address;
            uint8_t cursor_start;
            uint8_t cursor_end;
            uint8_t start_address_high;
            uint8_t start_address_low;
            uint8_t cursor_high;
            uint8_t cursor_low;
            uint8_t light_pen_high;
            uint8_t light_pen_low;
        } named;
    } regs;
    struct
    {
        uint8_t  hcc; /* horizontal char counter */
        uint8_t  hce; /* horizontal char end     */
        uint8_t  vcc; /* vertical char counter   */
        uint8_t  slc; /* scanline counter        */
        uint8_t  vac; /* vertical adjust counter */
        uint8_t  vae; /* vertical adjust enable  */
        uint8_t  hsc; /* horizontal sync counter */
        uint8_t  vsc; /* vertical sync counter   */
        uint8_t  vde; /* vertical display enable */
        uint8_t  vsm; /* vertical sync match     */
        uint8_t  sae; /* start address enable    */
        uint8_t  fpe; /* frame parity enable     */
        uint8_t  fpb; /* frame parity bit        */
        uint8_t  hsync_signal;
        uint8_t  vsync_signal;
        uint16_t mar; /* memory address of row   */
        uint16_t mal; /* memory address of line  */
    } core;
};

}

// ---------------------------------------------------------------------------
// vdc::Instance
// ---------------------------------------------------------------------------

namespace vdc {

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

    auto get_status() -> uint8_t;

    auto set_index(uint8_t index) -> uint8_t;

    auto get_value(uint8_t value) -> uint8_t;

    auto set_value(uint8_t value) -> uint8_t;

    auto operator->() -> State*
    {
        return &_state;
    }

protected: // protected data
    Interface& _interface;
    State      _state;
};

}

// ---------------------------------------------------------------------------
// vdc::Interface
// ---------------------------------------------------------------------------

namespace vdc {

class Interface
{
public: // public interface
    Interface() = default;

    Interface(const Interface&) = default;

    Interface& operator=(const Interface&) = default;

    virtual ~Interface() = default;

    virtual auto vdc_hsync(Instance& instance, uint8_t hsync) -> uint8_t = 0;

    virtual auto vdc_vsync(Instance& instance, uint8_t vsync) -> uint8_t = 0;
};

}

// ---------------------------------------------------------------------------
// End-Of-File
// ---------------------------------------------------------------------------

#endif /* __XCPC_VDC_CORE_H__ */
