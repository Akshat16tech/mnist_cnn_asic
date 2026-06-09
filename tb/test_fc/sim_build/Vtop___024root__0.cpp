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
    vlSelfRef.fc_layer__DOT__start = vlSelfRef.start;
    vlSelfRef.fc_layer__DOT__input_len = vlSelfRef.input_len;
    vlSelfRef.fc_layer__DOT__neuron_base_addr = vlSelfRef.neuron_base_addr;
    vlSelfRef.rom_addr = vlSelfRef.fc_layer__DOT__rom_addr;
    vlSelfRef.fc_layer__DOT__rom_data = vlSelfRef.rom_data;
    vlSelfRef.out_relu = vlSelfRef.fc_layer__DOT__out_relu;
    vlSelfRef.out_acc = vlSelfRef.fc_layer__DOT__out_acc;
    vlSelfRef.fc_layer__DOT__requant_shift = vlSelfRef.requant_shift;
    vlSelfRef.out_valid = vlSelfRef.fc_layer__DOT__out_valid;
    vlSelfRef.done = vlSelfRef.fc_layer__DOT__done;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_in_0 
        = vlSelfRef.fc_layer__DOT__mac_valid;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__weight_0 
        = vlSelfRef.fc_layer__DOT__w_r;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__act_0 
        = vlSelfRef.fc_layer__DOT__a_r;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_0 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__accumulator;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_1 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__accumulator;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_2 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__accumulator;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_3 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__accumulator;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_0 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__valid_out;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_1 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__valid_out;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_2 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__valid_out;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_3 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__valid_out;
    vlSelfRef.fc_layer__DOT__bias_in = vlSelfRef.bias_in;
    vlSelfRef.fc_layer__DOT__act_in_0 = vlSelfRef.act_in_0;
    vlSelfRef.fc_layer__DOT__act_in_1 = vlSelfRef.act_in_1;
    vlSelfRef.fc_layer__DOT__act_in_2 = vlSelfRef.act_in_2;
    vlSelfRef.fc_layer__DOT__act_in_3 = vlSelfRef.act_in_3;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__en = vlSelfRef.fc_layer__DOT__mac_en;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__clear 
        = vlSelfRef.fc_layer__DOT__mac_clear;
    vlSelfRef.fc_layer__DOT__clk = vlSelfRef.clk;
    vlSelfRef.fc_layer__DOT__rst = vlSelfRef.rst;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__valid_in 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_in_0;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__weight 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__weight_0;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__activation 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__act_0;
    vlSelfRef.fc_layer__DOT__mac_acc_0 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_0;
    vlSelfRef.fc_layer__DOT__mac_acc_1 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_1;
    vlSelfRef.fc_layer__DOT__mac_acc_2 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_2;
    vlSelfRef.fc_layer__DOT__mac_acc_3 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_3;
    vlSelfRef.fc_layer__DOT__v0 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_0;
    vlSelfRef.fc_layer__DOT__v1 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_1;
    vlSelfRef.fc_layer__DOT__v2 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_2;
    vlSelfRef.fc_layer__DOT__v3 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_3;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__bias_0 
        = vlSelfRef.fc_layer__DOT__bias_in;
    vlSelfRef.fc_layer__DOT__act_mux = ((0U == (3U 
                                                & (IData)(vlSelfRef.fc_layer__DOT__mac_cnt)))
                                         ? (IData)(vlSelfRef.fc_layer__DOT__act_in_0)
                                         : ((1U == 
                                             (3U & (IData)(vlSelfRef.fc_layer__DOT__mac_cnt)))
                                             ? (IData)(vlSelfRef.fc_layer__DOT__act_in_1)
                                             : ((2U 
                                                 == 
                                                 (3U 
                                                  & (IData)(vlSelfRef.fc_layer__DOT__mac_cnt)))
                                                 ? (IData)(vlSelfRef.fc_layer__DOT__act_in_2)
                                                 : (IData)(vlSelfRef.fc_layer__DOT__act_in_3))));
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__en 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__en;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__en 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__en;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__en 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__en;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__en 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__en;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__clear 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__clear;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__clear 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__clear;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__clear 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__clear;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__clear 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__clear;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__clk 
        = vlSelfRef.fc_layer__DOT__clk;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__rst 
        = vlSelfRef.fc_layer__DOT__rst;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__bias 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__bias_0;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__clk 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__clk;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__clk 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__clk;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__clk 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__clk;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__clk 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__clk;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__rst 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__rst;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__rst 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__rst;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__rst 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__rst;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__rst 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__rst;
}

