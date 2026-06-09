// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtop.h for the primary calling header

#include "Vtop__pch.h"

VL_ATTR_COLD void Vtop___024root___eval_static(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_static\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__Vtrigprevexpr___TOP__mac_unit__DOT__clk__0 
        = vlSelfRef.mac_unit__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__mac_unit__DOT__rst__0 
        = vlSelfRef.mac_unit__DOT__rst;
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
            VL_FATAL_MT("/home/ak_4682/mnist_cnn_asic/rtl/mac/mac_unit.v", 2, "", "DIDNOTCONVERGE: Settle region did not converge after '--converge-limit' of 10000 tries");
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
        vlSelfRef.mac_unit__DOT__clk = vlSelfRef.clk;
        vlSelfRef.mac_unit__DOT__rst = vlSelfRef.rst;
        vlSelfRef.mac_unit__DOT__en = vlSelfRef.en;
        vlSelfRef.mac_unit__DOT__clear = vlSelfRef.clear;
        vlSelfRef.mac_unit__DOT__valid_in = vlSelfRef.valid_in;
        vlSelfRef.mac_unit__DOT__weight = vlSelfRef.weight;
        vlSelfRef.mac_unit__DOT__activation = vlSelfRef.activation;
        vlSelfRef.mac_unit__DOT__bias = vlSelfRef.bias;
        vlSelfRef.accumulator = vlSelfRef.mac_unit__DOT__accumulator;
        vlSelfRef.valid_out = vlSelfRef.mac_unit__DOT__valid_out;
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
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(posedge mac_unit.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @(posedge mac_unit.rst)\n");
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
    vlSelf->en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7710216835639188562ull);
    vlSelf->clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11731883408449213572ull);
    vlSelf->valid_in = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16540271516330450727ull);
    vlSelf->weight = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 14629473433807880010ull);
    vlSelf->activation = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 2320115052395106594ull);
    vlSelf->bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 1514089838933587138ull);
    vlSelf->accumulator = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 635851360026796673ull);
    vlSelf->valid_out = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8744939437868816662ull);
    vlSelf->mac_unit__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2133882184730748190ull);
    vlSelf->mac_unit__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15113421414576433098ull);
    vlSelf->mac_unit__DOT__en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4072827127338614823ull);
    vlSelf->mac_unit__DOT__clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15358753707583973245ull);
    vlSelf->mac_unit__DOT__valid_in = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7377801292281584445ull);
    vlSelf->mac_unit__DOT__weight = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 16604967652507826869ull);
    vlSelf->mac_unit__DOT__activation = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 16617607055746482780ull);
    vlSelf->mac_unit__DOT__bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10560307579709836547ull);
    vlSelf->mac_unit__DOT__accumulator = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 2601818124201502252ull);
    vlSelf->mac_unit__DOT__valid_out = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3125930665007066615ull);
    vlSelf->mac_unit__DOT__s1_weight = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 14728340282600230162ull);
    vlSelf->mac_unit__DOT__s1_act = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 6106548345488131505ull);
    vlSelf->mac_unit__DOT__s1_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10439857341919659233ull);
    vlSelf->mac_unit__DOT__s1_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13031089014498822057ull);
    vlSelf->mac_unit__DOT__s1_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 6789358831749994589ull);
    vlSelf->mac_unit__DOT__s2_product = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 11689800167882795033ull);
    vlSelf->mac_unit__DOT__s2_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8949855091096446951ull);
    vlSelf->mac_unit__DOT__s2_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13926914578999443527ull);
    vlSelf->mac_unit__DOT__s2_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 7554727537920246103ull);
    vlSelf->mac_unit__DOT__s3_acc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 8720788079935595512ull);
    vlSelf->mac_unit__DOT__s3_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5479438712575161264ull);
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VstlTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VicoTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VactTriggered[__Vi0] = 0;
    }
    vlSelf->__Vtrigprevexpr___TOP__mac_unit__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mac_unit__DOT__rst__0 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
}
