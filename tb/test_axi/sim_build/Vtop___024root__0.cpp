// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtop.h for the primary calling header

#include "Vtop__pch.h"

void Vtop___024root___eval_triggers_vec__ico(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_triggers_vec__ico\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VicoTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[0U]) 
                                     | (IData)((IData)(vlSelfRef.__VicoFirstIteration)));
}

bool Vtop___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___trigger_anySet__ico\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        if (in[n]) {
            return (1U);
        }
        n = ((IData)(1U) + n);
    } while ((1U > n));
    return (0U);
}

void Vtop___024root___ico_sequent__TOP__0(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___ico_sequent__TOP__0\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.axi_lite_slave__DOT__clk = vlSelfRef.clk;
    vlSelfRef.axi_lite_slave__DOT__rst = vlSelfRef.rst;
    vlSelfRef.axi_lite_slave__DOT__s_awaddr = vlSelfRef.s_awaddr;
    vlSelfRef.axi_lite_slave__DOT__s_awvalid = vlSelfRef.s_awvalid;
    vlSelfRef.s_awready = vlSelfRef.axi_lite_slave__DOT__s_awready;
    vlSelfRef.axi_lite_slave__DOT__s_wdata = vlSelfRef.s_wdata;
    vlSelfRef.axi_lite_slave__DOT__s_wvalid = vlSelfRef.s_wvalid;
    vlSelfRef.s_wready = vlSelfRef.axi_lite_slave__DOT__s_wready;
    vlSelfRef.s_bresp = vlSelfRef.axi_lite_slave__DOT__s_bresp;
    vlSelfRef.s_bvalid = vlSelfRef.axi_lite_slave__DOT__s_bvalid;
    vlSelfRef.axi_lite_slave__DOT__s_bready = vlSelfRef.s_bready;
    vlSelfRef.axi_lite_slave__DOT__s_araddr = vlSelfRef.s_araddr;
    vlSelfRef.axi_lite_slave__DOT__s_arvalid = vlSelfRef.s_arvalid;
    vlSelfRef.s_arready = vlSelfRef.axi_lite_slave__DOT__s_arready;
    vlSelfRef.s_rdata = vlSelfRef.axi_lite_slave__DOT__s_rdata;
    vlSelfRef.s_rresp = vlSelfRef.axi_lite_slave__DOT__s_rresp;
    vlSelfRef.s_rvalid = vlSelfRef.axi_lite_slave__DOT__s_rvalid;
    vlSelfRef.axi_lite_slave__DOT__s_rready = vlSelfRef.s_rready;
    vlSelfRef.ctrl_start = vlSelfRef.axi_lite_slave__DOT__ctrl_start;
    vlSelfRef.axi_lite_slave__DOT__status_done = vlSelfRef.status_done;
    vlSelfRef.axi_lite_slave__DOT__status_busy = vlSelfRef.status_busy;
    vlSelfRef.axi_lite_slave__DOT__result_class = vlSelfRef.result_class;
    vlSelfRef.img_wr_en = vlSelfRef.axi_lite_slave__DOT__img_wr_en;
    vlSelfRef.img_wr_addr = vlSelfRef.axi_lite_slave__DOT__img_wr_addr;
    vlSelfRef.img_wr_data = vlSelfRef.axi_lite_slave__DOT__img_wr_data;
}