void Vtop___024root___eval_ico(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_ico\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VicoTriggered[0U])) {
        Vtop___024root___ico_sequent__TOP__0(vlSelf);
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
                                                    ((((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__rst) 
                                                       & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u3__DOT__rst__0))) 
                                                      << 8U) 
                                                     | (((((((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__clk) 
                                                             & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u3__DOT__clk__0))) 
                                                            << 3U) 
                                                           | (((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__rst) 
                                                               & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u2__DOT__rst__0))) 
                                                              << 2U)) 
                                                          | ((((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__clk) 
                                                               & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u2__DOT__clk__0))) 
                                                              << 1U) 
                                                             | ((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__rst) 
                                                                & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u1__DOT__rst__0))))) 
                                                         << 4U) 
                                                        | (((((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__clk) 
                                                              & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u1__DOT__clk__0))) 
                                                             << 3U) 
                                                            | (((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__rst) 
                                                                & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u0__DOT__rst__0))) 
                                                               << 2U)) 
                                                           | ((((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__clk) 
                                                                & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u0__DOT__clk__0))) 
                                                               << 1U) 
                                                              | ((IData)(vlSelfRef.fc_layer__DOT__clk) 
                                                                 & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__fc_layer__DOT__clk__0)))))))));
    vlSelfRef.__Vtrigprevexpr___TOP__fc_layer__DOT__clk__0 
        = vlSelfRef.fc_layer__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u0__DOT__clk__0 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u0__DOT__rst__0 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__rst;
    vlSelfRef.__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u1__DOT__clk__0 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u1__DOT__rst__0 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__rst;
    vlSelfRef.__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u2__DOT__clk__0 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u2__DOT__rst__0 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__rst;
    vlSelfRef.__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u3__DOT__clk__0 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u3__DOT__rst__0 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__rst;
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
    CData/*7:0*/ __Vfunc_fc_layer__DOT__requant_relu__0__Vfuncout;
    __Vfunc_fc_layer__DOT__requant_relu__0__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_fc_layer__DOT__requant_relu__0__acc;
    __Vfunc_fc_layer__DOT__requant_relu__0__acc = 0;
    CData/*1:0*/ __Vfunc_fc_layer__DOT__requant_relu__0__shift;
    __Vfunc_fc_layer__DOT__requant_relu__0__shift = 0;
    CData/*2:0*/ __Vdly__fc_layer__DOT__state;
    __Vdly__fc_layer__DOT__state = 0;
    SData/*10:0*/ __Vdly__fc_layer__DOT__mac_cnt;
    __Vdly__fc_layer__DOT__mac_cnt = 0;
    CData/*2:0*/ __Vdly__fc_layer__DOT__flush_cnt;
    __Vdly__fc_layer__DOT__flush_cnt = 0;
    CData/*1:0*/ __Vdly__fc_layer__DOT__clear_cnt;
    __Vdly__fc_layer__DOT__clear_cnt = 0;
    // Body
    __Vdly__fc_layer__DOT__state = vlSelfRef.fc_layer__DOT__state;
    __Vdly__fc_layer__DOT__flush_cnt = vlSelfRef.fc_layer__DOT__flush_cnt;
    __Vdly__fc_layer__DOT__clear_cnt = vlSelfRef.fc_layer__DOT__clear_cnt;
    __Vdly__fc_layer__DOT__mac_cnt = vlSelfRef.fc_layer__DOT__mac_cnt;
    if (vlSelfRef.fc_layer__DOT__rst) {
        __Vdly__fc_layer__DOT__state = 0U;
        vlSelfRef.fc_layer__DOT__mac_en = 0U;
        vlSelfRef.fc_layer__DOT__mac_clear = 0U;
        vlSelfRef.fc_layer__DOT__mac_valid = 0U;
        __Vdly__fc_layer__DOT__mac_cnt = 0U;
        __Vdly__fc_layer__DOT__flush_cnt = 0U;
        __Vdly__fc_layer__DOT__clear_cnt = 0U;
        vlSelfRef.fc_layer__DOT__rom_addr = 0U;
        vlSelfRef.fc_layer__DOT__w_r = 0U;
        vlSelfRef.fc_layer__DOT__a_r = 0U;
        vlSelfRef.fc_layer__DOT__out_acc = 0U;
        vlSelfRef.fc_layer__DOT__out_relu = 0U;
        vlSelfRef.fc_layer__DOT__out_valid = 0U;
        vlSelfRef.fc_layer__DOT__done = 0U;
    } else {
        vlSelfRef.fc_layer__DOT__mac_clear = 0U;
        vlSelfRef.fc_layer__DOT__mac_valid = 0U;
        vlSelfRef.fc_layer__DOT__out_valid = 0U;
        vlSelfRef.fc_layer__DOT__done = 0U;
        if ((4U & (IData)(vlSelfRef.fc_layer__DOT__state))) {
            if ((2U & (IData)(vlSelfRef.fc_layer__DOT__state))) {
                if ((1U & (IData)(vlSelfRef.fc_layer__DOT__state))) {
                    __Vdly__fc_layer__DOT__state = 0U;
                } else {
                    vlSelfRef.fc_layer__DOT__mac_en = 1U;
                    vlSelfRef.fc_layer__DOT__mac_clear = 1U;
                    if ((2U == (IData)(vlSelfRef.fc_layer__DOT__clear_cnt))) {
                        __Vdly__fc_layer__DOT__clear_cnt = 0U;
                        vlSelfRef.fc_layer__DOT__mac_clear = 0U;
                        vlSelfRef.fc_layer__DOT__rom_addr 
                            = vlSelfRef.fc_layer__DOT__neuron_base_addr;
                        __Vdly__fc_layer__DOT__state = 1U;
                    } else {
                        __Vdly__fc_layer__DOT__clear_cnt 
                            = (3U & ((IData)(1U) + (IData)(vlSelfRef.fc_layer__DOT__clear_cnt)));
                    }
                }
            } else if ((1U & (IData)(vlSelfRef.fc_layer__DOT__state))) {
                vlSelfRef.fc_layer__DOT__done = 1U;
                __Vdly__fc_layer__DOT__state = 0U;
            } else {
                vlSelfRef.fc_layer__DOT__mac_en = 1U;
                __Vdly__fc_layer__DOT__flush_cnt = 
                    (7U & ((IData)(1U) + (IData)(vlSelfRef.fc_layer__DOT__flush_cnt)));
                if ((4U == (IData)(vlSelfRef.fc_layer__DOT__flush_cnt))) {
                    __Vfunc_fc_layer__DOT__requant_relu__0__shift 
                        = vlSelfRef.fc_layer__DOT__requant_shift;
                    __Vfunc_fc_layer__DOT__requant_relu__0__acc 
                        = vlSelfRef.fc_layer__DOT__mac_acc_0;
                    vlSelfRef.fc_layer__DOT__out_acc 
                        = vlSelfRef.fc_layer__DOT__mac_acc_0;
                    vlSelfRef.fc_layer__DOT__requant_relu__Vstatic__scaled 
                        = VL_SHIFTRS_III(32,32,2, __Vfunc_fc_layer__DOT__requant_relu__0__acc, (IData)(__Vfunc_fc_layer__DOT__requant_relu__0__shift));
                    vlSelfRef.fc_layer__DOT__out_valid = 1U;
                    vlSelfRef.fc_layer__DOT__mac_en = 0U;
                    __Vdly__fc_layer__DOT__state = 5U;
                    __Vfunc_fc_layer__DOT__requant_relu__0__Vfuncout 
                        = ((vlSelfRef.fc_layer__DOT__requant_relu__Vstatic__scaled 
                            >> 0x1fU) ? 0U : (VL_LTS_III(32, 0x0000007fU, vlSelfRef.fc_layer__DOT__requant_relu__Vstatic__scaled)
                                               ? 0x0000007fU
                                               : (0x000000ffU 
                                                  & vlSelfRef.fc_layer__DOT__requant_relu__Vstatic__scaled)));
                    vlSelfRef.fc_layer__DOT__out_relu 
                        = __Vfunc_fc_layer__DOT__requant_relu__0__Vfuncout;
                }
            }
        } else if ((2U & (IData)(vlSelfRef.fc_layer__DOT__state))) {
            if ((1U & (IData)(vlSelfRef.fc_layer__DOT__state))) {
                vlSelfRef.fc_layer__DOT__mac_en = 1U;
                vlSelfRef.fc_layer__DOT__mac_valid = 1U;
                vlSelfRef.fc_layer__DOT__w_r = vlSelfRef.fc_layer__DOT__rom_data;
                vlSelfRef.fc_layer__DOT__a_r = vlSelfRef.fc_layer__DOT__act_mux;
                __Vdly__fc_layer__DOT__flush_cnt = 0U;
                __Vdly__fc_layer__DOT__state = 4U;
            } else {
                vlSelfRef.fc_layer__DOT__mac_en = 1U;
                vlSelfRef.fc_layer__DOT__mac_valid = 1U;
                vlSelfRef.fc_layer__DOT__w_r = vlSelfRef.fc_layer__DOT__rom_data;
                vlSelfRef.fc_layer__DOT__a_r = vlSelfRef.fc_layer__DOT__act_mux;
                if (((IData)(vlSelfRef.fc_layer__DOT__mac_cnt) 
                     < (0x000007ffU & ((IData)(vlSelfRef.fc_layer__DOT__input_len) 
                                       - (IData)(2U))))) {
                    vlSelfRef.fc_layer__DOT__rom_addr 
                        = (0x0000ffffU & ((IData)(1U) 
                                          + ((IData)(vlSelfRef.fc_layer__DOT__neuron_base_addr) 
                                             + (IData)(vlSelfRef.fc_layer__DOT__mac_cnt))));
                    __Vdly__fc_layer__DOT__mac_cnt 
                        = (0x000007ffU & ((IData)(1U) 
                                          + (IData)(vlSelfRef.fc_layer__DOT__mac_cnt)));
                } else {
                    vlSelfRef.fc_layer__DOT__rom_addr 
                        = (0x0000ffffU & ((IData)(1U) 
                                          + ((IData)(vlSelfRef.fc_layer__DOT__neuron_base_addr) 
                                             + (IData)(vlSelfRef.fc_layer__DOT__mac_cnt))));
                    __Vdly__fc_layer__DOT__state = 3U;
                    __Vdly__fc_layer__DOT__mac_cnt 
                        = (0x000007ffU & ((IData)(1U) 
                                          + (IData)(vlSelfRef.fc_layer__DOT__mac_cnt)));
                }
            }
        } else if ((1U & (IData)(vlSelfRef.fc_layer__DOT__state))) {
            vlSelfRef.fc_layer__DOT__mac_valid = 1U;
            vlSelfRef.fc_layer__DOT__mac_en = 1U;
            vlSelfRef.fc_layer__DOT__w_r = vlSelfRef.fc_layer__DOT__rom_data;
            vlSelfRef.fc_layer__DOT__a_r = vlSelfRef.fc_layer__DOT__act_mux;
            __Vdly__fc_layer__DOT__mac_cnt = 1U;
            vlSelfRef.fc_layer__DOT__rom_addr = (0x0000ffffU 
                                                 & ((IData)(1U) 
                                                    + (IData)(vlSelfRef.fc_layer__DOT__neuron_base_addr)));
            __Vdly__fc_layer__DOT__state = ((1U >= (IData)(vlSelfRef.fc_layer__DOT__input_len))
                                             ? 3U : 2U);
        } else {
            vlSelfRef.fc_layer__DOT__mac_en = 0U;
            __Vdly__fc_layer__DOT__mac_cnt = 0U;
            __Vdly__fc_layer__DOT__clear_cnt = 0U;
            if (vlSelfRef.fc_layer__DOT__start) {
                vlSelfRef.fc_layer__DOT__mac_clear = 1U;
                vlSelfRef.fc_layer__DOT__mac_en = 1U;
                __Vdly__fc_layer__DOT__state = 6U;
            }
        }
    }
    vlSelfRef.fc_layer__DOT__state = __Vdly__fc_layer__DOT__state;
    vlSelfRef.fc_layer__DOT__flush_cnt = __Vdly__fc_layer__DOT__flush_cnt;
    vlSelfRef.fc_layer__DOT__clear_cnt = __Vdly__fc_layer__DOT__clear_cnt;
    vlSelfRef.fc_layer__DOT__mac_cnt = __Vdly__fc_layer__DOT__mac_cnt;
    vlSelfRef.rom_addr = vlSelfRef.fc_layer__DOT__rom_addr;
    vlSelfRef.out_acc = vlSelfRef.fc_layer__DOT__out_acc;
    vlSelfRef.out_relu = vlSelfRef.fc_layer__DOT__out_relu;
    vlSelfRef.out_valid = vlSelfRef.fc_layer__DOT__out_valid;
    vlSelfRef.done = vlSelfRef.fc_layer__DOT__done;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_in_0 
        = vlSelfRef.fc_layer__DOT__mac_valid;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__weight_0 
        = vlSelfRef.fc_layer__DOT__w_r;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__act_0 
        = vlSelfRef.fc_layer__DOT__a_r;
    vlSelfRef.fc_layer__DOT__act_mux = ((0U == (3U 
                                                & (IData)(vlSelfRef.fc_layer__DOT__mac_cnt)))
                                         ? (IData)(vlSelfRef.fc_layer__DOT__act_in_0)
                                         : ((1U == 
                                             (3U & (IData)(vlSelfRef.fc_layer__DOT__mac_cnt)))
                                             ? (IData)(vlSelfRef.fc_layer__DOT__act_in_1)
                                             : ((2U 
                                                 == 
                                                 (3U 
                                                  & (IData)(vlSelfRef.fc_layer__DOT__mac_cnt)))
                                                 ? (IData)(vlSelfRef.fc_layer__DOT__act_in_2)
                                                 : (IData)(vlSelfRef.fc_layer__DOT__act_in_3))));
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__en = vlSelfRef.fc_layer__DOT__mac_en;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__clear 
        = vlSelfRef.fc_layer__DOT__mac_clear;
}

