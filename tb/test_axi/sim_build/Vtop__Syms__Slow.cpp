// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table implementation internals

#include "Vtop__pch.h"

Vtop__Syms::Vtop__Syms(VerilatedContext* contextp, const char* namep, Vtop* modelp)
    : VerilatedSyms{contextp}
    // Setup internal state of the Syms class
    , __Vm_modelp{modelp}
    // Setup top module instance
    , TOP{this, namep}
{
    // Check resources
    Verilated::stackCheck(260);
    // Setup sub module instances
    // Configure time unit / time precision
    _vm_contextp__->timeunit(-9);
    _vm_contextp__->timeprecision(-12);
    // Setup each module's pointers to their submodules
    // Setup each module's pointer back to symbol table (for public functions)
    TOP.__Vconfigure(true);
    // Setup scopes
    __Vscopep_TOP = new VerilatedScope{this, "TOP", "TOP", "<null>", 0, VerilatedScope::SCOPE_OTHER};
    __Vscopep_axi_lite_slave = new VerilatedScope{this, "axi_lite_slave", "axi_lite_slave", "axi_lite_slave", -9, VerilatedScope::SCOPE_MODULE};
    // Set up scope hierarchy
    __Vhier.add(0, __Vscopep_axi_lite_slave);
    // Setup export functions - final: 0
    // Setup export functions - final: 1
    // Setup public variables
    __Vscopep_TOP->varInsert("clk", &(TOP.clk), false, VLVT_UINT8, VLVD_IN|VLVF_PUB_RW, 0, 0);
    __Vscopep_TOP->varInsert("ctrl_start", &(TOP.ctrl_start), false, VLVT_UINT8, VLVD_OUT|VLVF_PUB_RW, 0, 0);
    __Vscopep_TOP->varInsert("img_wr_addr", &(TOP.img_wr_addr), false, VLVT_UINT16, VLVD_OUT|VLVF_PUB_RW, 0, 1 ,9,0);
    __Vscopep_TOP->varInsert("img_wr_data", &(TOP.img_wr_data), false, VLVT_UINT8, VLVD_OUT|VLVF_PUB_RW, 0, 1 ,7,0);
    __Vscopep_TOP->varInsert("img_wr_en", &(TOP.img_wr_en), false, VLVT_UINT8, VLVD_OUT|VLVF_PUB_RW, 0, 0);
    __Vscopep_TOP->varInsert("result_class", &(TOP.result_class), false, VLVT_UINT8, VLVD_IN|VLVF_PUB_RW, 0, 1 ,3,0);
    __Vscopep_TOP->varInsert("rst", &(TOP.rst), false, VLVT_UINT8, VLVD_IN|VLVF_PUB_RW, 0, 0);
    __Vscopep_TOP->varInsert("s_araddr", &(TOP.s_araddr), false, VLVT_UINT8, VLVD_IN|VLVF_PUB_RW, 0, 1 ,3,0);
    __Vscopep_TOP->varInsert("s_arready", &(TOP.s_arready), false, VLVT_UINT8, VLVD_OUT|VLVF_PUB_RW, 0, 0);
    __Vscopep_TOP->varInsert("s_arvalid", &(TOP.s_arvalid), false, VLVT_UINT8, VLVD_IN|VLVF_PUB_RW, 0, 0);
    __Vscopep_TOP->varInsert("s_awaddr", &(TOP.s_awaddr), false, VLVT_UINT8, VLVD_IN|VLVF_PUB_RW, 0, 1 ,3,0);
    __Vscopep_TOP->varInsert("s_awready", &(TOP.s_awready), false, VLVT_UINT8, VLVD_OUT|VLVF_PUB_RW, 0, 0);
    __Vscopep_TOP->varInsert("s_awvalid", &(TOP.s_awvalid), false, VLVT_UINT8, VLVD_IN|VLVF_PUB_RW, 0, 0);
    __Vscopep_TOP->varInsert("s_bready", &(TOP.s_bready), false, VLVT_UINT8, VLVD_IN|VLVF_PUB_RW, 0, 0);
    __Vscopep_TOP->varInsert("s_bresp", &(TOP.s_bresp), false, VLVT_UINT8, VLVD_OUT|VLVF_PUB_RW, 0, 1 ,1,0);
    __Vscopep_TOP->varInsert("s_bvalid", &(TOP.s_bvalid), false, VLVT_UINT8, VLVD_OUT|VLVF_PUB_RW, 0, 0);
    __Vscopep_TOP->varInsert("s_rdata", &(TOP.s_rdata), false, VLVT_UINT32, VLVD_OUT|VLVF_PUB_RW, 0, 1 ,31,0);
    __Vscopep_TOP->varInsert("s_rready", &(TOP.s_rready), false, VLVT_UINT8, VLVD_IN|VLVF_PUB_RW, 0, 0);
    __Vscopep_TOP->varInsert("s_rresp", &(TOP.s_rresp), false, VLVT_UINT8, VLVD_OUT|VLVF_PUB_RW, 0, 1 ,1,0);
    __Vscopep_TOP->varInsert("s_rvalid", &(TOP.s_rvalid), false, VLVT_UINT8, VLVD_OUT|VLVF_PUB_RW, 0, 0);
    __Vscopep_TOP->varInsert("s_wdata", &(TOP.s_wdata), false, VLVT_UINT32, VLVD_IN|VLVF_PUB_RW, 0, 1 ,31,0);
    __Vscopep_TOP->varInsert("s_wready", &(TOP.s_wready), false, VLVT_UINT8, VLVD_OUT|VLVF_PUB_RW, 0, 0);
    __Vscopep_TOP->varInsert("s_wvalid", &(TOP.s_wvalid), false, VLVT_UINT8, VLVD_IN|VLVF_PUB_RW, 0, 0);
    __Vscopep_TOP->varInsert("status_busy", &(TOP.status_busy), false, VLVT_UINT8, VLVD_IN|VLVF_PUB_RW, 0, 0);
    __Vscopep_TOP->varInsert("status_done", &(TOP.status_done), false, VLVT_UINT8, VLVD_IN|VLVF_PUB_RW, 0, 0);
    __Vscopep_axi_lite_slave->varInsert("clk", &(TOP.axi_lite_slave__DOT__clk), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_axi_lite_slave->varInsert("ctrl_start", &(TOP.axi_lite_slave__DOT__ctrl_start), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_axi_lite_slave->varInsert("done_latch", &(TOP.axi_lite_slave__DOT__done_latch), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_axi_lite_slave->varInsert("img_wr_addr", &(TOP.axi_lite_slave__DOT__img_wr_addr), false, VLVT_UINT16, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,9,0);
    __Vscopep_axi_lite_slave->varInsert("img_wr_data", &(TOP.axi_lite_slave__DOT__img_wr_data), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,7,0);
    __Vscopep_axi_lite_slave->varInsert("img_wr_en", &(TOP.axi_lite_slave__DOT__img_wr_en), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_axi_lite_slave->varInsert("result_class", &(TOP.axi_lite_slave__DOT__result_class), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,3,0);
    __Vscopep_axi_lite_slave->varInsert("rst", &(TOP.axi_lite_slave__DOT__rst), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_axi_lite_slave->varInsert("s_araddr", &(TOP.axi_lite_slave__DOT__s_araddr), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,3,0);
    __Vscopep_axi_lite_slave->varInsert("s_arready", &(TOP.axi_lite_slave__DOT__s_arready), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_axi_lite_slave->varInsert("s_arvalid", &(TOP.axi_lite_slave__DOT__s_arvalid), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_axi_lite_slave->varInsert("s_awaddr", &(TOP.axi_lite_slave__DOT__s_awaddr), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,3,0);
    __Vscopep_axi_lite_slave->varInsert("s_awready", &(TOP.axi_lite_slave__DOT__s_awready), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_axi_lite_slave->varInsert("s_awvalid", &(TOP.axi_lite_slave__DOT__s_awvalid), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_axi_lite_slave->varInsert("s_bready", &(TOP.axi_lite_slave__DOT__s_bready), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_axi_lite_slave->varInsert("s_bresp", &(TOP.axi_lite_slave__DOT__s_bresp), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,1,0);
    __Vscopep_axi_lite_slave->varInsert("s_bvalid", &(TOP.axi_lite_slave__DOT__s_bvalid), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_axi_lite_slave->varInsert("s_rdata", &(TOP.axi_lite_slave__DOT__s_rdata), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,31,0);
    __Vscopep_axi_lite_slave->varInsert("s_rready", &(TOP.axi_lite_slave__DOT__s_rready), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_axi_lite_slave->varInsert("s_rresp", &(TOP.axi_lite_slave__DOT__s_rresp), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,1,0);
    __Vscopep_axi_lite_slave->varInsert("s_rvalid", &(TOP.axi_lite_slave__DOT__s_rvalid), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_axi_lite_slave->varInsert("s_wdata", &(TOP.axi_lite_slave__DOT__s_wdata), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,31,0);
    __Vscopep_axi_lite_slave->varInsert("s_wready", &(TOP.axi_lite_slave__DOT__s_wready), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_axi_lite_slave->varInsert("s_wvalid", &(TOP.axi_lite_slave__DOT__s_wvalid), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_axi_lite_slave->varInsert("status_busy", &(TOP.axi_lite_slave__DOT__status_busy), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_axi_lite_slave->varInsert("status_done", &(TOP.axi_lite_slave__DOT__status_done), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
}

Vtop__Syms::~Vtop__Syms() {
    // Tear down scope hierarchy
    __Vhier.remove(0, __Vscopep_axi_lite_slave);
    // Clear keys from hierarchy map after values have been removed
    __Vhier.clear();
    // Tear down scopes
    VL_DO_CLEAR(delete __Vscopep_TOP, __Vscopep_TOP = nullptr);
    VL_DO_CLEAR(delete __Vscopep_axi_lite_slave, __Vscopep_axi_lite_slave = nullptr);
    // Tear down sub module instances
}