void Vtop___024root___eval_ico(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_ico\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VicoTriggered[0U])) {
        vlSelfRef.axi_lite_slave__DOT__clk = vlSelfRef.clk;
        vlSelfRef.axi_lite_slave__DOT__rst = vlSelfRef.rst;
        vlSelfRef.axi_lite_slave__DOT__s_awaddr = vlSelfRef.s_awaddr;
        vlSelfRef.axi_lite_slave__DOT__s_awvalid = vlSelfRef.s_awvalid;
        vlSelfRef.s_awready = vlSelfRef.axi_lite_slave__DOT__s_awready;
        vlSelfRef.axi_lite_slave__DOT__s_wdata = vlSelfRef.s_wdata;
        vlSelfRef.axi_lite_slave__DOT__s_wvalid = vlSelfRef.s_wvalid;
        vlSelfRef.s_wready = vlSelfRef.axi_lite_slave__DOT__s_wready;
        vlSelfRef.s_bresp = vlSelfRef.axi_lite_slave__DOT__s_bresp;
        vlSelfRef.s_bvalid = vlSelfRef.axi_lite_slave__DOT__s_bvalid;
        vlSelfRef.axi_lite_slave__DOT__s_bready = vlSelfRef.s_bready;
        vlSelfRef.axi_lite_slave__DOT__s_araddr = vlSelfRef.s_araddr;
        vlSelfRef.axi_lite_slave__DOT__s_arvalid = vlSelfRef.s_arvalid;
        vlSelfRef.s_arready = vlSelfRef.axi_lite_slave__DOT__s_arready;
        vlSelfRef.s_rdata = vlSelfRef.axi_lite_slave__DOT__s_rdata;
        vlSelfRef.s_rresp = vlSelfRef.axi_lite_slave__DOT__s_rresp;
        vlSelfRef.s_rvalid = vlSelfRef.axi_lite_slave__DOT__s_rvalid;
        vlSelfRef.axi_lite_slave__DOT__s_rready = vlSelfRef.s_rready;
        vlSelfRef.ctrl_start = vlSelfRef.axi_lite_slave__DOT__ctrl_start;
        vlSelfRef.axi_lite_slave__DOT__status_done 
            = vlSelfRef.status_done;
        vlSelfRef.axi_lite_slave__DOT__status_busy 
            = vlSelfRef.status_busy;
        vlSelfRef.axi_lite_slave__DOT__result_class 
            = vlSelfRef.result_class;
        vlSelfRef.img_wr_en = vlSelfRef.axi_lite_slave__DOT__img_wr_en;
        vlSelfRef.img_wr_addr = vlSelfRef.axi_lite_slave__DOT__img_wr_addr;
        vlSelfRef.img_wr_data = vlSelfRef.axi_lite_slave__DOT__img_wr_data;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtop___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

bool Vtop___024root___eval_phase__ico(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_phase__ico\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VicoExecute;
    // Body
    Vtop___024root___eval_triggers_vec__ico(vlSelf);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtop___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    __VicoExecute = Vtop___024root___trigger_anySet__ico(vlSelfRef.__VicoTriggered);
    if (__VicoExecute) {
        Vtop___024root___eval_ico(vlSelf);
    }
    return (__VicoExecute);
}

void Vtop___024root___eval_triggers_vec__act(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_triggers_vec__act\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                    ((IData)(vlSelfRef.axi_lite_slave__DOT__clk) 
                                                     & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__axi_lite_slave__DOT__clk__0)))));
    vlSelfRef.__Vtrigprevexpr___TOP__axi_lite_slave__DOT__clk__0 
        = vlSelfRef.axi_lite_slave__DOT__clk;
}

bool Vtop___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___trigger_anySet__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        if (in[n]) {
            return (1U);
        }
        n = ((IData)(1U) + n);
    } while ((1U > n));
    return (0U);
}