void Vtop___024root___nba_sequent__TOP__1(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__1\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __Vdly__fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_acc;
    __Vdly__fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_acc = 0;
    // Body
    __Vdly__fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_acc 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_acc;
    if (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__rst) {
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__valid_out = 0U;
        __Vdly__fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_acc = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_valid = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__accumulator = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_valid = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_bias = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_clear = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_product = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_valid = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_bias = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_clear = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_weight = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_act = 0U;
    } else if (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__en) {
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__valid_out 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_valid;
        if (((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_valid) 
             | (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_clear))) {
            __Vdly__fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_acc 
                = ((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_clear)
                    ? vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_bias
                    : (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_acc 
                       + (((- (IData)((1U & ((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_product) 
                                             >> 0x0fU)))) 
                           << 0x00000010U) | (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_product))));
        }
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_valid 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_valid;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__accumulator 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_acc;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_valid 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_valid;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_bias 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_bias;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_clear 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_clear;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_product 
            = (0x0000ffffU & VL_MULS_III(16, (0x0000ffffU 
                                              & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_weight))), 
                                         (0x0000ffffU 
                                          & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_act)))));
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_valid = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_bias = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_clear 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__clear;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_weight = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_act = 0U;
    }
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_1 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__valid_out;
    vlSelfRef.fc_layer__DOT__v1 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_1;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_acc 
        = __Vdly__fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_acc;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_1 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__accumulator;
    vlSelfRef.fc_layer__DOT__mac_acc_1 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_1;
}

