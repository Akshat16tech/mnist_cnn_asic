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

void Vtop___024root___eval_ico(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_ico\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VicoTriggered[0U])) {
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
                                                    ((((IData)(vlSelfRef.mac_unit__DOT__rst) 
                                                       & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mac_unit__DOT__rst__0))) 
                                                      << 1U) 
                                                     | ((IData)(vlSelfRef.mac_unit__DOT__clk) 
                                                        & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mac_unit__DOT__clk__0))))));
    vlSelfRef.__Vtrigprevexpr___TOP__mac_unit__DOT__clk__0 
        = vlSelfRef.mac_unit__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__mac_unit__DOT__rst__0 
        = vlSelfRef.mac_unit__DOT__rst;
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
    IData/*31:0*/ __Vdly__mac_unit__DOT__s3_acc;
    __Vdly__mac_unit__DOT__s3_acc = 0;
    // Body
    __Vdly__mac_unit__DOT__s3_acc = vlSelfRef.mac_unit__DOT__s3_acc;
    if (vlSelfRef.mac_unit__DOT__rst) {
        vlSelfRef.mac_unit__DOT__valid_out = 0U;
        __Vdly__mac_unit__DOT__s3_acc = 0U;
        vlSelfRef.mac_unit__DOT__s3_valid = 0U;
        vlSelfRef.mac_unit__DOT__accumulator = 0U;
        vlSelfRef.mac_unit__DOT__s2_valid = 0U;
        vlSelfRef.mac_unit__DOT__s2_clear = 0U;
        vlSelfRef.mac_unit__DOT__s2_bias = 0U;
        vlSelfRef.mac_unit__DOT__s2_product = 0U;
        vlSelfRef.mac_unit__DOT__s1_valid = 0U;
        vlSelfRef.mac_unit__DOT__s1_clear = 0U;
        vlSelfRef.mac_unit__DOT__s1_bias = 0U;
        vlSelfRef.mac_unit__DOT__s1_weight = 0U;
        vlSelfRef.mac_unit__DOT__s1_act = 0U;
    } else if (vlSelfRef.mac_unit__DOT__en) {
        vlSelfRef.mac_unit__DOT__valid_out = vlSelfRef.mac_unit__DOT__s3_valid;
        if (((IData)(vlSelfRef.mac_unit__DOT__s2_valid) 
             | (IData)(vlSelfRef.mac_unit__DOT__s2_clear))) {
            __Vdly__mac_unit__DOT__s3_acc = ((IData)(vlSelfRef.mac_unit__DOT__s2_clear)
                                              ? vlSelfRef.mac_unit__DOT__s2_bias
                                              : (vlSelfRef.mac_unit__DOT__s3_acc 
                                                 + 
                                                 (((- (IData)(
                                                              (1U 
                                                               & ((IData)(vlSelfRef.mac_unit__DOT__s2_product) 
                                                                  >> 0x0fU)))) 
                                                   << 0x00000010U) 
                                                  | (IData)(vlSelfRef.mac_unit__DOT__s2_product))));
        }
        vlSelfRef.mac_unit__DOT__s3_valid = vlSelfRef.mac_unit__DOT__s2_valid;
        vlSelfRef.mac_unit__DOT__accumulator = vlSelfRef.mac_unit__DOT__s3_acc;
        vlSelfRef.mac_unit__DOT__s2_valid = vlSelfRef.mac_unit__DOT__s1_valid;
        vlSelfRef.mac_unit__DOT__s2_clear = vlSelfRef.mac_unit__DOT__s1_clear;
        vlSelfRef.mac_unit__DOT__s2_bias = vlSelfRef.mac_unit__DOT__s1_bias;
        vlSelfRef.mac_unit__DOT__s2_product = (0x0000ffffU 
                                               & VL_MULS_III(16, 
                                                             (0x0000ffffU 
                                                              & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.mac_unit__DOT__s1_weight))), 
                                                             (0x0000ffffU 
                                                              & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.mac_unit__DOT__s1_act)))));
        vlSelfRef.mac_unit__DOT__s1_valid = vlSelfRef.mac_unit__DOT__valid_in;
        vlSelfRef.mac_unit__DOT__s1_clear = vlSelfRef.mac_unit__DOT__clear;
        vlSelfRef.mac_unit__DOT__s1_bias = vlSelfRef.mac_unit__DOT__bias;
        vlSelfRef.mac_unit__DOT__s1_weight = vlSelfRef.mac_unit__DOT__weight;
        vlSelfRef.mac_unit__DOT__s1_act = vlSelfRef.mac_unit__DOT__activation;
    }
    vlSelfRef.valid_out = vlSelfRef.mac_unit__DOT__valid_out;
    vlSelfRef.mac_unit__DOT__s3_acc = __Vdly__mac_unit__DOT__s3_acc;
    vlSelfRef.accumulator = vlSelfRef.mac_unit__DOT__accumulator;
}