void Vtop___024root___nba_sequent__TOP__0(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__0\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __Vdly__axi_lite_slave__DOT__s_awready;
    __Vdly__axi_lite_slave__DOT__s_awready = 0;
    CData/*0:0*/ __Vdly__axi_lite_slave__DOT__s_wready;
    __Vdly__axi_lite_slave__DOT__s_wready = 0;
    CData/*0:0*/ __Vdly__axi_lite_slave__DOT__s_bvalid;
    __Vdly__axi_lite_slave__DOT__s_bvalid = 0;
    CData/*0:0*/ __Vdly__axi_lite_slave__DOT__s_arready;
    __Vdly__axi_lite_slave__DOT__s_arready = 0;
    CData/*0:0*/ __Vdly__axi_lite_slave__DOT__s_rvalid;
    __Vdly__axi_lite_slave__DOT__s_rvalid = 0;
    // Body
    __Vdly__axi_lite_slave__DOT__s_awready = vlSelfRef.axi_lite_slave__DOT__s_awready;
    __Vdly__axi_lite_slave__DOT__s_wready = vlSelfRef.axi_lite_slave__DOT__s_wready;
    __Vdly__axi_lite_slave__DOT__s_bvalid = vlSelfRef.axi_lite_slave__DOT__s_bvalid;
    __Vdly__axi_lite_slave__DOT__s_arready = vlSelfRef.axi_lite_slave__DOT__s_arready;
    __Vdly__axi_lite_slave__DOT__s_rvalid = vlSelfRef.axi_lite_slave__DOT__s_rvalid;
    __Vdly__axi_lite_slave__DOT__s_awready = ((1U & 
                                               (~ (IData)(vlSelfRef.axi_lite_slave__DOT__rst))) 
                                              && ((IData)(vlSelfRef.axi_lite_slave__DOT__s_awvalid) 
                                                  & (~ (IData)(vlSelfRef.axi_lite_slave__DOT__s_awready))));
    __Vdly__axi_lite_slave__DOT__s_wready = ((1U & 
                                              (~ (IData)(vlSelfRef.axi_lite_slave__DOT__rst))) 
                                             && ((IData)(vlSelfRef.axi_lite_slave__DOT__s_wvalid) 
                                                 & (~ (IData)(vlSelfRef.axi_lite_slave__DOT__s_wready))));
    if (vlSelfRef.axi_lite_slave__DOT__rst) {
        __Vdly__axi_lite_slave__DOT__s_bvalid = 0U;
        vlSelfRef.axi_lite_slave__DOT__s_bresp = 0U;
        vlSelfRef.axi_lite_slave__DOT__img_wr_en = 0U;
        vlSelfRef.axi_lite_slave__DOT__img_wr_addr = 0U;
        vlSelfRef.axi_lite_slave__DOT__img_wr_data = 0U;
        __Vdly__axi_lite_slave__DOT__s_arready = 0U;
        __Vdly__axi_lite_slave__DOT__s_rvalid = 0U;
        vlSelfRef.axi_lite_slave__DOT__s_rdata = 0U;
        vlSelfRef.axi_lite_slave__DOT__s_rresp = 0U;
        vlSelfRef.axi_lite_slave__DOT__done_latch = 0U;
        vlSelfRef.axi_lite_slave__DOT__ctrl_start = 0U;
    } else {
        if (((IData)(vlSelfRef.axi_lite_slave__DOT__s_bvalid) 
             & (IData)(vlSelfRef.axi_lite_slave__DOT__s_bready))) {
            __Vdly__axi_lite_slave__DOT__s_bvalid = 0U;
        }
        vlSelfRef.axi_lite_slave__DOT__img_wr_en = 0U;
        __Vdly__axi_lite_slave__DOT__s_arready = ((IData)(vlSelfRef.axi_lite_slave__DOT__s_arvalid) 
                                                  & (~ (IData)(vlSelfRef.axi_lite_slave__DOT__s_arready)));
        if (((IData)(vlSelfRef.axi_lite_slave__DOT__s_arvalid) 
             & (IData)(vlSelfRef.axi_lite_slave__DOT__s_arready))) {
            __Vdly__axi_lite_slave__DOT__s_rvalid = 1U;
            vlSelfRef.axi_lite_slave__DOT__s_rresp = 0U;
            vlSelfRef.axi_lite_slave__DOT__s_rdata 
                = ((0U == (IData)(vlSelfRef.axi_lite_slave__DOT__s_araddr))
                    ? 0U : ((4U == (IData)(vlSelfRef.axi_lite_slave__DOT__s_araddr))
                             ? (((IData)(vlSelfRef.axi_lite_slave__DOT__status_busy) 
                                 << 1U) | (IData)(vlSelfRef.axi_lite_slave__DOT__done_latch))
                             : ((8U == (IData)(vlSelfRef.axi_lite_slave__DOT__s_araddr))
                                 ? (IData)(vlSelfRef.axi_lite_slave__DOT__result_class)
                                 : 0U)));
        } else if (((IData)(vlSelfRef.axi_lite_slave__DOT__s_rvalid) 
                    & (IData)(vlSelfRef.axi_lite_slave__DOT__s_rready))) {
            __Vdly__axi_lite_slave__DOT__s_rvalid = 0U;
            vlSelfRef.axi_lite_slave__DOT__s_rdata = 0U;
        }
        if (vlSelfRef.axi_lite_slave__DOT__status_done) {
            vlSelfRef.axi_lite_slave__DOT__done_latch = 1U;
        }
        if (vlSelfRef.axi_lite_slave__DOT__ctrl_start) {
            vlSelfRef.axi_lite_slave__DOT__done_latch = 0U;
        }
        vlSelfRef.axi_lite_slave__DOT__ctrl_start = 0U;
        if (((((IData)(vlSelfRef.axi_lite_slave__DOT__s_awvalid) 
               & (IData)(vlSelfRef.axi_lite_slave__DOT__s_awready)) 
              & (IData)(vlSelfRef.axi_lite_slave__DOT__s_wvalid)) 
             & (IData)(vlSelfRef.axi_lite_slave__DOT__s_wready))) {
            __Vdly__axi_lite_slave__DOT__s_bvalid = 1U;
            vlSelfRef.axi_lite_slave__DOT__s_bresp = 0U;
            if ((0U != (IData)(vlSelfRef.axi_lite_slave__DOT__s_awaddr))) {
                if ((4U != (IData)(vlSelfRef.axi_lite_slave__DOT__s_awaddr))) {
                    if ((8U == (IData)(vlSelfRef.axi_lite_slave__DOT__s_awaddr))) {
                        vlSelfRef.axi_lite_slave__DOT__img_wr_en = 1U;
                        vlSelfRef.axi_lite_slave__DOT__img_wr_data 
                            = (0x000000ffU & vlSelfRef.axi_lite_slave__DOT__s_wdata);
                    }
                }
                if ((4U == (IData)(vlSelfRef.axi_lite_slave__DOT__s_awaddr))) {
                    vlSelfRef.axi_lite_slave__DOT__img_wr_addr 
                        = (0x000003ffU & vlSelfRef.axi_lite_slave__DOT__s_wdata);
                }
            }
            if ((0U == (IData)(vlSelfRef.axi_lite_slave__DOT__s_awaddr))) {
                vlSelfRef.axi_lite_slave__DOT__ctrl_start 
                    = (1U & vlSelfRef.axi_lite_slave__DOT__s_wdata);
            }
        }
    }
    vlSelfRef.axi_lite_slave__DOT__s_bvalid = __Vdly__axi_lite_slave__DOT__s_bvalid;
    vlSelfRef.axi_lite_slave__DOT__s_arready = __Vdly__axi_lite_slave__DOT__s_arready;
    vlSelfRef.axi_lite_slave__DOT__s_rvalid = __Vdly__axi_lite_slave__DOT__s_rvalid;
    vlSelfRef.s_bvalid = vlSelfRef.axi_lite_slave__DOT__s_bvalid;
    vlSelfRef.s_bresp = vlSelfRef.axi_lite_slave__DOT__s_bresp;
    vlSelfRef.img_wr_en = vlSelfRef.axi_lite_slave__DOT__img_wr_en;
    vlSelfRef.img_wr_addr = vlSelfRef.axi_lite_slave__DOT__img_wr_addr;
    vlSelfRef.img_wr_data = vlSelfRef.axi_lite_slave__DOT__img_wr_data;
    vlSelfRef.s_arready = vlSelfRef.axi_lite_slave__DOT__s_arready;
    vlSelfRef.s_rvalid = vlSelfRef.axi_lite_slave__DOT__s_rvalid;
    vlSelfRef.s_rdata = vlSelfRef.axi_lite_slave__DOT__s_rdata;
    vlSelfRef.s_rresp = vlSelfRef.axi_lite_slave__DOT__s_rresp;
    vlSelfRef.axi_lite_slave__DOT__s_awready = __Vdly__axi_lite_slave__DOT__s_awready;
    vlSelfRef.axi_lite_slave__DOT__s_wready = __Vdly__axi_lite_slave__DOT__s_wready;
    vlSelfRef.ctrl_start = vlSelfRef.axi_lite_slave__DOT__ctrl_start;
    vlSelfRef.s_awready = vlSelfRef.axi_lite_slave__DOT__s_awready;
    vlSelfRef.s_wready = vlSelfRef.axi_lite_slave__DOT__s_wready;
}