void Vtop___024root___nba_sequent__TOP__2(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__2\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __Vdly__fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_acc;
    __Vdly__fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_acc = 0;
    // Body
    __Vdly__fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_acc 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_acc;
    if (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__rst) {
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__valid_out = 0U;
        __Vdly__fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_acc = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_valid = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__accumulator = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_valid = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_bias = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_clear = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_product = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_valid = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_bias = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_clear = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_weight = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_act = 0U;
    } else if (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__en) {
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__valid_out 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_valid;
        if (((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_valid) 
             | (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_clear))) {
            __Vdly__fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_acc 
                = ((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_clear)
                    ? vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_bias
                    : (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_acc 
                       + (((- (IData)((1U & ((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_product) 
                                             >> 0x0fU)))) 
                           << 0x00000010U) | (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_product))));
        }
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_valid 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_valid;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__accumulator 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_acc;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_valid 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_valid;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_bias 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_bias;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_clear 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_clear;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_product 
            = (0x0000ffffU & VL_MULS_III(16, (0x0000ffffU 
                                              & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_weight))), 
                                         (0x0000ffffU 
                                          & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_act)))));
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_valid = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_bias = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_clear 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__clear;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_weight = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_act = 0U;
    }
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_2 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__valid_out;
    vlSelfRef.fc_layer__DOT__v2 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_2;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_acc 
        = __Vdly__fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_acc;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_2 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__accumulator;
    vlSelfRef.fc_layer__DOT__mac_acc_2 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_2;
}

