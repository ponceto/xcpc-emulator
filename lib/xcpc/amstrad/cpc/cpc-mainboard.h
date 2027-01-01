/*
 * cpc-mainboard.h - Copyright (c) 2001-2026 - Olivier Poncet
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
#ifndef __XCPC_CPC_MAINBOARD_H__
#define __XCPC_CPC_MAINBOARD_H__

#include <xcpc/amstrad/cpc/cpc-settings.h>
#include <xcpc/amstrad/dpy/dpy-core.h>
#include <xcpc/amstrad/kbd/kbd-core.h>
#include <xcpc/amstrad/cpu/cpu-core.h>
#include <xcpc/amstrad/vga/vga-core.h>
#include <xcpc/amstrad/vdc/vdc-core.h>
#include <xcpc/amstrad/ppi/ppi-core.h>
#include <xcpc/amstrad/psg/psg-core.h>
#include <xcpc/amstrad/fdc/fdc-core.h>
#include <xcpc/amstrad/mem/mem-core.h>
#include <xcpc/formats/cdt/cdt-format.h>
#include <xcpc/formats/dsk/dsk-format.h>
#include <xcpc/formats/sna/sna-format.h>

// ---------------------------------------------------------------------------
// forward declarations
// ---------------------------------------------------------------------------

namespace cpc {

using TimeVal   = struct timeval;
using RenderFunc = void (*)(Mainboard*);

}

// ---------------------------------------------------------------------------
// cpc::Mainboard
// ---------------------------------------------------------------------------

namespace cpc {

class Mainboard final
    : public xcpc::Mainboard
    , public AudioProcessor
    , private dpy::Interface
    , private kbd::Interface
    , private cpu::Interface
    , private vga::Interface
    , private vdc::Interface
    , private ppi::Interface
    , private psg::Interface
    , private fdc::Interface
    , private mem::Interface
{
public: // public interface
    Mainboard(Machine& machine);

    Mainboard(Machine& machine, const Settings& settings);

    Mainboard(Mainboard&&) = delete;

    Mainboard(const Mainboard&) = delete;

    Mainboard& operator=(Mainboard&&) = delete;

    Mainboard& operator=(const Mainboard&) = delete;

    virtual ~Mainboard();

    virtual auto play() -> void override final;

    virtual auto pause() -> void override final;

    virtual auto reset() -> void override final;

    virtual auto clock() -> void override final;

public: // public interface
    auto load_snapshot(const std::string& filename) -> void;

    auto save_snapshot(const std::string& filename) -> void;

    auto create_disk_into_drive0(const std::string& filename) -> void;

    auto insert_disk_into_drive0(const std::string& filename) -> void;

    auto remove_disk_from_drive0() -> void;

    auto create_disk_into_drive1(const std::string& filename) -> void;

    auto insert_disk_into_drive1(const std::string& filename) -> void;

    auto remove_disk_from_drive1() -> void;

    auto set_parameterb(const std::string& parameter, bool value) -> void;

    auto set_parameteri(const std::string& parameter, int value) -> void;

    auto set_parameterf(const std::string& parameter, float value) -> void;

    auto set_company_name(const std::string& company_name) -> void;

    auto set_machine_type(const std::string& machine_type) -> void;

    auto set_monitor_type(const std::string& monitor_type) -> void;

    auto set_refresh_rate(const std::string& refresh_rate) -> void;

    auto set_keyboard_type(const std::string& keyboard_type) -> void;

    auto set_renderer_type(const std::string& renderer_type) -> void;

    auto get_company_name() const -> std::string;

    auto get_machine_type() const -> std::string;

    auto get_memory_size() const -> std::string;

    auto get_monitor_type() const -> std::string;

    auto get_refresh_rate() const -> std::string;

    auto get_keyboard_type() const -> std::string;

    auto get_renderer_type() const -> std::string;

    auto get_drive0_filename() const -> std::string;

    auto get_drive1_filename() const -> std::string;

    auto get_drive0_active() const -> bool;

    auto get_drive1_active() const -> bool;

    auto get_system_info() const -> std::string;

    auto get_statistics() const -> std::string;

    auto get_volume() const -> float;

public: // backend interface
    auto on_reset(Event& event) -> unsigned long;

    auto on_clock(Event& event) -> unsigned long;

    auto on_create_window(Event& event) -> unsigned long;

    auto on_delete_window(Event& event) -> unsigned long;

    auto on_resize_window(Event& event) -> unsigned long;

    auto on_expose_window(Event& event) -> unsigned long;

    auto on_key_press(Event& event) -> unsigned long;

    auto on_key_release(Event& event) -> unsigned long;

    auto on_button_press(Event& event) -> unsigned long;

    auto on_button_release(Event& event) -> unsigned long;

    auto on_motion_notify(Event& event) -> unsigned long;

public: // public types
    static constexpr uint32_t FLAG_RESET  = 0x01;
    static constexpr uint32_t FLAG_PAUSE  = 0x02;
    static constexpr uint32_t SND_BUFSIZE = 16384;
    static constexpr uint32_t SND_LATENCY = 40; /* in ms */
    static constexpr uint32_t INT_LATENCY = 4;  /* in t-states */

    struct Setup
    {
        CompanyName  company_name;
        MachineType  machine_type;
        MonitorType  monitor_type;
        RefreshRate  refresh_rate;
        KeyboardType keyboard_type;
        MemorySize   memory_size;
        RendererType renderer_type;
        uint32_t     speedup;
        bool         xshm;
        bool         crt_emulation;
    };

    struct Stats
    {
        unsigned int frame_count;
        unsigned int frame_drawn;
        char         buffer[256];
    };

    struct Clock
    {
        TimeVal currtime;
        TimeVal deadline;
        TimeVal proftime;
    };

    struct Funcs
    {
        RenderFunc render_func;
    };

    struct State
    {
        uint32_t cpc_flags;   /* cpc flags                 */
        uint32_t cpc_clock;   /* cpc clock                 */
        uint32_t cpc_ticks;   /* cpc ticks                 */
        uint32_t cpu_clock;   /* cpu clock                 */
        uint32_t cpu_ticks;   /* cpu ticks                 */
        uint32_t cpu_bus_pos; /* cpu bus position          */
        uint32_t cpu_bus_ref; /* cpu bus reference         */
        uint32_t cpu_out_cnt; /* cpu output countdown      */
        uint16_t cpu_out_prt; /* cpu output port           */
        uint8_t  cpu_out_val; /* cpu output value          */
        uint32_t cpu_int_cnt; /* cpu interrupt countdown   */
        uint32_t vdc_clock;   /* vdc clock                 */
        uint32_t vdc_ticks;   /* vdc ticks                 */
        uint32_t psg_clock;   /* psg clock                 */
        uint32_t psg_ticks;   /* psg ticks                 */
        uint32_t fdc_clock;   /* fdc clock                 */
        uint32_t fdc_ticks;   /* fdc ticks                 */
        uint32_t snd_clock;   /* snd clock                 */
        uint32_t snd_ticks;   /* snd ticks                 */
        uint8_t  vdc_hsync;   /* display hsync signal      */
        uint8_t  vdc_vsync;   /* display vsync signal      */
        uint8_t  lnk_lk1;     /* manufacturer id bit1      */
        uint8_t  lnk_lk2;     /* manufacturer id bit2      */
        uint8_t  lnk_lk3;     /* manufacturer id bit3      */
        uint8_t  lnk_lk4;     /* screen refresh rate       */
        uint8_t  exp_busy;    /* expansion absent/present  */
        uint8_t  prt_busy;    /* printer busy/ready        */
        uint8_t  psg_data;    /* psg data latch            */
        uint8_t  psg_bdir;    /* psg bdir signal           */
        uint8_t  psg_bc1;     /* psg bc1 signal            */
        uint8_t  psg_bc2;     /* psg bc2 signal            */
        uint8_t  cas_motor;   /* cassette motor            */
        uint8_t  cas_sound;   /* cassette sound            */
        uint8_t  cas_rd_data; /* cassette read data        */
        uint8_t  cas_wr_data; /* cassette write data       */
        uint8_t  ram_conf;    /* ram configuration         */
        uint8_t  rom_conf;    /* rom configuration         */
        uint8_t* pal_rd[4];   /* pal ram/rom read banking  */
        uint8_t* pal_wr[4];   /* pal ram/rom write banking */
    };

    struct Audio
    {
        float    channel0[SND_BUFSIZE];
        float    channel1[SND_BUFSIZE];
        float    channel2[SND_BUFSIZE];
        float    volume;
        uint32_t rd_index;
        uint32_t wr_index;
        float    dcb_input[2];
        float    dcb_output[2];
        float    acc0;
        float    acc1;
        float    acc2;
        uint32_t acc_count;
        uint32_t lat_level;
        uint32_t lat_count;
    };

    struct Video
    {
        uint32_t frame_rate;
        uint32_t frame_time;
    };

