// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtop.h for the primary calling header

#include "Vtop__pch.h"

VL_ATTR_COLD void Vtop___024root___eval_static(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_static\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__Vtrigprevexpr___TOP__axi_lite_slave__DOT__clk__0 
        = vlSelfRef.axi_lite_slave__DOT__clk;
}

VL_ATTR_COLD void Vtop___024root___eval_initial(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_initial\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtop___024root___eval_final(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_final\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtop___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtop___024root___eval_phase__stl(Vtop___024root* vlSelf);

VL_ATTR_COLD void Vtop___024root___eval_settle(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_settle\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __VstlIterCount;
    // Body
    __VstlIterCount = 0U;
    vlSelfRef.__VstlFirstIteration = 1U;
    do {
        if (VL_UNLIKELY(((0x00002710U < __VstlIterCount)))) {
#ifdef VL_DEBUG
            Vtop___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
            VL_FATAL_MT("/home/ak_4682/mnist_cnn_asic/rtl/axi/axi_lite_slave.v", 3, "", "DIDNOTCONVERGE: Settle region did not converge after '--converge-limit' of 10000 tries");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        vlSelfRef.__VstlPhaseResult = Vtop___024root___eval_phase__stl(vlSelf);
        vlSelfRef.__VstlFirstIteration = 0U;
    } while (vlSelfRef.__VstlPhaseResult);
}

VL_ATTR_COLD void Vtop___024root___eval_triggers_vec__stl(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_triggers_vec__stl\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VstlTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VstlTriggered[0U]) 
                                     | (IData)((IData)(vlSelfRef.__VstlFirstIteration)));
}

VL_ATTR_COLD bool Vtop___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtop___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(Vtop___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vtop___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___trigger_anySet__stl\n"); );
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

VL_ATTR_COLD void Vtop___024root___eval_stl(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_stl\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VstlTriggered[0U])) {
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

VL_ATTR_COLD bool Vtop___024root___eval_phase__stl(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_phase__stl\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VstlExecute;
    // Body
    Vtop___024root___eval_triggers_vec__stl(vlSelf);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtop___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vtop___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        Vtop___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

bool Vtop___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtop___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (IData)(Vtop___024root___trigger_anySet__ico(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

bool Vtop___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtop___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(Vtop___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(posedge axi_lite_slave.clk)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtop___024root___ctor_var_reset(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___ctor_var_reset\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16707436170211756652ull);
    vlSelf->rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 18209466448985614591ull);
    vlSelf->s_awaddr = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 779103011958781805ull);
    vlSelf->s_awvalid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15943857874525107354ull);
    vlSelf->s_awready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4918823101085808447ull);
    vlSelf->s_wdata = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 13325040402057955508ull);
    vlSelf->s_wvalid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14002152698677192039ull);
    vlSelf->s_wready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13515512478695746316ull);
    vlSelf->s_bresp = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 16525949292227129891ull);
    vlSelf->s_bvalid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15281852200509557954ull);
    vlSelf->s_bready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 679853055183660306ull);
    vlSelf->s_araddr = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 6950598773701058237ull);
    vlSelf->s_arvalid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6951755687480165749ull);
    vlSelf->s_arready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9121568763004205844ull);
    vlSelf->s_rdata = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 2301979449509909042ull);
    vlSelf->s_rresp = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 18109029074036420517ull);
    vlSelf->s_rvalid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6837359908538963129ull);
    vlSelf->s_rready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 18293703372854712141ull);
    vlSelf->ctrl_start = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11278626503857606991ull);
    vlSelf->status_done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1326892537498908748ull);
    vlSelf->status_busy = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1086216333236379016ull);
    vlSelf->result_class = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 4106384961607928172ull);
    vlSelf->img_wr_en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15054094968609806119ull);
    vlSelf->img_wr_addr = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 18423865779581890211ull);
    vlSelf->img_wr_data = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 13929644235896033435ull);
    vlSelf->axi_lite_slave__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6894010958780385490ull);
    vlSelf->axi_lite_slave__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2814945257737055669ull);
    vlSelf->axi_lite_slave__DOT__s_awaddr = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 2412859247754880152ull);
    vlSelf->axi_lite_slave__DOT__s_awvalid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13103564907122032983ull);
    vlSelf->axi_lite_slave__DOT__s_awready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15806156296982087204ull);
    vlSelf->axi_lite_slave__DOT__s_wdata = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10178364289152752670ull);
    vlSelf->axi_lite_slave__DOT__s_wvalid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6601754434574381210ull);
    vlSelf->axi_lite_slave__DOT__s_wready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3472636497568342529ull);
    vlSelf->axi_lite_slave__DOT__s_bresp = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 2310387701448647034ull);
    vlSelf->axi_lite_slave__DOT__s_bvalid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14365276318915058929ull);
    vlSelf->axi_lite_slave__DOT__s_bready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9918877111949852195ull);
    vlSelf->axi_lite_slave__DOT__s_araddr = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 1390556750515990852ull);
    vlSelf->axi_lite_slave__DOT__s_arvalid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10961645549756457397ull);
    vlSelf->axi_lite_slave__DOT__s_arready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 795638728013306883ull);
    vlSelf->axi_lite_slave__DOT__s_rdata = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 6172645685284666455ull);
    vlSelf->axi_lite_slave__DOT__s_rresp = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 1716889633734888508ull);
    vlSelf->axi_lite_slave__DOT__s_rvalid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15802541273598093124ull);
    vlSelf->axi_lite_slave__DOT__s_rready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6076803824634599774ull);
    vlSelf->axi_lite_slave__DOT__ctrl_start = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14517639873396122564ull);
    vlSelf->axi_lite_slave__DOT__status_done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4739143982400592415ull);
    vlSelf->axi_lite_slave__DOT__status_busy = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11270743997485445020ull);
    vlSelf->axi_lite_slave__DOT__result_class = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 3309804714347885501ull);
    vlSelf->axi_lite_slave__DOT__img_wr_en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7425424348333306800ull);
    vlSelf->axi_lite_slave__DOT__img_wr_addr = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 11450687635905692579ull);
    vlSelf->axi_lite_slave__DOT__img_wr_data = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 8402917112672236904ull);
    vlSelf->axi_lite_slave__DOT__done_latch = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16907672261539932503ull);
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VstlTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VicoTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VactTriggered[__Vi0] = 0;
    }
    vlSelf->__Vtrigprevexpr___TOP__axi_lite_slave__DOT__clk__0 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
}