void Vtop___024root___nba_sequent__TOP__3(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__3\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __Vdly__fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_acc;
    __Vdly__fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_acc = 0;
    // Body
    __Vdly__fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_acc 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_acc;
    if (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__rst) {
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__valid_out = 0U;
        __Vdly__fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_acc = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_valid = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__accumulator = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_valid = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_bias = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_clear = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_product = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_valid = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_bias = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_clear = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_weight = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_act = 0U;
    } else if (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__en) {
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__valid_out 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_valid;
        if (((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_valid) 
             | (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_clear))) {
            __Vdly__fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_acc 
                = ((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_clear)
                    ? vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_bias
                    : (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_acc 
                       + (((- (IData)((1U & ((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_product) 
                                             >> 0x0fU)))) 
                           << 0x00000010U) | (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_product))));
        }
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_valid 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_valid;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__accumulator 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_acc;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_valid 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_valid;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_bias 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_bias;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_clear 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_clear;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_product 
            = (0x0000ffffU & VL_MULS_III(16, (0x0000ffffU 
                                              & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_weight))), 
                                         (0x0000ffffU 
                                          & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_act)))));
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_valid = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_bias = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_clear 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__clear;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_weight = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_act = 0U;
    }
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_3 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__valid_out;
    vlSelfRef.fc_layer__DOT__v3 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_3;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_acc 
        = __Vdly__fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_acc;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_3 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__accumulator;
    vlSelfRef.fc_layer__DOT__mac_acc_3 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_3;
}