private: // private interface
    auto configure(const Settings& settings) -> void;
    auto load_lower_rom(const std::string& filename) -> void;
    auto load_upper_rom(const std::string& filename) -> void;
    auto load_expansion(const std::string& filename, const int index) -> void;
    auto load_cpc(sna::Snapshot& snapshot) -> void;
    auto save_cpc(sna::Snapshot& snapshot) -> void;

    auto write_output(uint16_t port, uint8_t data) -> void;
    auto flush_output() -> void;
    auto flush_interrupt() -> void;

    auto update_vga() -> void;
    auto update_pal() -> void;
    auto update_stats() -> void;
    auto render_08bpp() -> void;
    auto render_16bpp() -> void;
    auto render_32bpp() -> void;
    auto render_rgba() -> void;

public: // audio interface
    virtual void process(const void* input, void* output, const uint32_t count) override final;

private: // cpu interface
    virtual auto cpu_mreq_m1(cpu::Instance& instance, uint16_t addr, uint8_t data) -> uint8_t override final;
    virtual auto cpu_mreq_rd(cpu::Instance& instance, uint16_t addr, uint8_t data) -> uint8_t override final;
    virtual auto cpu_mreq_wr(cpu::Instance& instance, uint16_t addr, uint8_t data) -> uint8_t override final;
    virtual auto cpu_iorq_m1(cpu::Instance& instance, uint16_t port, uint8_t data) -> uint8_t override final;
    virtual auto cpu_iorq_rd(cpu::Instance& instance, uint16_t port, uint8_t data) -> uint8_t override final;
    virtual auto cpu_iorq_wr(cpu::Instance& instance, uint16_t port, uint8_t data) -> uint8_t override final;
    virtual auto cpu_advance_bus(cpu::Instance& instance, uint32_t t_states) -> void override final;