void Vtop___024root___eval_nba(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_nba\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
        Vtop___024root___nba_sequent__TOP__0(vlSelf);
    }
}

void Vtop___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((0U >= n));
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtop___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

bool Vtop___024root___eval_phase__act(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_phase__act\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtop___024root___eval_triggers_vec__act(vlSelf);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtop___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtop___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    return (0U);
}

void Vtop___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((1U > n));
}

bool Vtop___024root___eval_phase__nba(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_phase__nba\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtop___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        Vtop___024root___eval_nba(vlSelf);
        Vtop___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

void Vtop___024root___eval(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __VicoIterCount;
    IData/*31:0*/ __VnbaIterCount;
    // Body
    __VicoIterCount = 0U;
    vlSelfRef.__VicoFirstIteration = 1U;
    do {
        if (VL_UNLIKELY(((0x00002710U < __VicoIterCount)))) {
#ifdef VL_DEBUG
            Vtop___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
#endif
            VL_FATAL_MT("/home/ak_4682/mnist_cnn_asic/rtl/axi/axi_lite_slave.v", 3, "", "DIDNOTCONVERGE: Input combinational region did not converge after '--converge-limit' of 10000 tries");
        }
        __VicoIterCount = ((IData)(1U) + __VicoIterCount);
        vlSelfRef.__VicoPhaseResult = Vtop___024root___eval_phase__ico(vlSelf);
        vlSelfRef.__VicoFirstIteration = 0U;
    } while (vlSelfRef.__VicoPhaseResult);
    __VnbaIterCount = 0U;
    do {
        if (VL_UNLIKELY(((0x00002710U < __VnbaIterCount)))) {
#ifdef VL_DEBUG
            Vtop___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
            VL_FATAL_MT("/home/ak_4682/mnist_cnn_asic/rtl/axi/axi_lite_slave.v", 3, "", "DIDNOTCONVERGE: NBA region did not converge after '--converge-limit' of 10000 tries");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        vlSelfRef.__VactIterCount = 0U;
        do {
            if (VL_UNLIKELY(((0x00002710U < vlSelfRef.__VactIterCount)))) {
#ifdef VL_DEBUG
                Vtop___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
                VL_FATAL_MT("/home/ak_4682/mnist_cnn_asic/rtl/axi/axi_lite_slave.v", 3, "", "DIDNOTCONVERGE: Active region did not converge after '--converge-limit' of 10000 tries");
            }
            vlSelfRef.__VactIterCount = ((IData)(1U) 
                                         + vlSelfRef.__VactIterCount);
            vlSelfRef.__VactPhaseResult = Vtop___024root___eval_phase__act(vlSelf);
        } while (vlSelfRef.__VactPhaseResult);
        vlSelfRef.__VnbaPhaseResult = Vtop___024root___eval_phase__nba(vlSelf);
    } while (vlSelfRef.__VnbaPhaseResult);
}

#ifdef VL_DEBUG
void Vtop___024root___eval_debug_assertions(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_debug_assertions\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if (VL_UNLIKELY(((vlSelfRef.clk & 0xfeU)))) {
        Verilated::overWidthError("clk");
    }
    if (VL_UNLIKELY(((vlSelfRef.rst & 0xfeU)))) {
        Verilated::overWidthError("rst");
    }
    if (VL_UNLIKELY(((vlSelfRef.s_awaddr & 0xf0U)))) {
        Verilated::overWidthError("s_awaddr");
    }
    if (VL_UNLIKELY(((vlSelfRef.s_awvalid & 0xfeU)))) {
        Verilated::overWidthError("s_awvalid");
    }
    if (VL_UNLIKELY(((vlSelfRef.s_wvalid & 0xfeU)))) {
        Verilated::overWidthError("s_wvalid");
    }
    if (VL_UNLIKELY(((vlSelfRef.s_bready & 0xfeU)))) {
        Verilated::overWidthError("s_bready");
    }
    if (VL_UNLIKELY(((vlSelfRef.s_araddr & 0xf0U)))) {
        Verilated::overWidthError("s_araddr");
    }
    if (VL_UNLIKELY(((vlSelfRef.s_arvalid & 0xfeU)))) {
        Verilated::overWidthError("s_arvalid");
    }
    if (VL_UNLIKELY(((vlSelfRef.s_rready & 0xfeU)))) {
        Verilated::overWidthError("s_rready");
    }
    if (VL_UNLIKELY(((vlSelfRef.status_done & 0xfeU)))) {
        Verilated::overWidthError("status_done");
    }
    if (VL_UNLIKELY(((vlSelfRef.status_busy & 0xfeU)))) {
        Verilated::overWidthError("status_busy");
    }
    if (VL_UNLIKELY(((vlSelfRef.result_class & 0xf0U)))) {
        Verilated::overWidthError("result_class");
    }
}
#endif  // VL_DEBUG