void Vtop___024root___nba_sequent__TOP__4(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__4\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __Vdly__fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_acc;
    __Vdly__fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_acc = 0;
    // Body
    __Vdly__fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_acc 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_acc;
    if (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__rst) {
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__valid_out = 0U;
        __Vdly__fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_acc = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_valid = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__accumulator = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_valid = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_clear = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_bias = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_product = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_valid = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_clear = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_bias = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_weight = 0U;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_act = 0U;
    } else if (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__en) {
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__valid_out 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_valid;
        if (((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_valid) 
             | (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_clear))) {
            __Vdly__fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_acc 
                = ((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_clear)
                    ? vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_bias
                    : (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_acc 
                       + (((- (IData)((1U & ((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_product) 
                                             >> 0x0fU)))) 
                           << 0x00000010U) | (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_product))));
        }
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_valid 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_valid;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__accumulator 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_acc;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_valid 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_valid;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_clear 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_clear;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_bias 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_bias;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_product 
            = (0x0000ffffU & VL_MULS_III(16, (0x0000ffffU 
                                              & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_weight))), 
                                         (0x0000ffffU 
                                          & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_act)))));
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_valid 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__valid_in;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_clear 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__clear;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_bias 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__bias;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_weight 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__weight;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_act 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__activation;
    }
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_0 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__valid_out;
    vlSelfRef.fc_layer__DOT__v0 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_0;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_acc 
        = __Vdly__fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_acc;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_0 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__accumulator;
    vlSelfRef.fc_layer__DOT__mac_acc_0 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_0;
}

void Vtop___024root___nba_sequent__TOP__5(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__5\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__clear 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__clear;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__en 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__en;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__clear 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__clear;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__en 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__en;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__clear 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__clear;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__en 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__en;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__valid_in 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_in_0;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__clear 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__clear;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__weight 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__weight_0;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__activation 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__act_0;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__en 
        = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__en;
}