void Vtop___024root___eval_nba(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_nba\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __Vinline__nba_sequent__TOP__0___Vdly__mac_unit__DOT__s3_acc;
    __Vinline__nba_sequent__TOP__0___Vdly__mac_unit__DOT__s3_acc = 0;
    // Body
    if ((3ULL & vlSelfRef.__VnbaTriggered[0U])) {
        __Vinline__nba_sequent__TOP__0___Vdly__mac_unit__DOT__s3_acc 
            = vlSelfRef.mac_unit__DOT__s3_acc;
        if (vlSelfRef.mac_unit__DOT__rst) {
            vlSelfRef.mac_unit__DOT__valid_out = 0U;
            __Vinline__nba_sequent__TOP__0___Vdly__mac_unit__DOT__s3_acc = 0U;
            vlSelfRef.mac_unit__DOT__s3_valid = 0U;
            vlSelfRef.mac_unit__DOT__accumulator = 0U;
            vlSelfRef.mac_unit__DOT__s2_valid = 0U;
            vlSelfRef.mac_unit__DOT__s2_clear = 0U;
            vlSelfRef.mac_unit__DOT__s2_bias = 0U;
            vlSelfRef.mac_unit__DOT__s2_product = 0U;
            vlSelfRef.mac_unit__DOT__s1_valid = 0U;
            vlSelfRef.mac_unit__DOT__s1_clear = 0U;
            vlSelfRef.mac_unit__DOT__s1_bias = 0U;
            vlSelfRef.mac_unit__DOT__s1_weight = 0U;
            vlSelfRef.mac_unit__DOT__s1_act = 0U;
        } else if (vlSelfRef.mac_unit__DOT__en) {
            vlSelfRef.mac_unit__DOT__valid_out = vlSelfRef.mac_unit__DOT__s3_valid;
            if (((IData)(vlSelfRef.mac_unit__DOT__s2_valid) 
                 | (IData)(vlSelfRef.mac_unit__DOT__s2_clear))) {
                __Vinline__nba_sequent__TOP__0___Vdly__mac_unit__DOT__s3_acc 
                    = ((IData)(vlSelfRef.mac_unit__DOT__s2_clear)
                        ? vlSelfRef.mac_unit__DOT__s2_bias
                        : (vlSelfRef.mac_unit__DOT__s3_acc 
                           + (((- (IData)((1U & ((IData)(vlSelfRef.mac_unit__DOT__s2_product) 
                                                 >> 0x0fU)))) 
                               << 0x00000010U) | (IData)(vlSelfRef.mac_unit__DOT__s2_product))));
            }
            vlSelfRef.mac_unit__DOT__s3_valid = vlSelfRef.mac_unit__DOT__s2_valid;
            vlSelfRef.mac_unit__DOT__accumulator = vlSelfRef.mac_unit__DOT__s3_acc;
            vlSelfRef.mac_unit__DOT__s2_valid = vlSelfRef.mac_unit__DOT__s1_valid;
            vlSelfRef.mac_unit__DOT__s2_clear = vlSelfRef.mac_unit__DOT__s1_clear;
            vlSelfRef.mac_unit__DOT__s2_bias = vlSelfRef.mac_unit__DOT__s1_bias;
            vlSelfRef.mac_unit__DOT__s2_product = (0x0000ffffU 
                                                   & VL_MULS_III(16, 
                                                                 (0x0000ffffU 
                                                                  & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.mac_unit__DOT__s1_weight))), 
                                                                 (0x0000ffffU 
                                                                  & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.mac_unit__DOT__s1_act)))));
            vlSelfRef.mac_unit__DOT__s1_valid = vlSelfRef.mac_unit__DOT__valid_in;
            vlSelfRef.mac_unit__DOT__s1_clear = vlSelfRef.mac_unit__DOT__clear;
            vlSelfRef.mac_unit__DOT__s1_bias = vlSelfRef.mac_unit__DOT__bias;
            vlSelfRef.mac_unit__DOT__s1_weight = vlSelfRef.mac_unit__DOT__weight;
            vlSelfRef.mac_unit__DOT__s1_act = vlSelfRef.mac_unit__DOT__activation;
        }
        vlSelfRef.valid_out = vlSelfRef.mac_unit__DOT__valid_out;
        vlSelfRef.mac_unit__DOT__s3_acc = __Vinline__nba_sequent__TOP__0___Vdly__mac_unit__DOT__s3_acc;
        vlSelfRef.accumulator = vlSelfRef.mac_unit__DOT__accumulator;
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
            VL_FATAL_MT("/home/ak_4682/mnist_cnn_asic/rtl/mac/mac_unit.v", 2, "", "DIDNOTCONVERGE: Input combinational region did not converge after '--converge-limit' of 10000 tries");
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
            VL_FATAL_MT("/home/ak_4682/mnist_cnn_asic/rtl/mac/mac_unit.v", 2, "", "DIDNOTCONVERGE: NBA region did not converge after '--converge-limit' of 10000 tries");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        vlSelfRef.__VactIterCount = 0U;
        do {
            if (VL_UNLIKELY(((0x00002710U < vlSelfRef.__VactIterCount)))) {
#ifdef VL_DEBUG
                Vtop___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
                VL_FATAL_MT("/home/ak_4682/mnist_cnn_asic/rtl/mac/mac_unit.v", 2, "", "DIDNOTCONVERGE: Active region did not converge after '--converge-limit' of 10000 tries");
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
    if (VL_UNLIKELY(((vlSelfRef.en & 0xfeU)))) {
        Verilated::overWidthError("en");
    }
    if (VL_UNLIKELY(((vlSelfRef.clear & 0xfeU)))) {
        Verilated::overWidthError("clear");
    }
    if (VL_UNLIKELY(((vlSelfRef.valid_in & 0xfeU)))) {
        Verilated::overWidthError("valid_in");
    }
}
#endif  // VL_DEBUG