private: // vga interface
    virtual auto vga_raise_nmi(vga::Instance& instance, uint8_t value) -> uint8_t override final;
    virtual auto vga_raise_int(vga::Instance& instance, uint8_t value) -> uint8_t override final;
    virtual auto vga_setup_ram(vga::Instance& instance, uint8_t value) -> uint8_t override final;
    virtual auto vga_setup_rom(vga::Instance& instance, uint8_t value) -> uint8_t override final;
    virtual auto vga_setup_rmr(vga::Instance& instance, uint8_t value) -> uint8_t override final;

private: // vdc interface
    virtual auto vdc_hsync(vdc::Instance& instance, uint8_t hsync) -> uint8_t override final;
    virtual auto vdc_vsync(vdc::Instance& instance, uint8_t vsync) -> uint8_t override final;

private: // ppi interface
    virtual auto ppi_port_a_rd(ppi::Instance& instance, uint8_t data) -> uint8_t override final;
    virtual auto ppi_port_a_wr(ppi::Instance& instance, uint8_t data) -> uint8_t override final;
    virtual auto ppi_port_b_rd(ppi::Instance& instance, uint8_t data) -> uint8_t override final;
    virtual auto ppi_port_b_wr(ppi::Instance& instance, uint8_t data) -> uint8_t override final;
    virtual auto ppi_port_c_rd(ppi::Instance& instance, uint8_t data) -> uint8_t override final;
    virtual auto ppi_port_c_wr(ppi::Instance& instance, uint8_t data) -> uint8_t override final;

private: // psg interface
    virtual auto psg_port_a_rd(psg::Instance& instance, uint8_t data) -> uint8_t override final;
    virtual auto psg_port_a_wr(psg::Instance& instance, uint8_t data) -> uint8_t override final;
    virtual auto psg_port_b_rd(psg::Instance& instance, uint8_t data) -> uint8_t override final;
    virtual auto psg_port_b_wr(psg::Instance& instance, uint8_t data) -> uint8_t override final;

private: // private data
    Machine&       _machine;
    Setup          _setup;
    Stats          _stats;
    Clock          _clock;
    Funcs          _funcs;
    State          _state;
    Audio          _audio;
    Video          _video;
    dpy::Instance* _dpy;
    kbd::Instance* _kbd;
    cpu::Instance* _cpu;
    vga::Instance* _vga;
    vdc::Instance* _vdc;
    ppi::Instance* _ppi;
    psg::Instance* _psg;
    fdc::Instance* _fdc;
    mem::Instance* _ram[8];
    mem::Instance* _rom[2];
    mem::Instance* _exp[256];
};

}

// ---------------------------------------------------------------------------
// End-Of-File
// ---------------------------------------------------------------------------

#endif /* __XCPC_CPC_MAINBOARD_H__ */
