// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtop.h for the primary calling header

#ifndef VERILATED_VTOP___024ROOT_H_
#define VERILATED_VTOP___024ROOT_H_  // guard

#include "verilated.h"


class Vtop__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtop___024root final {
  public:

    // DESIGN SPECIFIC STATE
    VL_IN8(clk,0,0);
    VL_IN8(rst,0,0);
    VL_IN8(s_awaddr,3,0);
    VL_IN8(s_awvalid,0,0);
    VL_OUT8(s_awready,0,0);
    VL_IN8(s_wvalid,0,0);
    VL_OUT8(s_wready,0,0);
    VL_OUT8(s_bresp,1,0);
    VL_OUT8(s_bvalid,0,0);
    VL_IN8(s_bready,0,0);
    VL_IN8(s_araddr,3,0);
    VL_IN8(s_arvalid,0,0);
    VL_OUT8(s_arready,0,0);
    VL_OUT8(s_rresp,1,0);
    VL_OUT8(s_rvalid,0,0);
    VL_IN8(s_rready,0,0);
    VL_OUT8(ctrl_start,0,0);
    VL_IN8(status_done,0,0);
    VL_IN8(status_busy,0,0);
    VL_IN8(result_class,3,0);
    VL_OUT8(img_wr_en,0,0);
    VL_OUT8(img_wr_data,7,0);
    CData/*0:0*/ axi_lite_slave__DOT__clk;
    CData/*0:0*/ axi_lite_slave__DOT__rst;
    CData/*3:0*/ axi_lite_slave__DOT__s_awaddr;
    CData/*0:0*/ axi_lite_slave__DOT__s_awvalid;
    CData/*0:0*/ axi_lite_slave__DOT__s_awready;
    CData/*0:0*/ axi_lite_slave__DOT__s_wvalid;
    CData/*0:0*/ axi_lite_slave__DOT__s_wready;
    CData/*1:0*/ axi_lite_slave__DOT__s_bresp;
    CData/*0:0*/ axi_lite_slave__DOT__s_bvalid;
    CData/*0:0*/ axi_lite_slave__DOT__s_bready;
    CData/*3:0*/ axi_lite_slave__DOT__s_araddr;
    CData/*0:0*/ axi_lite_slave__DOT__s_arvalid;
    CData/*0:0*/ axi_lite_slave__DOT__s_arready;
    CData/*1:0*/ axi_lite_slave__DOT__s_rresp;
    CData/*0:0*/ axi_lite_slave__DOT__s_rvalid;
    CData/*0:0*/ axi_lite_slave__DOT__s_rready;
    CData/*0:0*/ axi_lite_slave__DOT__ctrl_start;
    CData/*0:0*/ axi_lite_slave__DOT__status_done;
    CData/*0:0*/ axi_lite_slave__DOT__status_busy;
    CData/*3:0*/ axi_lite_slave__DOT__result_class;
    CData/*0:0*/ axi_lite_slave__DOT__img_wr_en;
    CData/*7:0*/ axi_lite_slave__DOT__img_wr_data;
    CData/*0:0*/ axi_lite_slave__DOT__done_latch;
    CData/*0:0*/ __VstlFirstIteration;
    CData/*0:0*/ __VstlPhaseResult;
    CData/*0:0*/ __VicoFirstIteration;
    CData/*0:0*/ __VicoPhaseResult;
    CData/*0:0*/ __Vtrigprevexpr___TOP__axi_lite_slave__DOT__clk__0;
    CData/*0:0*/ __VactPhaseResult;
    CData/*0:0*/ __VnbaPhaseResult;
    VL_OUT16(img_wr_addr,9,0);
    SData/*9:0*/ axi_lite_slave__DOT__img_wr_addr;
    VL_IN(s_wdata,31,0);
    VL_OUT(s_rdata,31,0);
    IData/*31:0*/ axi_lite_slave__DOT__s_wdata;
    IData/*31:0*/ axi_lite_slave__DOT__s_rdata;
    IData/*31:0*/ __VactIterCount;
    VlUnpacked<QData/*63:0*/, 1> __VstlTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VicoTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vtop__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vtop___024root(Vtop__Syms* symsp, const char* namep);
    ~Vtop___024root();
    VL_UNCOPYABLE(Vtop___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