void Vtop___024root___eval_nba(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_nba\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __Vinline__nba_sequent__TOP__1___Vdly__fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_acc;
    __Vinline__nba_sequent__TOP__1___Vdly__fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_acc = 0;
    IData/*31:0*/ __Vinline__nba_sequent__TOP__2___Vdly__fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_acc;
    __Vinline__nba_sequent__TOP__2___Vdly__fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_acc = 0;
    IData/*31:0*/ __Vinline__nba_sequent__TOP__3___Vdly__fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_acc;
    __Vinline__nba_sequent__TOP__3___Vdly__fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_acc = 0;
    IData/*31:0*/ __Vinline__nba_sequent__TOP__4___Vdly__fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_acc;
    __Vinline__nba_sequent__TOP__4___Vdly__fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_acc = 0;
    // Body
    if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
        Vtop___024root___nba_sequent__TOP__0(vlSelf);
    }
    if ((0x0000000000000018ULL & vlSelfRef.__VnbaTriggered[0U])) {
        __Vinline__nba_sequent__TOP__1___Vdly__fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_acc 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_acc;
        if (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__rst) {
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__valid_out = 0U;
            __Vinline__nba_sequent__TOP__1___Vdly__fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_acc = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_valid = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__accumulator = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_valid = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_bias = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_clear = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_product = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_valid = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_bias = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_clear = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_weight = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_act = 0U;
        } else if (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__en) {
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__valid_out 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_valid;
            if (((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_valid) 
                 | (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_clear))) {
                __Vinline__nba_sequent__TOP__1___Vdly__fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_acc 
                    = ((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_clear)
                        ? vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_bias
                        : (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_acc 
                           + (((- (IData)((1U & ((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_product) 
                                                 >> 0x0fU)))) 
                               << 0x00000010U) | (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_product))));
            }
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_valid 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_valid;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__accumulator 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_acc;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_valid 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_valid;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_bias 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_bias;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_clear 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_clear;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_product 
                = (0x0000ffffU & VL_MULS_III(16, (0x0000ffffU 
                                                  & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_weight))), 
                                             (0x0000ffffU 
                                              & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_act)))));
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_valid = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_bias = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_clear 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__clear;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_weight = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_act = 0U;
        }
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_1 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__valid_out;
        vlSelfRef.fc_layer__DOT__v1 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_1;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_acc 
            = __Vinline__nba_sequent__TOP__1___Vdly__fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_acc;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_1 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__accumulator;
        vlSelfRef.fc_layer__DOT__mac_acc_1 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_1;
    }
    if ((0x0000000000000060ULL & vlSelfRef.__VnbaTriggered[0U])) {
        __Vinline__nba_sequent__TOP__2___Vdly__fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_acc 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_acc;
        if (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__rst) {
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__valid_out = 0U;
            __Vinline__nba_sequent__TOP__2___Vdly__fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_acc = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_valid = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__accumulator = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_valid = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_bias = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_clear = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_product = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_valid = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_bias = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_clear = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_weight = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_act = 0U;
        } else if (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__en) {
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__valid_out 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_valid;
            if (((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_valid) 
                 | (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_clear))) {
                __Vinline__nba_sequent__TOP__2___Vdly__fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_acc 
                    = ((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_clear)
                        ? vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_bias
                        : (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_acc 
                           + (((- (IData)((1U & ((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_product) 
                                                 >> 0x0fU)))) 
                               << 0x00000010U) | (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_product))));
            }
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_valid 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_valid;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__accumulator 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_acc;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_valid 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_valid;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_bias 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_bias;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_clear 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_clear;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_product 
                = (0x0000ffffU & VL_MULS_III(16, (0x0000ffffU 
                                                  & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_weight))), 
                                             (0x0000ffffU 
                                              & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_act)))));
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_valid = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_bias = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_clear 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__clear;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_weight = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_act = 0U;
        }
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_2 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__valid_out;
        vlSelfRef.fc_layer__DOT__v2 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_2;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_acc 
            = __Vinline__nba_sequent__TOP__2___Vdly__fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_acc;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_2 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__accumulator;
        vlSelfRef.fc_layer__DOT__mac_acc_2 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_2;
    }
    if ((0x0000000000000180ULL & vlSelfRef.__VnbaTriggered[0U])) {
        __Vinline__nba_sequent__TOP__3___Vdly__fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_acc 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_acc;
        if (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__rst) {
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__valid_out = 0U;
            __Vinline__nba_sequent__TOP__3___Vdly__fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_acc = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_valid = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__accumulator = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_valid = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_bias = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_clear = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_product = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_valid = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_bias = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_clear = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_weight = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_act = 0U;
        } else if (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__en) {
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__valid_out 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_valid;
            if (((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_valid) 
                 | (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_clear))) {
                __Vinline__nba_sequent__TOP__3___Vdly__fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_acc 
                    = ((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_clear)
                        ? vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_bias
                        : (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_acc 
                           + (((- (IData)((1U & ((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_product) 
                                                 >> 0x0fU)))) 
                               << 0x00000010U) | (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_product))));
            }
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_valid 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_valid;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__accumulator 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_acc;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_valid 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_valid;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_bias 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_bias;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_clear 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_clear;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_product 
                = (0x0000ffffU & VL_MULS_III(16, (0x0000ffffU 
                                                  & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_weight))), 
                                             (0x0000ffffU 
                                              & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_act)))));
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_valid = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_bias = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_clear 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__clear;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_weight = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_act = 0U;
        }
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_3 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__valid_out;
        vlSelfRef.fc_layer__DOT__v3 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_3;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_acc 
            = __Vinline__nba_sequent__TOP__3___Vdly__fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_acc;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_3 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__accumulator;
        vlSelfRef.fc_layer__DOT__mac_acc_3 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_3;
    }
    if ((6ULL & vlSelfRef.__VnbaTriggered[0U])) {
        __Vinline__nba_sequent__TOP__4___Vdly__fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_acc 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_acc;
        if (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__rst) {
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__valid_out = 0U;
            __Vinline__nba_sequent__TOP__4___Vdly__fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_acc = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_valid = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__accumulator = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_valid = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_clear = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_bias = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_product = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_valid = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_clear = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_bias = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_weight = 0U;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_act = 0U;
        } else if (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__en) {
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__valid_out 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_valid;
            if (((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_valid) 
                 | (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_clear))) {
                __Vinline__nba_sequent__TOP__4___Vdly__fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_acc 
                    = ((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_clear)
                        ? vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_bias
                        : (vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_acc 
                           + (((- (IData)((1U & ((IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_product) 
                                                 >> 0x0fU)))) 
                               << 0x00000010U) | (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_product))));
            }
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_valid 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_valid;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__accumulator 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_acc;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_valid 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_valid;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_clear 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_clear;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_bias 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_bias;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_product 
                = (0x0000ffffU & VL_MULS_III(16, (0x0000ffffU 
                                                  & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_weight))), 
                                             (0x0000ffffU 
                                              & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_act)))));
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_valid 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__valid_in;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_clear 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__clear;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_bias 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__bias;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_weight 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__weight;
            vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_act 
                = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__activation;
        }
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_0 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__valid_out;
        vlSelfRef.fc_layer__DOT__v0 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_0;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_acc 
            = __Vinline__nba_sequent__TOP__4___Vdly__fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_acc;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_0 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__accumulator;
        vlSelfRef.fc_layer__DOT__mac_acc_0 = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__acc_0;
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__clear 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__clear;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__en 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__en;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__clear 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__clear;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__en 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__en;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__clear 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__clear;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__en 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__en;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__valid_in 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_in_0;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__clear 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__clear;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__weight 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__weight_0;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__activation 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__act_0;
        vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u0__DOT__en 
            = vlSelfRef.fc_layer__DOT__u_mac_array__DOT__en;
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
            VL_FATAL_MT("/home/ak_4682/mnist_cnn_asic/rtl/fc/fc_layer.v", 8, "", "DIDNOTCONVERGE: Input combinational region did not converge after '--converge-limit' of 10000 tries");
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
            VL_FATAL_MT("/home/ak_4682/mnist_cnn_asic/rtl/fc/fc_layer.v", 8, "", "DIDNOTCONVERGE: NBA region did not converge after '--converge-limit' of 10000 tries");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        vlSelfRef.__VactIterCount = 0U;
        do {
            if (VL_UNLIKELY(((0x00002710U < vlSelfRef.__VactIterCount)))) {
#ifdef VL_DEBUG
                Vtop___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
                VL_FATAL_MT("/home/ak_4682/mnist_cnn_asic/rtl/fc/fc_layer.v", 8, "", "DIDNOTCONVERGE: Active region did not converge after '--converge-limit' of 10000 tries");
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
    if (VL_UNLIKELY(((vlSelfRef.start & 0xfeU)))) {
        Verilated::overWidthError("start");
    }
    if (VL_UNLIKELY(((vlSelfRef.input_len & 0xf800U)))) {
        Verilated::overWidthError("input_len");
    }
    if (VL_UNLIKELY(((vlSelfRef.requant_shift & 0xfcU)))) {
        Verilated::overWidthError("requant_shift");
    }
}
#endif  // VL_DEBUG
