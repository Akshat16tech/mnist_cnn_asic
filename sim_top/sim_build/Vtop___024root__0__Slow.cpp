// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtop.h for the primary calling header

#include "Vtop__pch.h"

VL_ATTR_COLD void Vtop___024root___eval_static(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_static\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 18274491063164822859ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__requant_relu__Vstatic__scaled = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 7139158441051254123ull);
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__clk__0 
        = vlSelfRef.mnist_cnn_top__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_axi__DOT__clk__0 
        = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fsm__DOT__clk__0 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_bias_rom__DOT__clk__0 
        = vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_img_buf__DOT__clk__0 
        = vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_feat_buf__DOT__clk__0 
        = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__clk__0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__clk__0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__rst__0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__rst;
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__clk__0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__rst__0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__rst;
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__clk__0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__rst__0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__rst;
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__clk__0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__rst__0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__rst;
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__clk__0 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clk__0 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__rst__0 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__rst;
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clk__0 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__rst__0 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__rst;
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clk__0 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__rst__0 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__rst;
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clk__0 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__rst__0 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__rst;
}

VL_ATTR_COLD void Vtop___024root___eval_static__TOP(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_static__TOP\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 18274491063164822859ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__requant_relu__Vstatic__scaled = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 7139158441051254123ull);
}

VL_ATTR_COLD void Vtop___024root___eval_initial(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_initial\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_in_1) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7850, 0U, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_in_1);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_in_1 = 0U;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__weight_1) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7868, 0U, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__weight_1);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__weight_1 = 0U;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__bias_1) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 7964, 0U, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__bias_1);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__bias_1 = 0U;
    }
    VL_READMEM_N(true, 8, 53704, 0, "/home/ak_4682/mnist_cnn_asic/weights/hex/weights_all.hex"s
                 ,  &(vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__rom)
                 , 0, ~0ULL);
    VL_READMEM_N(true, 32, 162, 0, "weights/hex/conv1_bias.hex"s
                 ,  &(vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__mem)
                 , 0U, 7U);
    VL_READMEM_N(true, 32, 162, 0, "weights/hex/conv2_bias.hex"s
                 ,  &(vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__mem)
                 , 8U, 0x00000017U);
    VL_READMEM_N(true, 32, 162, 0, "weights/hex/fc1_bias.hex"s
                 ,  &(vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__mem)
                 , 0x00000018U, 0x00000097U);
    VL_READMEM_N(true, 32, 162, 0, "weights/hex/fc2_bias.hex"s
                 ,  &(vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__mem)
                 , 0x00000098U, 0x000000a1U);
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_in_1 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_in_2 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_in_3 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__weight_1 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__weight_2 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__weight_3 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__act_1 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__act_2 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__act_3 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__bias_1 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__bias_2 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__bias_3 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__valid_in = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__weight = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__activation = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__bias = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__valid_in = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__weight = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__activation = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__bias = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__valid_in = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__weight = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__activation = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__bias = 0U;
}

VL_ATTR_COLD void Vtop___024root___eval_initial__TOP(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_initial__TOP\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_in_1) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7850, 0U, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_in_1);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_in_1 = 0U;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__weight_1) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7868, 0U, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__weight_1);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__weight_1 = 0U;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__bias_1) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 7964, 0U, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__bias_1);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__bias_1 = 0U;
    }
    VL_READMEM_N(true, 8, 53704, 0, "/home/ak_4682/mnist_cnn_asic/weights/hex/weights_all.hex"s
                 ,  &(vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__rom)
                 , 0, ~0ULL);
    VL_READMEM_N(true, 32, 162, 0, "weights/hex/conv1_bias.hex"s
                 ,  &(vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__mem)
                 , 0U, 7U);
    VL_READMEM_N(true, 32, 162, 0, "weights/hex/conv2_bias.hex"s
                 ,  &(vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__mem)
                 , 8U, 0x00000017U);
    VL_READMEM_N(true, 32, 162, 0, "weights/hex/fc1_bias.hex"s
                 ,  &(vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__mem)
                 , 0x00000018U, 0x00000097U);
    VL_READMEM_N(true, 32, 162, 0, "weights/hex/fc2_bias.hex"s
                 ,  &(vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__mem)
                 , 0x00000098U, 0x000000a1U);
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_in_1 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_in_2 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_in_3 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__weight_1 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__weight_2 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__weight_3 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__act_1 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__act_2 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__act_3 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__bias_1 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__bias_2 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__bias_3 = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__valid_in = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__weight = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__activation = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__bias = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__valid_in = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__weight = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__activation = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__bias = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__valid_in = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__weight = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__activation = 0U;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__bias = 0U;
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
            VL_FATAL_MT("/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 5, "", "DIDNOTCONVERGE: Settle region did not converge after '--converge-limit' of 10000 tries");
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

VL_ATTR_COLD void Vtop___024root___stl_sequent__TOP__0(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___stl_sequent__TOP__0\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_pix_cnt) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_pix_cnt))) {
        VL_COV_TOGGLE_CHG_ST_I(2, vlSymsp->__Vcoverage + 1232, vlSelfRef.mnist_cnn_top__DOT__pool_pix_cnt, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_pix_cnt);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_pix_cnt 
            = vlSelfRef.mnist_cnn_top__DOT__pool_pix_cnt;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_out_cnt) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_out_cnt))) {
        VL_COV_TOGGLE_CHG_ST_I(11, vlSymsp->__Vcoverage + 1236, vlSelfRef.mnist_cnn_top__DOT__pool_out_cnt, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_out_cnt);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_out_cnt 
            = vlSelfRef.mnist_cnn_top__DOT__pool_out_cnt;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_total) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_total))) {
        VL_COV_TOGGLE_CHG_ST_I(11, vlSymsp->__Vcoverage + 1258, vlSelfRef.mnist_cnn_top__DOT__pool_total, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_total);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_total 
            = vlSelfRef.mnist_cnn_top__DOT__pool_total;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_p0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_p0))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1280, vlSelfRef.mnist_cnn_top__DOT__pool_p0, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_p0);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_p0 
            = vlSelfRef.mnist_cnn_top__DOT__pool_p0;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_p1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_p1))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1296, vlSelfRef.mnist_cnn_top__DOT__pool_p1, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_p1);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_p1 
            = vlSelfRef.mnist_cnn_top__DOT__pool_p1;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_p2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_p2))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1312, vlSelfRef.mnist_cnn_top__DOT__pool_p2, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_p2);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_p2 
            = vlSelfRef.mnist_cnn_top__DOT__pool_p2;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_reg) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_en_reg))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1328, vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_reg, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_en_reg);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_en_reg 
            = vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_reg;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_wr_addr_reg) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_addr_reg))) {
        VL_COV_TOGGLE_CHG_ST_I(13, vlSymsp->__Vcoverage + 1330, vlSelfRef.mnist_cnn_top__DOT__pool_wr_addr_reg, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_addr_reg);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_addr_reg 
            = vlSelfRef.mnist_cnn_top__DOT__pool_wr_addr_reg;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_done_r) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_done_r))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1356, vlSelfRef.mnist_cnn_top__DOT__pool_done_r, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_done_r);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_done_r 
            = vlSelfRef.mnist_cnn_top__DOT__pool_done_r;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awready) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_awready))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1392, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awready, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_awready);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_awready 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awready;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wready) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_wready))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1460, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wready, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_wready);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_wready 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wready;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bresp) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_bresp))) {
        VL_COV_TOGGLE_CHG_ST_I(2, vlSymsp->__Vcoverage + 1462, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bresp, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_bresp);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_bresp 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bresp;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bvalid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_bvalid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1466, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bvalid, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_bvalid);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_bvalid 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bvalid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_arready) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_arready))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1480, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_arready, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_arready);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_arready 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_arready;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rdata 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rdata)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 1482, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rdata, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rdata);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rdata 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rdata;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rresp) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rresp))) {
        VL_COV_TOGGLE_CHG_ST_I(2, vlSymsp->__Vcoverage + 1546, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rresp, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rresp);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rresp 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rresp;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rvalid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rvalid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1550, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rvalid, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rvalid);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rvalid 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rvalid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__ctrl_start) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__ctrl_start))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1554, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__ctrl_start, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__ctrl_start);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__ctrl_start 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__ctrl_start;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__img_wr_en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1568, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_en, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__img_wr_en);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__img_wr_en 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_addr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__img_wr_addr))) {
        VL_COV_TOGGLE_CHG_ST_I(10, vlSymsp->__Vcoverage + 1570, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_addr, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__img_wr_addr);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__img_wr_addr 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_addr;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_data) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__img_wr_data))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1590, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_data, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__img_wr_data);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__img_wr_data 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_data;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__done_latch) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__done_latch))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1606, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__done_latch, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__done_latch);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__done_latch 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__done_latch;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_start) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_start))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1614, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_start, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_start);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_start 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_start;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_0))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 1618, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_0, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_0);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_0;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_1))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 1650, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_1, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_1);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_1;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_2))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 1682, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_2, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_2);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_2;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_3))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 1714, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_3, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_3);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_3;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_bias_addr_0))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1746, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_0, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_bias_addr_0);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_bias_addr_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_0;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_bias_addr_1))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1762, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_1, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_bias_addr_1);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_bias_addr_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_1;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_bias_addr_2))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1778, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_2, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_bias_addr_2);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_bias_addr_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_2;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_bias_addr_3))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1794, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_3, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_bias_addr_3);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_bias_addr_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_3;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_start) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_start))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1810, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_start, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_start);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_start 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_start;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_valid_in) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_valid_in))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1812, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_valid_in, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_valid_in);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_valid_in 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_valid_in;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_start) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_start))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1816, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_start, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_start);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_start 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_start;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_neuron_base) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_neuron_base))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 1820, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_neuron_base, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_neuron_base);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_neuron_base 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_neuron_base;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_input_len) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_input_len))) {
        VL_COV_TOGGLE_CHG_ST_I(11, vlSymsp->__Vcoverage + 1852, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_input_len, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_input_len);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_input_len 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_input_len;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1874, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_en, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_en);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_en 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_bank) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_bank))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1876, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_bank, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_bank);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_bank 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_bank;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_addr))) {
        VL_COV_TOGGLE_CHG_ST_I(13, vlSymsp->__Vcoverage + 1878, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_addr);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_addr 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_data) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_data))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1904, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_data, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_data);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_data 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_data;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_rd_en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1920, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_en, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_rd_en);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_rd_en 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_bank) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_rd_bank))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1922, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_bank, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_rd_bank);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_rd_bank 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_bank;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_addr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_rd_addr))) {
        VL_COV_TOGGLE_CHG_ST_I(13, vlSymsp->__Vcoverage + 1924, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_addr, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_rd_addr);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_rd_addr 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_addr;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__img_rd_en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__img_rd_en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1950, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__img_rd_en, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__img_rd_en);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__img_rd_en 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__img_rd_en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__img_rd_addr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__img_rd_addr))) {
        VL_COV_TOGGLE_CHG_ST_I(10, vlSymsp->__Vcoverage + 1952, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__img_rd_addr, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__img_rd_addr);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__img_rd_addr 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__img_rd_addr;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__bias_addr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__bias_addr))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1972, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__bias_addr, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__bias_addr);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__bias_addr 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__bias_addr;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__state) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__state))) {
        VL_COV_TOGGLE_CHG_ST_I(4, vlSymsp->__Vcoverage + 2308, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__state, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__state);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__state 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__state;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__inference_done) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__inference_done))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 2316, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__inference_done, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__inference_done);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__inference_done 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__inference_done;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__busy) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__busy))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 2318, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__busy, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__busy);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__busy 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__busy;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__result_class) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__result_class))) {
        VL_COV_TOGGLE_CHG_ST_I(4, vlSymsp->__Vcoverage + 2320, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__result_class, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__result_class);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__result_class 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__result_class;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_requant_shift) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_requant_shift))) {
        VL_COV_TOGGLE_CHG_ST_I(2, vlSymsp->__Vcoverage + 2328, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_requant_shift, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_requant_shift);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_requant_shift 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_requant_shift;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__sub) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__sub))) {
        VL_COV_TOGGLE_CHG_ST_I(2, vlSymsp->__Vcoverage + 2332, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__sub, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__sub);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__sub 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__sub;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pixel_cnt))) {
        VL_COV_TOGGLE_CHG_ST_I(10, vlSymsp->__Vcoverage + 2336, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pixel_cnt);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pixel_cnt 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__filter_cnt))) {
        VL_COV_TOGGLE_CHG_ST_I(5, vlSymsp->__Vcoverage + 2356, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__filter_cnt);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__filter_cnt 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__neuron_cnt))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 2366, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__neuron_cnt);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__neuron_cnt 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_rd_cnt) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_rd_cnt))) {
        VL_COV_TOGGLE_CHG_ST_I(13, vlSymsp->__Vcoverage + 2382, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_rd_cnt, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_rd_cnt);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_rd_cnt 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_rd_cnt;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__argmax_cnt) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__argmax_cnt))) {
        VL_COV_TOGGLE_CHG_ST_I(4, vlSymsp->__Vcoverage + 2408, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__argmax_cnt, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__argmax_cnt);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__argmax_cnt 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__argmax_cnt;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__wr4_cnt))) {
        VL_COV_TOGGLE_CHG_ST_I(2, vlSymsp->__Vcoverage + 2416, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__wr4_cnt);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__wr4_cnt 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__max_val 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__max_val)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 2420, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__max_val, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__max_val);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__max_val 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__max_val;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__data_out 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__data_out)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 2912, vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__data_out, vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__data_out);
        vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__data_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__data_out;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_data) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__rd_data))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 3040, vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_data, vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__rd_data);
        vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__rd_data 
            = vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_data;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_data) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rd_data))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 3136, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_data, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rd_data);
        vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rd_data 
            = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_data;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_addr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__rom_addr))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 3174, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_addr, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__rom_addr);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__rom_addr 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_addr;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_0 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_0)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 3606, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_0;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_1 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_1)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 3670, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_1;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_2 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_2)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 3734, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_2;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_3 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_3)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 3798, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_3;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3862, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_valid, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__done) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__done))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3864, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__done, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__done);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__done 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__done;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__state) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__state))) {
        VL_COV_TOGGLE_CHG_ST_I(3, vlSymsp->__Vcoverage + 3866, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__state, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__state);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__state 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__state;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_cnt) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_cnt))) {
        VL_COV_TOGGLE_CHG_ST_I(4, vlSymsp->__Vcoverage + 3872, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_cnt, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_cnt);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_cnt 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_cnt;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__flush_cnt) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__flush_cnt))) {
        VL_COV_TOGGLE_CHG_ST_I(4, vlSymsp->__Vcoverage + 3880, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__flush_cnt, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__flush_cnt);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__flush_cnt 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__flush_cnt;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__clear_cnt) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__clear_cnt))) {
        VL_COV_TOGGLE_CHG_ST_I(2, vlSymsp->__Vcoverage + 3888, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__clear_cnt, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__clear_cnt);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__clear_cnt 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__clear_cnt;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3892, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_en, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_en);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_en 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3894, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_clear;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_0))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3896, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_0;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_1))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3898, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_1;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_2))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3900, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_2;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_3))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3902, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_3;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_0 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_0)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 3904, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_0;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_1 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_1)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 3968, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_1;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_2 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_2)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 4032, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_2;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_3 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_3)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 4096, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_3;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_base_0))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 4160, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_base_0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_base_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_0;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_base_1))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 4192, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_base_1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_base_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_1;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_base_2))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 4224, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_base_2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_base_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_2;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_base_3))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 4256, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_base_3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_base_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_3;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r0))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4288, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r0;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r1))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4304, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r1;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r2))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4320, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r2;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r3))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4336, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r3;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__a_r) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__a_r))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4352, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__a_r, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__a_r);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__a_r 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__a_r;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__accumulator 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__accumulator)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 5402, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__accumulator, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__accumulator);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__accumulator;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__valid_out) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_out))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5466, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__valid_out, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_out);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__valid_out;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_weight) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_weight))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 5468, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_weight, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_weight);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_weight 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_weight;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_act) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_act))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 5484, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_act, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_act);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_act 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_act;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5500, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_valid, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5502, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 5504, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_bias, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_bias;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_product) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_product))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 5568, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_product, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_product);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_product 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_product;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5600, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_valid, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5602, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 5604, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_bias, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_bias;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s3_acc 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s3_acc)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 5668, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s3_acc, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s3_acc);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s3_acc 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s3_acc;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s3_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s3_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5732, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s3_valid, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s3_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s3_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s3_valid;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__accumulator 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__accumulator)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 5840, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__accumulator, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__accumulator);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__accumulator;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__valid_out) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__valid_out))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5904, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__valid_out, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__valid_out);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__valid_out;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_weight) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_weight))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 5906, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_weight, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_weight);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_weight 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_weight;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_act) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_act))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 5922, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_act, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_act);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_act 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_act;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5938, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_valid, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5940, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 5942, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_bias, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_bias;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_product) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_product))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 6006, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_product, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_product);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_product 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_product;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6038, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_valid, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6040, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 6042, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_bias, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_bias;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s3_acc 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s3_acc)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 6106, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s3_acc, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s3_acc);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s3_acc 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s3_acc;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s3_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s3_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6170, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s3_valid, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s3_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s3_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s3_valid;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__accumulator 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__accumulator)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 6278, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__accumulator, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__accumulator);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__accumulator;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__valid_out) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__valid_out))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6342, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__valid_out, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__valid_out);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__valid_out;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_weight) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_weight))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 6344, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_weight, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_weight);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_weight 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_weight;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_act) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_act))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 6360, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_act, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_act);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_act 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_act;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6376, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_valid, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6378, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 6380, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_bias, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_bias;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_product) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_product))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 6444, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_product, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_product);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_product 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_product;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6476, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_valid, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6478, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 6480, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_bias, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_bias;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s3_acc 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s3_acc)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 6544, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s3_acc, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s3_acc);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s3_acc 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s3_acc;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s3_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s3_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6608, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s3_valid, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s3_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s3_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s3_valid;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__accumulator 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__accumulator)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 6716, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__accumulator, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__accumulator);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__accumulator;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__valid_out) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__valid_out))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6780, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__valid_out, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__valid_out);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__valid_out;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_weight) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_weight))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 6782, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_weight, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_weight);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_weight 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_weight;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_act) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_act))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 6798, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_act, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_act);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_act 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_act;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6814, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_valid, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6816, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 6818, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_bias, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_bias;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_product) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_product))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 6882, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_product, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_product);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_product 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_product;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6914, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_valid, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6916, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 6918, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_bias, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_bias;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s3_acc 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s3_acc)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 6982, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s3_acc, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s3_acc);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s3_acc 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s3_acc;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s3_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s3_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7046, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s3_valid, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s3_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s3_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s3_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rom_addr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__rom_addr))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 7284, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rom_addr, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__rom_addr);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__rom_addr 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rom_addr;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_relu) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__out_relu))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7332, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_relu, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__out_relu);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__out_relu 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_relu;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_acc 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__out_acc)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 7348, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_acc, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__out_acc);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__out_acc 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_acc;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__out_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7480, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_valid, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__out_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__out_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__done) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__done))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7482, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__done, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__done);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__done 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__done;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_cnt) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_cnt))) {
        VL_COV_TOGGLE_CHG_ST_I(11, vlSymsp->__Vcoverage + 7484, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_cnt, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_cnt);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_cnt 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_cnt;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__flush_cnt) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__flush_cnt))) {
        VL_COV_TOGGLE_CHG_ST_I(3, vlSymsp->__Vcoverage + 7506, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__flush_cnt, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__flush_cnt);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__flush_cnt 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__flush_cnt;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__clear_cnt) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__clear_cnt))) {
        VL_COV_TOGGLE_CHG_ST_I(2, vlSymsp->__Vcoverage + 7512, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__clear_cnt, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__clear_cnt);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__clear_cnt 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__clear_cnt;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__w_r) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__w_r))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7516, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__w_r, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__w_r);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__w_r 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__w_r;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__a_r) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__a_r))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7532, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__a_r, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__a_r);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__a_r 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__a_r;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__state) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__state))) {
        VL_COV_TOGGLE_CHG_ST_I(3, vlSymsp->__Vcoverage + 7548, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__state, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__state);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__state 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__state;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7554, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_en, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_en);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_en 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7556, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_clear;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7558, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_valid, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_valid;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__accumulator 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__accumulator)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 8398, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__accumulator, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__accumulator);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__accumulator;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_out) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_out))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8462, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_out, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_out);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_out;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_weight) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_weight))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 8464, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_weight, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_weight);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_weight 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_weight;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_act) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_act))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 8480, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_act, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_act);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_act 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_act;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8496, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_valid, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8498, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 8500, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_bias, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_bias;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_product) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_product))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 8564, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_product, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_product);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_product 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_product;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8596, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_valid, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8598, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 8600, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_bias, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_bias;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s3_acc 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s3_acc)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 8664, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s3_acc, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s3_acc);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s3_acc 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s3_acc;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s3_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s3_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8728, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s3_valid, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s3_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s3_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s3_valid;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__accumulator 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__accumulator)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 8738, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__accumulator, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__accumulator);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__accumulator;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__valid_out) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__valid_out))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8802, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__valid_out, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__valid_out);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__valid_out;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_weight) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_weight))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 8804, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_weight, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_weight);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_weight 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_weight;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_act) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_act))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 8820, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_act, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_act);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_act 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_act;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8836, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_valid, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8838, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 8840, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_bias, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_bias;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_product) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_product))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 8904, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_product, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_product);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_product 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_product;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8936, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_valid, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8938, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 8940, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_bias, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_bias;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s3_acc 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s3_acc)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 9004, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s3_acc, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s3_acc);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s3_acc 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s3_acc;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s3_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s3_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9068, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s3_valid, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s3_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s3_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s3_valid;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__accumulator 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__accumulator)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 9078, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__accumulator, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__accumulator);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__accumulator;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__valid_out) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__valid_out))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9142, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__valid_out, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__valid_out);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__valid_out;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_weight) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_weight))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 9144, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_weight, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_weight);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_weight 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_weight;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_act) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_act))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 9160, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_act, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_act);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_act 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_act;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9176, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_valid, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9178, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 9180, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_bias, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_bias;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_product) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_product))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 9244, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_product, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_product);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_product 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_product;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9276, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_valid, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9278, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 9280, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_bias, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_bias;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s3_acc 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s3_acc)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 9344, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s3_acc, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s3_acc);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s3_acc 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s3_acc;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s3_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s3_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9408, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s3_valid, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s3_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s3_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s3_valid;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__accumulator 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__accumulator)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 9418, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__accumulator, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__accumulator);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__accumulator;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__valid_out) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__valid_out))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9482, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__valid_out, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__valid_out);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__valid_out;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_weight) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_weight))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 9484, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_weight, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_weight);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_weight 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_weight;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_act) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_act))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 9500, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_act, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_act);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_act 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_act;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9516, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_valid, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9518, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 9520, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_bias, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_bias;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_product) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_product))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 9584, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_product, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_product);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_product 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_product;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9616, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_valid, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9618, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 9620, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_bias, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_bias;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s3_acc 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s3_acc)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 9684, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s3_acc, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s3_acc);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s3_acc 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s3_acc;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s3_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s3_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9748, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s3_valid, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s3_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s3_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s3_valid;
    }
    vlSelfRef.mnist_cnn_top__DOT__pool_start_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_start;
    vlSelfRef.mnist_cnn_top__DOT__pool_valid_in_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_valid_in;
    vlSelfRef.mnist_cnn_top__DOT__fc_out_relu_w = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_relu;
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc1_nb 
        = (0x0000ffffU & ((IData)(0x04c8U) + (VL_SHIFTL_III(16,16,32, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt), 8U) 
                                              + (VL_SHIFTL_III(16,16,32, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt), 7U) 
                                                 + 
                                                 VL_SHIFTL_III(16,16,32, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt), 4U)))));
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc2_nb 
        = (0x0000ffffU & ((IData)(0xccc8U) + (0x00000780U 
                                              & ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt) 
                                                 << 7U))));
    vlSelfRef.mnist_cnn_top__DOT__s_awready = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awready;
    vlSelfRef.mnist_cnn_top__DOT__s_wready = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wready;
    vlSelfRef.mnist_cnn_top__DOT__s_bresp = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bresp;
    vlSelfRef.mnist_cnn_top__DOT__s_bvalid = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bvalid;
    vlSelfRef.mnist_cnn_top__DOT__s_arready = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_arready;
    vlSelfRef.mnist_cnn_top__DOT__s_rdata = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rdata;
    vlSelfRef.mnist_cnn_top__DOT__s_rresp = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rresp;
    vlSelfRef.mnist_cnn_top__DOT__s_rvalid = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rvalid;
    vlSelfRef.mnist_cnn_top__DOT__s_awaddr = vlSelfRef.s_awaddr;
    vlSelfRef.mnist_cnn_top__DOT__s_awvalid = vlSelfRef.s_awvalid;
    vlSelfRef.mnist_cnn_top__DOT__s_wdata = vlSelfRef.s_wdata;
    vlSelfRef.mnist_cnn_top__DOT__s_wvalid = vlSelfRef.s_wvalid;
    vlSelfRef.mnist_cnn_top__DOT__s_bready = vlSelfRef.s_bready;
    vlSelfRef.mnist_cnn_top__DOT__s_araddr = vlSelfRef.s_araddr;
    vlSelfRef.mnist_cnn_top__DOT__s_arvalid = vlSelfRef.s_arvalid;
    vlSelfRef.mnist_cnn_top__DOT__s_rready = vlSelfRef.s_rready;
    vlSelfRef.mnist_cnn_top__DOT__pool_done_w = vlSelfRef.mnist_cnn_top__DOT__pool_done_r;
    vlSelfRef.mnist_cnn_top__DOT__ctrl_start = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__ctrl_start;
    vlSelfRef.mnist_cnn_top__DOT__img_wr_en_w = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_en;
    vlSelfRef.mnist_cnn_top__DOT__img_wr_addr_w = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_addr;
    vlSelfRef.mnist_cnn_top__DOT__img_wr_data_w = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_data;
    vlSelfRef.mnist_cnn_top__DOT__conv_start_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_start;
    vlSelfRef.mnist_cnn_top__DOT__fc_start_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_start;
    vlSelfRef.mnist_cnn_top__DOT__conv_done_w = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__done;
    vlSelfRef.mnist_cnn_top__DOT__fc_done_w = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__done;
    vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_0_w 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_0;
    vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_1_w 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_1;
    vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_2_w 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_2;
    vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_3_w 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_3;
    vlSelfRef.mnist_cnn_top__DOT__fc_neuron_base_w 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_neuron_base;
    vlSelfRef.mnist_cnn_top__DOT__fc_input_len_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_input_len;
    vlSelfRef.mnist_cnn_top__DOT__act_rd_en_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_en;
    vlSelfRef.mnist_cnn_top__DOT__act_rd_bank_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_bank;
    vlSelfRef.mnist_cnn_top__DOT__act_rd_addr_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_addr;
    vlSelfRef.mnist_cnn_top__DOT__img_rd_en_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__img_rd_en;
    vlSelfRef.mnist_cnn_top__DOT__img_rd_addr_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__img_rd_addr;
    vlSelfRef.mnist_cnn_top__DOT__conv_out_0_w = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_0;
    vlSelfRef.mnist_cnn_top__DOT__conv_out_1_w = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_1;
    vlSelfRef.mnist_cnn_top__DOT__conv_out_2_w = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_2;
    vlSelfRef.mnist_cnn_top__DOT__conv_out_3_w = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_3;
    vlSelfRef.mnist_cnn_top__DOT__fc_out_acc_w = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_acc;
    vlSelfRef.mnist_cnn_top__DOT__fc_requant_shift_w 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_requant_shift;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_0;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_1 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_1;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_2 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_2;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_3 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_3;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_0;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_1 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_1;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_2 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_2;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_3 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_3;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r0;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_1 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r1;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_2 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r2;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_3 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r3;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__a_r;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_1 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__a_r;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_2 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__a_r;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_3 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__a_r;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__accumulator;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_1 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__accumulator;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_2 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__accumulator;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_3 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__accumulator;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__valid_out;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_1 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__valid_out;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_2 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__valid_out;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_3 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__valid_out;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__weight_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__w_r;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__act_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__a_r;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_in_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_valid;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__accumulator;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_1 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__accumulator;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_2 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__accumulator;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_3 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__accumulator;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_out;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_1 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__valid_out;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_2 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__valid_out;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_3 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__valid_out;
    vlSelfRef.mnist_cnn_top__DOT__fsm_inference_done 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__inference_done;
    vlSelfRef.mnist_cnn_top__DOT__fsm_busy = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__busy;
    vlSelfRef.mnist_cnn_top__DOT__fsm_result_class 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__result_class;
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f0 = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt;
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f1 = 
        (0x0000001fU & ((IData)(1U) + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt)));
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f2 = 
        (0x0000001fU & ((IData)(2U) + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt)));
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f3 = 
        (0x0000001fU & ((IData)(3U) + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt)));
    vlSelfRef.mnist_cnn_top__DOT__act_wr_en_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_en;
    vlSelfRef.mnist_cnn_top__DOT__conv_bias_addr_0_w 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_0;
    vlSelfRef.mnist_cnn_top__DOT__bias_addr_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__bias_addr;
    vlSelfRef.mnist_cnn_top__DOT__pool_wr_addr_r = vlSelfRef.mnist_cnn_top__DOT__pool_wr_addr_reg;
    vlSelfRef.mnist_cnn_top__DOT__act_wr_addr_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr;
    vlSelfRef.mnist_cnn_top__DOT__act_wr_data_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_data;
    vlSelfRef.mnist_cnn_top__DOT__img_rd_data_w = vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_data;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__en 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_en;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clear 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_clear;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__en 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_en;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clear 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_clear;
    vlSelfRef.mnist_cnn_top__DOT__act_wr_bank_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_bank;
    vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_0 
        = vlSelfRef.mnist_cnn_top__DOT__pool_p0;
    vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_1 
        = vlSelfRef.mnist_cnn_top__DOT__pool_p1;
    vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_2 
        = vlSelfRef.mnist_cnn_top__DOT__pool_p2;
    vlSelfRef.mnist_cnn_top__DOT__fc_rom_addr_w = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rom_addr;
    vlSelfRef.mnist_cnn_top__DOT__conv_rom_addr_w = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_addr;
    vlSelfRef.mnist_cnn_top__DOT__bias_data_w = vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__data_out;
    vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_r = vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_reg;
    vlSelfRef.mnist_cnn_top__DOT__fsm_state = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__state;
    vlSelfRef.mnist_cnn_top__DOT__rst = vlSelfRef.rst;
    vlSelfRef.mnist_cnn_top__DOT__clk = vlSelfRef.clk;
    vlSelfRef.mnist_cnn_top__DOT__act_rd_data_w = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_data;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_start_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_start_w))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 250, vlSelfRef.mnist_cnn_top__DOT__pool_start_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_start_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_start_w 
            = vlSelfRef.mnist_cnn_top__DOT__pool_start_w;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_valid_in_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_valid_in_w))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 252, vlSelfRef.mnist_cnn_top__DOT__pool_valid_in_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_valid_in_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_valid_in_w 
            = vlSelfRef.mnist_cnn_top__DOT__pool_valid_in_w;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__fc_out_relu_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_out_relu_w))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1358, vlSelfRef.mnist_cnn_top__DOT__fc_out_relu_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_out_relu_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_out_relu_w 
            = vlSelfRef.mnist_cnn_top__DOT__fc_out_relu_w;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc1_nb) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc1_nb))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 2780, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc1_nb, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc1_nb);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc1_nb 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc1_nb;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc2_nb) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc2_nb))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 2812, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc2_nb, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc2_nb);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc2_nb 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc2_nb;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__s_awready) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_awready))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 14, vlSelfRef.mnist_cnn_top__DOT__s_awready, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_awready);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_awready 
            = vlSelfRef.mnist_cnn_top__DOT__s_awready;
    }
    vlSelfRef.s_awready = vlSelfRef.mnist_cnn_top__DOT__s_awready;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__s_wready) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_wready))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 82, vlSelfRef.mnist_cnn_top__DOT__s_wready, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_wready);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_wready 
            = vlSelfRef.mnist_cnn_top__DOT__s_wready;
    }
    vlSelfRef.s_wready = vlSelfRef.mnist_cnn_top__DOT__s_wready;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__s_bresp) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_bresp))) {
        VL_COV_TOGGLE_CHG_ST_I(2, vlSymsp->__Vcoverage + 84, vlSelfRef.mnist_cnn_top__DOT__s_bresp, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_bresp);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_bresp 
            = vlSelfRef.mnist_cnn_top__DOT__s_bresp;
    }
    vlSelfRef.s_bresp = vlSelfRef.mnist_cnn_top__DOT__s_bresp;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__s_bvalid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_bvalid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 88, vlSelfRef.mnist_cnn_top__DOT__s_bvalid, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_bvalid);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_bvalid 
            = vlSelfRef.mnist_cnn_top__DOT__s_bvalid;
    }
    vlSelfRef.s_bvalid = vlSelfRef.mnist_cnn_top__DOT__s_bvalid;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__s_arready) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_arready))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 102, vlSelfRef.mnist_cnn_top__DOT__s_arready, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_arready);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_arready 
            = vlSelfRef.mnist_cnn_top__DOT__s_arready;
    }
    vlSelfRef.s_arready = vlSelfRef.mnist_cnn_top__DOT__s_arready;
    if ((vlSelfRef.mnist_cnn_top__DOT__s_rdata ^ vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_rdata)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 104, vlSelfRef.mnist_cnn_top__DOT__s_rdata, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_rdata);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_rdata 
            = vlSelfRef.mnist_cnn_top__DOT__s_rdata;
    }
    vlSelfRef.s_rdata = vlSelfRef.mnist_cnn_top__DOT__s_rdata;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__s_rresp) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_rresp))) {
        VL_COV_TOGGLE_CHG_ST_I(2, vlSymsp->__Vcoverage + 168, vlSelfRef.mnist_cnn_top__DOT__s_rresp, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_rresp);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_rresp 
            = vlSelfRef.mnist_cnn_top__DOT__s_rresp;
    }
    vlSelfRef.s_rresp = vlSelfRef.mnist_cnn_top__DOT__s_rresp;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__s_rvalid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_rvalid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 172, vlSelfRef.mnist_cnn_top__DOT__s_rvalid, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_rvalid);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_rvalid 
            = vlSelfRef.mnist_cnn_top__DOT__s_rvalid;
    }
    vlSelfRef.s_rvalid = vlSelfRef.mnist_cnn_top__DOT__s_rvalid;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__s_awaddr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_awaddr))) {
        VL_COV_TOGGLE_CHG_ST_I(4, vlSymsp->__Vcoverage + 4, vlSelfRef.mnist_cnn_top__DOT__s_awaddr, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_awaddr);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_awaddr 
            = vlSelfRef.mnist_cnn_top__DOT__s_awaddr;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awaddr 
        = vlSelfRef.mnist_cnn_top__DOT__s_awaddr;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__s_awvalid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_awvalid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 12, vlSelfRef.mnist_cnn_top__DOT__s_awvalid, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_awvalid);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_awvalid 
            = vlSelfRef.mnist_cnn_top__DOT__s_awvalid;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awvalid 
        = vlSelfRef.mnist_cnn_top__DOT__s_awvalid;
    if ((vlSelfRef.mnist_cnn_top__DOT__s_wdata ^ vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_wdata)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 16, vlSelfRef.mnist_cnn_top__DOT__s_wdata, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_wdata);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_wdata 
            = vlSelfRef.mnist_cnn_top__DOT__s_wdata;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wdata 
        = vlSelfRef.mnist_cnn_top__DOT__s_wdata;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__s_wvalid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_wvalid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 80, vlSelfRef.mnist_cnn_top__DOT__s_wvalid, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_wvalid);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_wvalid 
            = vlSelfRef.mnist_cnn_top__DOT__s_wvalid;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wvalid 
        = vlSelfRef.mnist_cnn_top__DOT__s_wvalid;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__s_bready) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_bready))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 90, vlSelfRef.mnist_cnn_top__DOT__s_bready, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_bready);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_bready 
            = vlSelfRef.mnist_cnn_top__DOT__s_bready;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bready 
        = vlSelfRef.mnist_cnn_top__DOT__s_bready;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__s_araddr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_araddr))) {
        VL_COV_TOGGLE_CHG_ST_I(4, vlSymsp->__Vcoverage + 92, vlSelfRef.mnist_cnn_top__DOT__s_araddr, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_araddr);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_araddr 
            = vlSelfRef.mnist_cnn_top__DOT__s_araddr;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_araddr 
        = vlSelfRef.mnist_cnn_top__DOT__s_araddr;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__s_arvalid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_arvalid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 100, vlSelfRef.mnist_cnn_top__DOT__s_arvalid, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_arvalid);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_arvalid 
            = vlSelfRef.mnist_cnn_top__DOT__s_arvalid;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_arvalid 
        = vlSelfRef.mnist_cnn_top__DOT__s_arvalid;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__s_rready) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_rready))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 174, vlSelfRef.mnist_cnn_top__DOT__s_rready, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_rready);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_rready 
            = vlSelfRef.mnist_cnn_top__DOT__s_rready;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rready 
        = vlSelfRef.mnist_cnn_top__DOT__s_rready;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_done_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_done_w))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 258, vlSelfRef.mnist_cnn_top__DOT__pool_done_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_done_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_done_w 
            = vlSelfRef.mnist_cnn_top__DOT__pool_done_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_done 
        = vlSelfRef.mnist_cnn_top__DOT__pool_done_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__ctrl_start) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__ctrl_start))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 176, vlSelfRef.mnist_cnn_top__DOT__ctrl_start, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__ctrl_start);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__ctrl_start 
            = vlSelfRef.mnist_cnn_top__DOT__ctrl_start;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__start 
        = vlSelfRef.mnist_cnn_top__DOT__ctrl_start;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__img_wr_en_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_wr_en_w))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 190, vlSelfRef.mnist_cnn_top__DOT__img_wr_en_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_wr_en_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_wr_en_w 
            = vlSelfRef.mnist_cnn_top__DOT__img_wr_en_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__wr_en 
        = vlSelfRef.mnist_cnn_top__DOT__img_wr_en_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__img_wr_addr_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_wr_addr_w))) {
        VL_COV_TOGGLE_CHG_ST_I(10, vlSymsp->__Vcoverage + 192, vlSelfRef.mnist_cnn_top__DOT__img_wr_addr_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_wr_addr_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_wr_addr_w 
            = vlSelfRef.mnist_cnn_top__DOT__img_wr_addr_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__wr_addr 
        = vlSelfRef.mnist_cnn_top__DOT__img_wr_addr_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__img_wr_data_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_wr_data_w))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 212, vlSelfRef.mnist_cnn_top__DOT__img_wr_data_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_wr_data_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_wr_data_w 
            = vlSelfRef.mnist_cnn_top__DOT__img_wr_data_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__wr_data 
        = vlSelfRef.mnist_cnn_top__DOT__img_wr_data_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__conv_start_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_start_w))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 248, vlSelfRef.mnist_cnn_top__DOT__conv_start_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_start_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_start_w 
            = vlSelfRef.mnist_cnn_top__DOT__conv_start_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__start 
        = vlSelfRef.mnist_cnn_top__DOT__conv_start_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__fc_start_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_start_w))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 254, vlSelfRef.mnist_cnn_top__DOT__fc_start_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_start_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_start_w 
            = vlSelfRef.mnist_cnn_top__DOT__fc_start_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__start 
        = vlSelfRef.mnist_cnn_top__DOT__fc_start_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__conv_done_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_done_w))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 256, vlSelfRef.mnist_cnn_top__DOT__conv_done_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_done_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_done_w 
            = vlSelfRef.mnist_cnn_top__DOT__conv_done_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_done 
        = vlSelfRef.mnist_cnn_top__DOT__conv_done_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__fc_done_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_done_w))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 260, vlSelfRef.mnist_cnn_top__DOT__fc_done_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_done_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_done_w 
            = vlSelfRef.mnist_cnn_top__DOT__fc_done_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_done 
        = vlSelfRef.mnist_cnn_top__DOT__fc_done_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_0_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_filter_base_0_w))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 262, vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_0_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_filter_base_0_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_filter_base_0_w 
            = vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_0_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__filter_base_0 
        = vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_0_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_1_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_filter_base_1_w))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 294, vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_1_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_filter_base_1_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_filter_base_1_w 
            = vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_1_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__filter_base_1 
        = vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_1_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_2_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_filter_base_2_w))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 326, vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_2_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_filter_base_2_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_filter_base_2_w 
            = vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_2_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__filter_base_2 
        = vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_2_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_3_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_filter_base_3_w))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 358, vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_3_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_filter_base_3_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_filter_base_3_w 
            = vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_3_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__filter_base_3 
        = vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_3_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__fc_neuron_base_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_neuron_base_w))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 406, vlSelfRef.mnist_cnn_top__DOT__fc_neuron_base_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_neuron_base_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_neuron_base_w 
            = vlSelfRef.mnist_cnn_top__DOT__fc_neuron_base_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__neuron_base_addr 
        = vlSelfRef.mnist_cnn_top__DOT__fc_neuron_base_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__fc_input_len_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_input_len_w))) {
        VL_COV_TOGGLE_CHG_ST_I(11, vlSymsp->__Vcoverage + 438, vlSelfRef.mnist_cnn_top__DOT__fc_input_len_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_input_len_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_input_len_w 
            = vlSelfRef.mnist_cnn_top__DOT__fc_input_len_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__input_len 
        = vlSelfRef.mnist_cnn_top__DOT__fc_input_len_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__act_rd_en_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_rd_en_w))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 506, vlSelfRef.mnist_cnn_top__DOT__act_rd_en_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_rd_en_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_rd_en_w 
            = vlSelfRef.mnist_cnn_top__DOT__act_rd_en_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_en 
        = vlSelfRef.mnist_cnn_top__DOT__act_rd_en_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__act_rd_bank_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_rd_bank_w))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 508, vlSelfRef.mnist_cnn_top__DOT__act_rd_bank_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_rd_bank_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_rd_bank_w 
            = vlSelfRef.mnist_cnn_top__DOT__act_rd_bank_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_bank_sel 
        = vlSelfRef.mnist_cnn_top__DOT__act_rd_bank_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__act_rd_addr_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_rd_addr_w))) {
        VL_COV_TOGGLE_CHG_ST_I(13, vlSymsp->__Vcoverage + 510, vlSelfRef.mnist_cnn_top__DOT__act_rd_addr_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_rd_addr_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_rd_addr_w 
            = vlSelfRef.mnist_cnn_top__DOT__act_rd_addr_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_addr 
        = vlSelfRef.mnist_cnn_top__DOT__act_rd_addr_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__img_rd_en_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_rd_en_w))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 536, vlSelfRef.mnist_cnn_top__DOT__img_rd_en_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_rd_en_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_rd_en_w 
            = vlSelfRef.mnist_cnn_top__DOT__img_rd_en_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_en 
        = vlSelfRef.mnist_cnn_top__DOT__img_rd_en_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__img_rd_addr_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_rd_addr_w))) {
        VL_COV_TOGGLE_CHG_ST_I(10, vlSymsp->__Vcoverage + 538, vlSelfRef.mnist_cnn_top__DOT__img_rd_addr_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_rd_addr_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_rd_addr_w 
            = vlSelfRef.mnist_cnn_top__DOT__img_rd_addr_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_addr 
        = vlSelfRef.mnist_cnn_top__DOT__img_rd_addr_w;
    if ((vlSelfRef.mnist_cnn_top__DOT__conv_out_0_w 
         ^ vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_0_w)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 574, vlSelfRef.mnist_cnn_top__DOT__conv_out_0_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_0_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_0_w 
            = vlSelfRef.mnist_cnn_top__DOT__conv_out_0_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_0 
        = vlSelfRef.mnist_cnn_top__DOT__conv_out_0_w;
    if ((vlSelfRef.mnist_cnn_top__DOT__conv_out_1_w 
         ^ vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_1_w)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 638, vlSelfRef.mnist_cnn_top__DOT__conv_out_1_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_1_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_1_w 
            = vlSelfRef.mnist_cnn_top__DOT__conv_out_1_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_1 
        = vlSelfRef.mnist_cnn_top__DOT__conv_out_1_w;
    if ((vlSelfRef.mnist_cnn_top__DOT__conv_out_2_w 
         ^ vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_2_w)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 702, vlSelfRef.mnist_cnn_top__DOT__conv_out_2_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_2_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_2_w 
            = vlSelfRef.mnist_cnn_top__DOT__conv_out_2_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_2 
        = vlSelfRef.mnist_cnn_top__DOT__conv_out_2_w;
    if ((vlSelfRef.mnist_cnn_top__DOT__conv_out_3_w 
         ^ vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_3_w)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 766, vlSelfRef.mnist_cnn_top__DOT__conv_out_3_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_3_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_3_w 
            = vlSelfRef.mnist_cnn_top__DOT__conv_out_3_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_3 
        = vlSelfRef.mnist_cnn_top__DOT__conv_out_3_w;
    if ((vlSelfRef.mnist_cnn_top__DOT__fc_out_acc_w 
         ^ vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_out_acc_w)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 830, vlSelfRef.mnist_cnn_top__DOT__fc_out_acc_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_out_acc_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_out_acc_w 
            = vlSelfRef.mnist_cnn_top__DOT__fc_out_acc_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_out_acc 
        = vlSelfRef.mnist_cnn_top__DOT__fc_out_acc_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__fc_requant_shift_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_requant_shift_w))) {
        VL_COV_TOGGLE_CHG_ST_I(2, vlSymsp->__Vcoverage + 1374, vlSelfRef.mnist_cnn_top__DOT__fc_requant_shift_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_requant_shift_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_requant_shift_w 
            = vlSelfRef.mnist_cnn_top__DOT__fc_requant_shift_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__requant_shift 
        = vlSelfRef.mnist_cnn_top__DOT__fc_requant_shift_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_0))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 4640, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_0;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__valid_in 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_0;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_1))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 4642, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_1;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__valid_in 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_1;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_2))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 4644, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_2;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__valid_in 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_2;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_3))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 4646, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_3;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__valid_in 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_3;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_0 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_0)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 4776, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_0;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__bias 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_0;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_1 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_1)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 4840, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_1;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__bias 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_1;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_2 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_2)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 4904, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_2;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__bias 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_2;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_3 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_3)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 4968, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_3;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__bias 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_3;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_0))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4648, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_0;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__weight 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_0;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_1))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4664, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_1;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__weight 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_1;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_2))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4680, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_2;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__weight 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_2;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_3))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4696, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_3;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__weight 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_3;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_0))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4712, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_0;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__activation 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_0;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_1))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4728, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_1;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__activation 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_1;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_2))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4744, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_2;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__activation 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_2;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_3))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4760, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_3;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__activation 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_3;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_0 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_0)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 5032, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_0;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_0;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_1 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_1)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 5096, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_1;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_1 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_1;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_2 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_2)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 5160, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_2;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_2 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_2;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_3 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_3)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 5224, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_3;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_3 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_3;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_0))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5288, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_0;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v0 = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_0;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_1))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5290, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_1;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v1 = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_1;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_2))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5292, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_2;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v2 = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_2;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_3))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5294, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_3;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v3 = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_3;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__weight_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__weight_0))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7852, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__weight_0, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__weight_0);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__weight_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__weight_0;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__weight 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__weight_0;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__act_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__act_0))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7884, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__act_0, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__act_0);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__act_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__act_0;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__activation 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__act_0;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_in_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_in_0))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7848, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_in_0, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_in_0);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_in_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_in_0;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_in 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_in_0;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_0 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_0)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 8028, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_0, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_0);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_0;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_0;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_1 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_1)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 8092, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_1, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_1);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_1;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_1 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_1;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_2 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_2)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 8156, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_2, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_2);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_2;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_2 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_2;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_3 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_3)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 8220, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_3, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_3);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_3;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_3 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_3;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_0))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8284, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_0, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_0);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_0;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v0 = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_0;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_1))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8286, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_1, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_1);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_1;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v1 = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_1;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_2))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8288, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_2, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_2);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_2;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v2 = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_2;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_3))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8290, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_3, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_3);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_3;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v3 = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_3;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__fsm_inference_done) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fsm_inference_done))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 236, vlSelfRef.mnist_cnn_top__DOT__fsm_inference_done, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fsm_inference_done);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fsm_inference_done 
            = vlSelfRef.mnist_cnn_top__DOT__fsm_inference_done;
    }
    vlSelfRef.mnist_cnn_top__DOT__status_done = vlSelfRef.mnist_cnn_top__DOT__fsm_inference_done;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__fsm_busy) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fsm_busy))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 238, vlSelfRef.mnist_cnn_top__DOT__fsm_busy, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fsm_busy);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fsm_busy 
            = vlSelfRef.mnist_cnn_top__DOT__fsm_busy;
    }
    vlSelfRef.mnist_cnn_top__DOT__status_busy = vlSelfRef.mnist_cnn_top__DOT__fsm_busy;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__fsm_result_class) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fsm_result_class))) {
        VL_COV_TOGGLE_CHG_ST_I(4, vlSymsp->__Vcoverage + 240, vlSelfRef.mnist_cnn_top__DOT__fsm_result_class, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fsm_result_class);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fsm_result_class 
            = vlSelfRef.mnist_cnn_top__DOT__fsm_result_class;
    }
    vlSelfRef.mnist_cnn_top__DOT__result_class_wire 
        = vlSelfRef.mnist_cnn_top__DOT__fsm_result_class;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__f0))) {
        VL_COV_TOGGLE_CHG_ST_I(5, vlSymsp->__Vcoverage + 2484, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f0, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__f0);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__f0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f0;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c1_fb0 
        = (0x0000ffffU & (VL_SHIFTL_III(16,16,32, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f0), 3U) 
                          + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f0)));
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c2_fb0 
        = (0x0000ffffU & ((IData)(0x0048U) + (VL_SHIFTL_III(16,16,32, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f0), 3U) 
                                              + VL_SHIFTL_III(16,16,32, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f0), 6U))));
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__f1))) {
        VL_COV_TOGGLE_CHG_ST_I(5, vlSymsp->__Vcoverage + 2494, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f1, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__f1);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__f1 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f1;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c1_fb1 
        = (0x0000ffffU & (VL_SHIFTL_III(16,16,32, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f1), 3U) 
                          + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f1)));
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c2_fb1 
        = (0x0000ffffU & ((IData)(0x0048U) + (VL_SHIFTL_III(16,16,32, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f1), 3U) 
                                              + VL_SHIFTL_III(16,16,32, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f1), 6U))));
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__f2))) {
        VL_COV_TOGGLE_CHG_ST_I(5, vlSymsp->__Vcoverage + 2504, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f2, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__f2);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__f2 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f2;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c1_fb2 
        = (0x0000ffffU & (VL_SHIFTL_III(16,16,32, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f2), 3U) 
                          + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f2)));
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c2_fb2 
        = (0x0000ffffU & ((IData)(0x0048U) + (VL_SHIFTL_III(16,16,32, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f2), 3U) 
                                              + VL_SHIFTL_III(16,16,32, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f2), 6U))));
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__f3))) {
        VL_COV_TOGGLE_CHG_ST_I(5, vlSymsp->__Vcoverage + 2514, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f3, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__f3);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__f3 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f3;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c1_fb3 
        = (0x0000ffffU & (VL_SHIFTL_III(16,16,32, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f3), 3U) 
                          + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f3)));
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c2_fb3 
        = (0x0000ffffU & ((IData)(0x0048U) + (VL_SHIFTL_III(16,16,32, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f3), 3U) 
                                              + VL_SHIFTL_III(16,16,32, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f3), 6U))));
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__act_wr_en_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_wr_en_w))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 460, vlSelfRef.mnist_cnn_top__DOT__act_wr_en_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_wr_en_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_wr_en_w 
            = vlSelfRef.mnist_cnn_top__DOT__act_wr_en_w;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__conv_bias_addr_0_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_bias_addr_0_w))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 390, vlSelfRef.mnist_cnn_top__DOT__conv_bias_addr_0_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_bias_addr_0_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_bias_addr_0_w 
            = vlSelfRef.mnist_cnn_top__DOT__conv_bias_addr_0_w;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__bias_addr_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__bias_addr_w))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 558, vlSelfRef.mnist_cnn_top__DOT__bias_addr_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__bias_addr_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__bias_addr_w 
            = vlSelfRef.mnist_cnn_top__DOT__bias_addr_w;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_wr_addr_r) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_addr_r))) {
        VL_COV_TOGGLE_CHG_ST_I(13, vlSymsp->__Vcoverage + 1126, vlSelfRef.mnist_cnn_top__DOT__pool_wr_addr_r, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_addr_r);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_addr_r 
            = vlSelfRef.mnist_cnn_top__DOT__pool_wr_addr_r;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__act_wr_addr_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_wr_addr_w))) {
        VL_COV_TOGGLE_CHG_ST_I(13, vlSymsp->__Vcoverage + 464, vlSelfRef.mnist_cnn_top__DOT__act_wr_addr_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_wr_addr_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_wr_addr_w 
            = vlSelfRef.mnist_cnn_top__DOT__act_wr_addr_w;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__act_wr_data_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_wr_data_w))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 490, vlSelfRef.mnist_cnn_top__DOT__act_wr_data_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_wr_data_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_wr_data_w 
            = vlSelfRef.mnist_cnn_top__DOT__act_wr_data_w;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__img_rd_data_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_rd_data_w))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1090, vlSelfRef.mnist_cnn_top__DOT__img_rd_data_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_rd_data_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_rd_data_w 
            = vlSelfRef.mnist_cnn_top__DOT__img_rd_data_w;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 4636, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__en);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__en;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__en 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__en;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__en 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__en;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__en 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__en;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__en 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__en;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 4638, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clear;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__clear 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clear;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__clear 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clear;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__clear 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clear;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__clear 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clear;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7844, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__en);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__en;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__en 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__en;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__en 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__en;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__en 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__en;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__en 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__en;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7846, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clear;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clear 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clear;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clear 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clear;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clear 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clear;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clear 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clear;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__act_wr_bank_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_wr_bank_w))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 462, vlSelfRef.mnist_cnn_top__DOT__act_wr_bank_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_wr_bank_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_wr_bank_w 
            = vlSelfRef.mnist_cnn_top__DOT__act_wr_bank_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__pool_wr_bank = vlSelfRef.mnist_cnn_top__DOT__act_wr_bank_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__in_0))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7048, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_0, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__in_0);
        vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__in_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_0;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__in_1))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7064, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_1, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__in_1);
        vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__in_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_1;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_01 
        = (VL_GTS_III(8, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_0), (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_1))
            ? (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_0)
            : (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_1));
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__in_2))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7080, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_2, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__in_2);
        vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__in_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_2;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__fc_rom_addr_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_rom_addr_w))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 990, vlSelfRef.mnist_cnn_top__DOT__fc_rom_addr_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_rom_addr_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_rom_addr_w 
            = vlSelfRef.mnist_cnn_top__DOT__fc_rom_addr_w;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__conv_rom_addr_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_rom_addr_w))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 958, vlSelfRef.mnist_cnn_top__DOT__conv_rom_addr_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_rom_addr_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_rom_addr_w 
            = vlSelfRef.mnist_cnn_top__DOT__conv_rom_addr_w;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__bias_data_w 
         ^ vlSelfRef.mnist_cnn_top__DOT____Vtogcov__bias_data_w)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 894, vlSelfRef.mnist_cnn_top__DOT__bias_data_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__bias_data_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__bias_data_w 
            = vlSelfRef.mnist_cnn_top__DOT__bias_data_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__bias_0 
        = vlSelfRef.mnist_cnn_top__DOT__bias_data_w;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__bias_1 
        = vlSelfRef.mnist_cnn_top__DOT__bias_data_w;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__bias_2 
        = vlSelfRef.mnist_cnn_top__DOT__bias_data_w;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__bias_3 
        = vlSelfRef.mnist_cnn_top__DOT__bias_data_w;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__bias_in 
        = vlSelfRef.mnist_cnn_top__DOT__bias_data_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_r) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_en_r))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1122, vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_r, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_en_r);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_en_r 
            = vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_r;
    }
    vlSelfRef.mnist_cnn_top__DOT__fb_wr_en = ((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_r) 
                                              | (IData)(vlSelfRef.mnist_cnn_top__DOT__act_wr_en_w));
    vlSelfRef.mnist_cnn_top__DOT__fb_wr_addr = ((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_r)
                                                 ? (IData)(vlSelfRef.mnist_cnn_top__DOT__pool_wr_addr_r)
                                                 : (IData)(vlSelfRef.mnist_cnn_top__DOT__act_wr_addr_w));
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__fsm_state) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fsm_state))) {
        VL_COV_TOGGLE_CHG_ST_I(4, vlSymsp->__Vcoverage + 228, vlSelfRef.mnist_cnn_top__DOT__fsm_state, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fsm_state);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fsm_state 
            = vlSelfRef.mnist_cnn_top__DOT__fsm_state;
    }
    vlSelfRef.mnist_cnn_top__DOT__in_conv = ((2U == (IData)(vlSelfRef.mnist_cnn_top__DOT__fsm_state)) 
                                             | (4U 
                                                == (IData)(vlSelfRef.mnist_cnn_top__DOT__fsm_state)));
    vlSelfRef.mnist_cnn_top__DOT__in_conv2 = (4U == (IData)(vlSelfRef.mnist_cnn_top__DOT__fsm_state));
    vlSelfRef.mnist_cnn_top__DOT__in_fc = ((6U == (IData)(vlSelfRef.mnist_cnn_top__DOT__fsm_state)) 
                                           | (7U == (IData)(vlSelfRef.mnist_cnn_top__DOT__fsm_state)));
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__rst) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__rst))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 2, vlSelfRef.mnist_cnn_top__DOT__rst, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__rst);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__rst 
            = vlSelfRef.mnist_cnn_top__DOT__rst;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__rst = vlSelfRef.mnist_cnn_top__DOT__rst;
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__rst = vlSelfRef.mnist_cnn_top__DOT__rst;
    vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rst 
        = vlSelfRef.mnist_cnn_top__DOT__rst;
    vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rst 
        = vlSelfRef.mnist_cnn_top__DOT__rst;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rst 
        = vlSelfRef.mnist_cnn_top__DOT__rst;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rst = vlSelfRef.mnist_cnn_top__DOT__rst;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__clk) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__clk))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 0, vlSelfRef.mnist_cnn_top__DOT__clk, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__clk);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__clk 
            = vlSelfRef.mnist_cnn_top__DOT__clk;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__clk = vlSelfRef.mnist_cnn_top__DOT__clk;
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__clk = vlSelfRef.mnist_cnn_top__DOT__clk;
    vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__clk 
        = vlSelfRef.mnist_cnn_top__DOT__clk;
    vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__clk 
        = vlSelfRef.mnist_cnn_top__DOT__clk;
    vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__clk 
        = vlSelfRef.mnist_cnn_top__DOT__clk;
    vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__clk 
        = vlSelfRef.mnist_cnn_top__DOT__clk;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__clk 
        = vlSelfRef.mnist_cnn_top__DOT__clk;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__clk = vlSelfRef.mnist_cnn_top__DOT__clk;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__act_rd_data_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_rd_data_w))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1106, vlSelfRef.mnist_cnn_top__DOT__act_rd_data_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_rd_data_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_rd_data_w 
            = vlSelfRef.mnist_cnn_top__DOT__act_rd_data_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_0 
        = vlSelfRef.mnist_cnn_top__DOT__act_rd_data_w;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_1 
        = vlSelfRef.mnist_cnn_top__DOT__act_rd_data_w;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_2 
        = vlSelfRef.mnist_cnn_top__DOT__act_rd_data_w;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_3 
        = vlSelfRef.mnist_cnn_top__DOT__act_rd_data_w;
    vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_3 
        = vlSelfRef.mnist_cnn_top__DOT__act_rd_data_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awaddr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_awaddr))) {
        VL_COV_TOGGLE_CHG_ST_I(4, vlSymsp->__Vcoverage + 1382, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awaddr, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_awaddr);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_awaddr 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awaddr;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awvalid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_awvalid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1390, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awvalid, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_awvalid);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_awvalid 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awvalid;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wdata 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_wdata)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 1394, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wdata, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_wdata);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_wdata 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wdata;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wvalid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_wvalid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1458, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wvalid, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_wvalid);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_wvalid 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wvalid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bready) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_bready))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1468, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bready, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_bready);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_bready 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bready;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_araddr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_araddr))) {
        VL_COV_TOGGLE_CHG_ST_I(4, vlSymsp->__Vcoverage + 1470, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_araddr, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_araddr);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_araddr 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_araddr;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_arvalid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_arvalid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1478, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_arvalid, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_arvalid);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_arvalid 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_arvalid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rready) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rready))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1552, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rready, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rready);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rready 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rready;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_done) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_done))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1814, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_done, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_done);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_done 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_done;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__start) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__start))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1612, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__start, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__start);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__start 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__start;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__wr_en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__wr_en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 2980, vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__wr_en, vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__wr_en);
        vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__wr_en 
            = vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__wr_en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__wr_addr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__wr_addr))) {
        VL_COV_TOGGLE_CHG_ST_I(10, vlSymsp->__Vcoverage + 2984, vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__wr_addr, vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__wr_addr);
        vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__wr_addr 
            = vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__wr_addr;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__wr_data) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__wr_data))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 3024, vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__wr_data, vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__wr_data);
        vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__wr_data 
            = vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__wr_data;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__start) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__start))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3156, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__start, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__start);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__start 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__start;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__start) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__start))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7164, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__start, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__start);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__start 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__start;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_done) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_done))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1616, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_done, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_done);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_done 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_done;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_done) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_done))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1818, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_done, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_done);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_done 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_done;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__filter_base_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__filter_base_0))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 3222, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__filter_base_0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__filter_base_0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__filter_base_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__filter_base_0;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__filter_base_1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__filter_base_1))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 3254, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__filter_base_1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__filter_base_1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__filter_base_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__filter_base_1;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__filter_base_2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__filter_base_2))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 3286, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__filter_base_2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__filter_base_2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__filter_base_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__filter_base_2;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__filter_base_3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__filter_base_3))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 3318, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__filter_base_3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__filter_base_3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__filter_base_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__filter_base_3;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__neuron_base_addr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__neuron_base_addr))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 7188, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__neuron_base_addr, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__neuron_base_addr);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__neuron_base_addr 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__neuron_base_addr;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__input_len) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__input_len))) {
        VL_COV_TOGGLE_CHG_ST_I(11, vlSymsp->__Vcoverage + 7166, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__input_len, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__input_len);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__input_len 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__input_len;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rd_en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3106, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_en, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rd_en);
        vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rd_en 
            = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_bank_sel) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rd_bank_sel))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3108, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_bank_sel, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rd_bank_sel);
        vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rd_bank_sel 
            = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_bank_sel;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_addr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rd_addr))) {
        VL_COV_TOGGLE_CHG_ST_I(13, vlSymsp->__Vcoverage + 3110, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_addr, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rd_addr);
        vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rd_addr 
            = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_addr;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__rd_en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 2982, vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_en, vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__rd_en);
        vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__rd_en 
            = vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_addr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__rd_addr))) {
        VL_COV_TOGGLE_CHG_ST_I(10, vlSymsp->__Vcoverage + 3004, vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_addr, vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__rd_addr);
        vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__rd_addr 
            = vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_addr;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_0 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_0)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 2052, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_0, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_0);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_0;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_1 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_1)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 2116, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_1, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_1);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_1;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_2 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_2)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 2180, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_2, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_2);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_2;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_3 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_3)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 2244, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_3, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_3);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_3;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_out_acc 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_out_acc)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 1988, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_out_acc, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_out_acc);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_out_acc 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_out_acc;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__requant_shift) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__requant_shift))) {
        VL_COV_TOGGLE_CHG_ST_I(2, vlSymsp->__Vcoverage + 7476, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__requant_shift, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__requant_shift);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__requant_shift 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__requant_shift;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__valid_in) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_in))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5304, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__valid_in, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_in);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_in 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__valid_in;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__valid_in) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__valid_in))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5742, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__valid_in, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__valid_in);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__valid_in 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__valid_in;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__valid_in) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__valid_in))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6180, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__valid_in, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__valid_in);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__valid_in 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__valid_in;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__valid_in) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__valid_in))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6618, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__valid_in, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__valid_in);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__valid_in 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__valid_in;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 5338, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__bias, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__bias);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__bias;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 5776, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__bias, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__bias);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__bias;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 6214, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__bias, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__bias);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__bias;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 6652, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__bias, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__bias);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__bias;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__weight) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__weight))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 5306, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__weight, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__weight);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__weight 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__weight;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__weight) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__weight))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 5744, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__weight, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__weight);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__weight 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__weight;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__weight) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__weight))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 6182, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__weight, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__weight);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__weight 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__weight;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__weight) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__weight))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 6620, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__weight, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__weight);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__weight 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__weight;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__activation) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__activation))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 5322, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__activation, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__activation);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__activation 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__activation;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__activation) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__activation))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 5760, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__activation, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__activation);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__activation 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__activation;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__activation) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__activation))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 6198, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__activation, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__activation);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__activation 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__activation;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__activation) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__activation))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 6636, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__activation, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__activation);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__activation 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__activation;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_0 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_0)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 4368, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_0;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_1 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_1)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 4432, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_1;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_2 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_2)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 4496, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_2;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_3 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_3)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 4560, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_3;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v0))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 4624, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v0;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v1))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 4626, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v1;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v2))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 4628, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v2;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v3))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 4630, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v3;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__weight) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__weight))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 8302, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__weight, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__weight);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__weight 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__weight;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__activation) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__activation))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 8318, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__activation, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__activation);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__activation 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__activation;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_in) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_in))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8300, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_in, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_in);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_in 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_in;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_0 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_0)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 7560, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_0, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_0);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_0;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_1 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_1)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 7624, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_1, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_1);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_1;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_2 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_2)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 7688, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_2, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_2);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_2;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_3 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_3)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 7752, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_3, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_3);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_3;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v0))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7816, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v0, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v0);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v0;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v1))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7818, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v1, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v1);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v1 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v1;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v2))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7820, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v2, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v2);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v2 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v2;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v3))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7822, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v3, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v3);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v3 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v3;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__status_done) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__status_done))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 178, vlSelfRef.mnist_cnn_top__DOT__status_done, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__status_done);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__status_done 
            = vlSelfRef.mnist_cnn_top__DOT__status_done;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__status_done 
        = vlSelfRef.mnist_cnn_top__DOT__status_done;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__status_busy) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__status_busy))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 180, vlSelfRef.mnist_cnn_top__DOT__status_busy, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__status_busy);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__status_busy 
            = vlSelfRef.mnist_cnn_top__DOT__status_busy;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__status_busy 
        = vlSelfRef.mnist_cnn_top__DOT__status_busy;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__result_class_wire) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__result_class_wire))) {
        VL_COV_TOGGLE_CHG_ST_I(4, vlSymsp->__Vcoverage + 182, vlSelfRef.mnist_cnn_top__DOT__result_class_wire, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__result_class_wire);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__result_class_wire 
            = vlSelfRef.mnist_cnn_top__DOT__result_class_wire;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__result_class 
        = vlSelfRef.mnist_cnn_top__DOT__result_class_wire;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c1_fb0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c1_fb0))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 2524, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c1_fb0, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c1_fb0);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c1_fb0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c1_fb0;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c2_fb0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c2_fb0))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 2652, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c2_fb0, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c2_fb0);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c2_fb0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c2_fb0;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c1_fb1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c1_fb1))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 2556, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c1_fb1, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c1_fb1);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c1_fb1 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c1_fb1;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c2_fb1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c2_fb1))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 2684, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c2_fb1, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c2_fb1);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c2_fb1 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c2_fb1;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c1_fb2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c1_fb2))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 2588, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c1_fb2, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c1_fb2);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c1_fb2 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c1_fb2;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c2_fb2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c2_fb2))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 2716, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c2_fb2, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c2_fb2);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c2_fb2 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c2_fb2;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c1_fb3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c1_fb3))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 2620, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c1_fb3, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c1_fb3);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c1_fb3 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c1_fb3;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c2_fb3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c2_fb3))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 2748, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c2_fb3, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c2_fb3);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c2_fb3 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c2_fb3;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5300, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__en);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5738, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__en);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6176, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__en);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6614, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__en);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5302, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__clear;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5740, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__clear;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6178, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__clear;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6616, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__clear;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8296, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__en);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8734, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__en);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9074, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__en);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9414, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__en);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8298, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clear;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8736, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clear;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9076, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clear;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9416, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clear;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_wr_bank) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_bank))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1124, vlSelfRef.mnist_cnn_top__DOT__pool_wr_bank, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_bank);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_bank 
            = vlSelfRef.mnist_cnn_top__DOT__pool_wr_bank;
    }
    vlSelfRef.mnist_cnn_top__DOT__fb_wr_bank = ((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_r)
                                                 ? (IData)(vlSelfRef.mnist_cnn_top__DOT__pool_wr_bank)
                                                 : (IData)(vlSelfRef.mnist_cnn_top__DOT__act_wr_bank_w));
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_01) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__max_01))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7128, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_01, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__max_01);
        vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__max_01 
            = vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_01;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__bias_0 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__bias_0)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 3350, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__bias_0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__bias_0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__bias_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__bias_0;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__bias_1 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__bias_1)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 3414, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__bias_1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__bias_1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__bias_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__bias_1;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__bias_2 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__bias_2)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 3478, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__bias_2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__bias_2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__bias_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__bias_2;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__bias_3 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__bias_3)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 3542, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__bias_3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__bias_3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__bias_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__bias_3;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__bias_in 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__bias_in)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 7412, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__bias_in, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__bias_in);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__bias_in 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__bias_in;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__bias_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__bias_in;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__fb_wr_en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1168, vlSelfRef.mnist_cnn_top__DOT__fb_wr_en, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_en);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_en 
            = vlSelfRef.mnist_cnn_top__DOT__fb_wr_en;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_en 
        = vlSelfRef.mnist_cnn_top__DOT__fb_wr_en;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__fb_wr_addr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_addr))) {
        VL_COV_TOGGLE_CHG_ST_I(13, vlSymsp->__Vcoverage + 1172, vlSelfRef.mnist_cnn_top__DOT__fb_wr_addr, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_addr);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_addr 
            = vlSelfRef.mnist_cnn_top__DOT__fb_wr_addr;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_addr 
        = vlSelfRef.mnist_cnn_top__DOT__fb_wr_addr;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__in_conv) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__in_conv))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1072, vlSelfRef.mnist_cnn_top__DOT__in_conv, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__in_conv);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__in_conv 
            = vlSelfRef.mnist_cnn_top__DOT__in_conv;
    }
    vlSelfRef.mnist_cnn_top__DOT__bias_rom_addr_w = 
        ((IData)(vlSelfRef.mnist_cnn_top__DOT__in_conv)
          ? (IData)(vlSelfRef.mnist_cnn_top__DOT__conv_bias_addr_0_w)
          : (IData)(vlSelfRef.mnist_cnn_top__DOT__bias_addr_w));
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__in_conv2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__in_conv2))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1214, vlSelfRef.mnist_cnn_top__DOT__in_conv2, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__in_conv2);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__in_conv2 
            = vlSelfRef.mnist_cnn_top__DOT__in_conv2;
    }
    vlSelfRef.mnist_cnn_top__DOT__conv_act_in = ((IData)(vlSelfRef.mnist_cnn_top__DOT__in_conv2)
                                                  ? (IData)(vlSelfRef.mnist_cnn_top__DOT__act_rd_data_w)
                                                  : (IData)(vlSelfRef.mnist_cnn_top__DOT__img_rd_data_w));
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__in_fc) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__in_fc))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1038, vlSelfRef.mnist_cnn_top__DOT__in_fc, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__in_fc);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__in_fc 
            = vlSelfRef.mnist_cnn_top__DOT__in_fc;
    }
    vlSelfRef.mnist_cnn_top__DOT__weight_rom_addr_w 
        = ((IData)(vlSelfRef.mnist_cnn_top__DOT__in_fc)
            ? (IData)(vlSelfRef.mnist_cnn_top__DOT__fc_rom_addr_w)
            : (IData)(vlSelfRef.mnist_cnn_top__DOT__conv_rom_addr_w));
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__rst) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__rst))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1380, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__rst, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__rst);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__rst 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__rst;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__rst) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__rst))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1610, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__rst, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__rst);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__rst 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__rst;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rst) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__rst))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 2978, vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rst, vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__rst);
        vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__rst 
            = vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rst;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rst) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rst))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3058, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rst, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rst);
        vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rst 
            = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rst;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rst) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__rst))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3154, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rst, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__rst);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__rst 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rst;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__rst 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rst;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rst) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__rst))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7162, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rst, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__rst);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__rst 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rst;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__rst 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rst;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__clk) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__clk))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1378, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__clk, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__clk);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__clk 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__clk;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__clk) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__clk))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1608, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__clk, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__clk);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__clk 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__clk;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__clk) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT____Vtogcov__clk))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 2844, vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__clk, vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT____Vtogcov__clk);
        vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT____Vtogcov__clk 
            = vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__clk;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__clk) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__clk))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 2894, vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__clk, vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__clk);
        vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__clk 
            = vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__clk;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__clk) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__clk))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 2976, vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__clk, vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__clk);
        vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__clk 
            = vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__clk;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__clk) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__clk))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3056, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__clk, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__clk);
        vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__clk 
            = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__clk;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__clk) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__clk))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3152, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__clk, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__clk);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__clk 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__clk;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clk 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__clk;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__clk) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__clk))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7160, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__clk, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__clk);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__clk 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__clk;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clk 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__clk;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_in_0))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7220, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_0, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_in_0);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_in_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_0;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_in_1))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7236, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_1, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_in_1);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_in_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_1;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_in_2))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7252, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_2, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_in_2);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_in_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_2;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_in_3))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7268, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_3, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_in_3);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_in_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_3;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_mux 
        = ((0U == (3U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_cnt)))
            ? (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_0)
            : ((1U == (3U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_cnt)))
                ? (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_1)
                : ((2U == (3U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_cnt)))
                    ? (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_2)
                    : (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_3))));
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__in_3))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7096, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_3, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__in_3);
        vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__in_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_3;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_23 
        = (VL_GTS_III(8, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_2), (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_3))
            ? (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_2)
            : (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_3));
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__status_done) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__status_done))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1556, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__status_done, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__status_done);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__status_done 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__status_done;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__status_busy) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__status_busy))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1558, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__status_busy, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__status_busy);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__status_busy 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__status_busy;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__result_class) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__result_class))) {
        VL_COV_TOGGLE_CHG_ST_I(4, vlSymsp->__Vcoverage + 1560, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__result_class, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__result_class);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__result_class 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__result_class;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__fb_wr_bank) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_bank))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1170, vlSelfRef.mnist_cnn_top__DOT__fb_wr_bank, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_bank);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_bank 
            = vlSelfRef.mnist_cnn_top__DOT__fb_wr_bank;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_bank_sel 
        = vlSelfRef.mnist_cnn_top__DOT__fb_wr_bank;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__bias_0 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__bias_0)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 7900, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__bias_0, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__bias_0);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__bias_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__bias_0;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__bias 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__bias_0;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3060, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_en, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_en);
        vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_en 
            = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_addr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_addr))) {
        VL_COV_TOGGLE_CHG_ST_I(13, vlSymsp->__Vcoverage + 3064, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_addr, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_addr);
        vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_addr 
            = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_addr;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__bias_rom_addr_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__bias_rom_addr_w))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1074, vlSelfRef.mnist_cnn_top__DOT__bias_rom_addr_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__bias_rom_addr_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__bias_rom_addr_w 
            = vlSelfRef.mnist_cnn_top__DOT__bias_rom_addr_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__addr 
        = vlSelfRef.mnist_cnn_top__DOT__bias_rom_addr_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__conv_act_in) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_act_in))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1216, vlSelfRef.mnist_cnn_top__DOT__conv_act_in, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_act_in);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_act_in 
            = vlSelfRef.mnist_cnn_top__DOT__conv_act_in;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__act_in 
        = vlSelfRef.mnist_cnn_top__DOT__conv_act_in;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__weight_rom_addr_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__weight_rom_addr_w))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 1040, vlSelfRef.mnist_cnn_top__DOT__weight_rom_addr_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__weight_rom_addr_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__weight_rom_addr_w 
            = vlSelfRef.mnist_cnn_top__DOT__weight_rom_addr_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__addr 
        = vlSelfRef.mnist_cnn_top__DOT__weight_rom_addr_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__rst) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__rst))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 4634, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__rst, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__rst);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__rst 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__rst;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__rst 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__rst;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__rst 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__rst;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__rst 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__rst;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__rst 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__rst;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__rst) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__rst))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7842, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__rst, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__rst);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__rst 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__rst;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__rst 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__rst;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__rst 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__rst;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__rst 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__rst;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__rst 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__rst;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clk) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__clk))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 4632, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clk, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__clk);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__clk 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clk;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__clk 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clk;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__clk 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clk;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__clk 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clk;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__clk 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clk;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clk) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__clk))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7840, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clk, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__clk);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__clk 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clk;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clk 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clk;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clk 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clk;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clk 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clk;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clk 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clk;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_mux) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_mux))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7824, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_mux, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_mux);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_mux 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_mux;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_23) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__max_23))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7144, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_23, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__max_23);
        vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__max_23 
            = vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_23;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_out 
        = (VL_GTS_III(8, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_01), (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_23))
            ? (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_01)
            : (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_23));
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_bank_sel) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_bank_sel))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3062, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_bank_sel, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_bank_sel);
        vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_bank_sel 
            = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_bank_sel;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 8334, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__bias, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__bias);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__bias;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__addr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__addr))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 2896, vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__addr, vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__addr);
        vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__addr 
            = vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__addr;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__act_in) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__act_in))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 3158, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__act_in, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__act_in);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__act_in 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__act_in;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__addr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT____Vtogcov__addr))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 2846, vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__addr, vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT____Vtogcov__addr);
        vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT____Vtogcov__addr 
            = vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__addr;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__data_out 
        = ((0xd1c7U >= (IData)(vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__addr))
            ? vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__rom
           [vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__addr]
            : 0U);
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__rst) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__rst))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5298, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__rst, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__rst);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__rst 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__rst;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__rst) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__rst))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5736, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__rst, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__rst);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__rst 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__rst;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__rst) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__rst))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6174, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__rst, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__rst);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__rst 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__rst;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__rst) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__rst))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6612, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__rst, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__rst);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__rst 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__rst;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__rst) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__rst))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8294, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__rst, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__rst);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__rst 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__rst;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__rst) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__rst))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8732, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__rst, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__rst);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__rst 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__rst;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__rst) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__rst))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9072, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__rst, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__rst);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__rst 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__rst;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__rst) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__rst))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9412, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__rst, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__rst);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__rst 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__rst;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__clk) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clk))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5296, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__clk, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clk);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clk 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__clk;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__clk) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clk))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5734, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__clk, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clk);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clk 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__clk;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__clk) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clk))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6172, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__clk, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clk);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clk 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__clk;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__clk) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clk))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6610, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__clk, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clk);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clk 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__clk;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clk) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clk))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8292, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clk, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clk);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clk 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clk;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clk) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clk))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8730, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clk, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clk);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clk 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clk;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clk) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clk))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9070, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clk, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clk);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clk 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clk;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clk) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clk))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9410, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clk, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clk);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clk 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clk;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_out) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__max_out))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7112, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_out, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__max_out);
        vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__max_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_out;
    }
    vlSelfRef.mnist_cnn_top__DOT__pool_max_out = vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_out;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__data_out) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT____Vtogcov__data_out))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 2878, vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__data_out, vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT____Vtogcov__data_out);
        vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT____Vtogcov__data_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__data_out;
    }
    vlSelfRef.mnist_cnn_top__DOT__weight_data_w = vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__data_out;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_max_out) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_max_out))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1152, vlSelfRef.mnist_cnn_top__DOT__pool_max_out, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_max_out);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_max_out 
            = vlSelfRef.mnist_cnn_top__DOT__pool_max_out;
    }
    vlSelfRef.mnist_cnn_top__DOT__fb_wr_data = ((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_r)
                                                 ? (IData)(vlSelfRef.mnist_cnn_top__DOT__pool_max_out)
                                                 : (IData)(vlSelfRef.mnist_cnn_top__DOT__act_wr_data_w));
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__weight_data_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__weight_data_w))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1022, vlSelfRef.mnist_cnn_top__DOT__weight_data_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__weight_data_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__weight_data_w 
            = vlSelfRef.mnist_cnn_top__DOT__weight_data_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_data 
        = vlSelfRef.mnist_cnn_top__DOT__weight_data_w;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rom_data 
        = vlSelfRef.mnist_cnn_top__DOT__weight_data_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__fb_wr_data) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_data))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1198, vlSelfRef.mnist_cnn_top__DOT__fb_wr_data, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_data);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_data 
            = vlSelfRef.mnist_cnn_top__DOT__fb_wr_data;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_data 
        = vlSelfRef.mnist_cnn_top__DOT__fb_wr_data;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_data) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__rom_data))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 3206, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_data, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__rom_data);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__rom_data 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_data;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rom_data) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__rom_data))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7316, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rom_data, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__rom_data);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__rom_data 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rom_data;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_data) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_data))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 3090, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_data, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_data);
        vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_data 
            = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_data;
    }
}

VL_ATTR_COLD void Vtop___024root___eval_stl(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_stl\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VstlTriggered[0U])) {
        Vtop___024root___stl_sequent__TOP__0(vlSelf);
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
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(posedge mnist_cnn_top.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @(posedge mnist_cnn_top.u_axi.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 2 is active: @(posedge mnist_cnn_top.u_fsm.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 3U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 3 is active: @(posedge mnist_cnn_top.u_bias_rom.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 4U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 4 is active: @(posedge mnist_cnn_top.u_img_buf.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 5U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 5 is active: @(posedge mnist_cnn_top.u_feat_buf.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 6U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 6 is active: @(posedge mnist_cnn_top.u_conv.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 7U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 7 is active: @(posedge mnist_cnn_top.u_conv.u_mac_array.u0.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 8U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 8 is active: @(posedge mnist_cnn_top.u_conv.u_mac_array.u0.rst)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 9U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 9 is active: @(posedge mnist_cnn_top.u_conv.u_mac_array.u1.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 0x0000000aU)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 10 is active: @(posedge mnist_cnn_top.u_conv.u_mac_array.u1.rst)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 0x0000000bU)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 11 is active: @(posedge mnist_cnn_top.u_conv.u_mac_array.u2.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 0x0000000cU)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 12 is active: @(posedge mnist_cnn_top.u_conv.u_mac_array.u2.rst)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 0x0000000dU)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 13 is active: @(posedge mnist_cnn_top.u_conv.u_mac_array.u3.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 0x0000000eU)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 14 is active: @(posedge mnist_cnn_top.u_conv.u_mac_array.u3.rst)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 0x0000000fU)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 15 is active: @(posedge mnist_cnn_top.u_fc.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 0x00000010U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 16 is active: @(posedge mnist_cnn_top.u_fc.u_mac_array.u0.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 0x00000011U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 17 is active: @(posedge mnist_cnn_top.u_fc.u_mac_array.u0.rst)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 0x00000012U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 18 is active: @(posedge mnist_cnn_top.u_fc.u_mac_array.u1.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 0x00000013U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 19 is active: @(posedge mnist_cnn_top.u_fc.u_mac_array.u1.rst)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 0x00000014U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 20 is active: @(posedge mnist_cnn_top.u_fc.u_mac_array.u2.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 0x00000015U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 21 is active: @(posedge mnist_cnn_top.u_fc.u_mac_array.u2.rst)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 0x00000016U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 22 is active: @(posedge mnist_cnn_top.u_fc.u_mac_array.u3.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 0x00000017U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 23 is active: @(posedge mnist_cnn_top.u_fc.u_mac_array.u3.rst)\n");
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
    vlSelf->mnist_cnn_top__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17858407394352851286ull);
    vlSelf->mnist_cnn_top__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 18244202754266394157ull);
    vlSelf->mnist_cnn_top__DOT__s_awaddr = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 12675036811374275662ull);
    vlSelf->mnist_cnn_top__DOT__s_awvalid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8320591516195195310ull);
    vlSelf->mnist_cnn_top__DOT__s_awready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2966595731253008930ull);
    vlSelf->mnist_cnn_top__DOT__s_wdata = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10148704752813040797ull);
    vlSelf->mnist_cnn_top__DOT__s_wvalid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17555540560722936690ull);
    vlSelf->mnist_cnn_top__DOT__s_wready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5977930790935955019ull);
    vlSelf->mnist_cnn_top__DOT__s_bresp = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 4189889714246200869ull);
    vlSelf->mnist_cnn_top__DOT__s_bvalid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5890287637648315787ull);
    vlSelf->mnist_cnn_top__DOT__s_bready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16292456918507574315ull);
    vlSelf->mnist_cnn_top__DOT__s_araddr = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 8058382292916827647ull);
    vlSelf->mnist_cnn_top__DOT__s_arvalid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4065460477474624839ull);
    vlSelf->mnist_cnn_top__DOT__s_arready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16039359101304839264ull);
    vlSelf->mnist_cnn_top__DOT__s_rdata = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 14501181622896502865ull);
    vlSelf->mnist_cnn_top__DOT__s_rresp = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 11960913432214225719ull);
    vlSelf->mnist_cnn_top__DOT__s_rvalid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12985018435810288362ull);
    vlSelf->mnist_cnn_top__DOT__s_rready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5935782044825135126ull);
    vlSelf->mnist_cnn_top__DOT__ctrl_start = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2947192885555592408ull);
    vlSelf->mnist_cnn_top__DOT__status_done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12475890768020796630ull);
    vlSelf->mnist_cnn_top__DOT__status_busy = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10077469783255669234ull);
    vlSelf->mnist_cnn_top__DOT__result_class_wire = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 17088412854082645027ull);
    vlSelf->mnist_cnn_top__DOT__img_wr_en_w = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 551808694043268477ull);
    vlSelf->mnist_cnn_top__DOT__img_wr_addr_w = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 8865257408592325367ull);
    vlSelf->mnist_cnn_top__DOT__img_wr_data_w = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 12127022544518469233ull);
    vlSelf->mnist_cnn_top__DOT__fsm_state = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 4871086771020652773ull);
    vlSelf->mnist_cnn_top__DOT__fsm_inference_done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15824351803680312090ull);
    vlSelf->mnist_cnn_top__DOT__fsm_busy = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11980287325651329555ull);
    vlSelf->mnist_cnn_top__DOT__fsm_result_class = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 17366375981134255494ull);
    vlSelf->mnist_cnn_top__DOT__conv_start_w = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6481003026076551658ull);
    vlSelf->mnist_cnn_top__DOT__pool_start_w = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5760768679317178290ull);
    vlSelf->mnist_cnn_top__DOT__pool_valid_in_w = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4680131828280551351ull);
    vlSelf->mnist_cnn_top__DOT__fc_start_w = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6628984829921227752ull);
    vlSelf->mnist_cnn_top__DOT__conv_done_w = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11724331551385540437ull);
    vlSelf->mnist_cnn_top__DOT__pool_done_w = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9775206425839980706ull);
    vlSelf->mnist_cnn_top__DOT__fc_done_w = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13851136130059351985ull);
    vlSelf->mnist_cnn_top__DOT__conv_filter_base_0_w = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 7168026762684744261ull);
    vlSelf->mnist_cnn_top__DOT__conv_filter_base_1_w = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 16258017092452278679ull);
    vlSelf->mnist_cnn_top__DOT__conv_filter_base_2_w = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 9336757980112463912ull);
    vlSelf->mnist_cnn_top__DOT__conv_filter_base_3_w = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 7862736271240118328ull);
    vlSelf->mnist_cnn_top__DOT__conv_bias_addr_0_w = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 723424089731311738ull);
    vlSelf->mnist_cnn_top__DOT__fc_neuron_base_w = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 6265147865421660382ull);
    vlSelf->mnist_cnn_top__DOT__fc_input_len_w = VL_SCOPED_RAND_RESET_I(11, __VscopeHash, 370827983554028020ull);
    vlSelf->mnist_cnn_top__DOT__act_wr_en_w = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1912935534287402120ull);
    vlSelf->mnist_cnn_top__DOT__act_wr_bank_w = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15365155418019713362ull);
    vlSelf->mnist_cnn_top__DOT__act_wr_addr_w = VL_SCOPED_RAND_RESET_I(13, __VscopeHash, 6781726664858162236ull);
    vlSelf->mnist_cnn_top__DOT__act_wr_data_w = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 12808397333894784751ull);
    vlSelf->mnist_cnn_top__DOT__act_rd_en_w = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9517376993672970108ull);
    vlSelf->mnist_cnn_top__DOT__act_rd_bank_w = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16850834685954257395ull);
    vlSelf->mnist_cnn_top__DOT__act_rd_addr_w = VL_SCOPED_RAND_RESET_I(13, __VscopeHash, 7016153349656224498ull);
    vlSelf->mnist_cnn_top__DOT__img_rd_en_w = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15682191770734482101ull);
    vlSelf->mnist_cnn_top__DOT__img_rd_addr_w = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 9804930899598102733ull);
    vlSelf->mnist_cnn_top__DOT__bias_addr_w = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 2316435054179942500ull);
    vlSelf->mnist_cnn_top__DOT__conv_out_0_w = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 16285229556426264423ull);
    vlSelf->mnist_cnn_top__DOT__conv_out_1_w = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 2215441389672255080ull);
    vlSelf->mnist_cnn_top__DOT__conv_out_2_w = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 11474338085932372775ull);
    vlSelf->mnist_cnn_top__DOT__conv_out_3_w = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 18098907784697067610ull);
    vlSelf->mnist_cnn_top__DOT__fc_out_acc_w = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 9368644370568547923ull);
    vlSelf->mnist_cnn_top__DOT__bias_data_w = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 12108191761669422876ull);
    vlSelf->mnist_cnn_top__DOT__conv_rom_addr_w = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 15016806173092024703ull);
    vlSelf->mnist_cnn_top__DOT__fc_rom_addr_w = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 15092317433333760181ull);
    vlSelf->mnist_cnn_top__DOT__weight_data_w = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 6972830926531864167ull);
    vlSelf->mnist_cnn_top__DOT__in_fc = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7024739733127910414ull);
    vlSelf->mnist_cnn_top__DOT__weight_rom_addr_w = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 4717953028478751607ull);
    vlSelf->mnist_cnn_top__DOT__in_conv = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5894499432696747028ull);
    vlSelf->mnist_cnn_top__DOT__bias_rom_addr_w = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 1203312309817601124ull);
    vlSelf->mnist_cnn_top__DOT__img_rd_data_w = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 13568344119786013318ull);
    vlSelf->mnist_cnn_top__DOT__act_rd_data_w = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 10739694629328508571ull);
    vlSelf->mnist_cnn_top__DOT__pool_wr_en_r = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 18245997249941104475ull);
    vlSelf->mnist_cnn_top__DOT__pool_wr_bank = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8393200794184370553ull);
    vlSelf->mnist_cnn_top__DOT__pool_wr_addr_r = VL_SCOPED_RAND_RESET_I(13, __VscopeHash, 9817040795753250345ull);
    vlSelf->mnist_cnn_top__DOT__pool_max_out = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 5407521308313427763ull);
    vlSelf->mnist_cnn_top__DOT__fb_wr_en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3289863858422668092ull);
    vlSelf->mnist_cnn_top__DOT__fb_wr_bank = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3706711933142754075ull);
    vlSelf->mnist_cnn_top__DOT__fb_wr_addr = VL_SCOPED_RAND_RESET_I(13, __VscopeHash, 11229747672032252517ull);
    vlSelf->mnist_cnn_top__DOT__fb_wr_data = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 7401496736304607007ull);
    vlSelf->mnist_cnn_top__DOT__in_conv2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3043713309713155310ull);
    vlSelf->mnist_cnn_top__DOT__conv_act_in = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 12789564660146276474ull);
    vlSelf->mnist_cnn_top__DOT__pool_pix_cnt = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 9909382179867796487ull);
    vlSelf->mnist_cnn_top__DOT__pool_out_cnt = VL_SCOPED_RAND_RESET_I(11, __VscopeHash, 7476334085842078893ull);
    vlSelf->mnist_cnn_top__DOT__pool_total = VL_SCOPED_RAND_RESET_I(11, __VscopeHash, 10322253794999961738ull);
    vlSelf->mnist_cnn_top__DOT__pool_p0 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 9544406248647913980ull);
    vlSelf->mnist_cnn_top__DOT__pool_p1 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 1436777327979011089ull);
    vlSelf->mnist_cnn_top__DOT__pool_p2 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 13159775812236270252ull);
    vlSelf->mnist_cnn_top__DOT__pool_wr_en_reg = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7136463550441412771ull);
    vlSelf->mnist_cnn_top__DOT__pool_wr_addr_reg = VL_SCOPED_RAND_RESET_I(13, __VscopeHash, 11398981548849936940ull);
    vlSelf->mnist_cnn_top__DOT__pool_done_r = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16214946831664585807ull);
    vlSelf->mnist_cnn_top__DOT__fc_out_relu_w = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 9612962607367858706ull);
    vlSelf->mnist_cnn_top__DOT__fc_requant_shift_w = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 16350061589316405128ull);
    vlSelf->mnist_cnn_top__DOT____Vtogcov__clk = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__rst = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__s_awaddr = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__s_awvalid = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__s_awready = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__s_wdata = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__s_wvalid = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__s_wready = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__s_bresp = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__s_bvalid = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__s_bready = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__s_araddr = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__s_arvalid = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__s_arready = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__s_rdata = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__s_rresp = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__s_rvalid = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__s_rready = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__ctrl_start = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__status_done = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__status_busy = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__result_class_wire = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__img_wr_en_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__img_wr_addr_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__img_wr_data_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__fsm_state = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__fsm_inference_done = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__fsm_busy = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__fsm_result_class = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__conv_start_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__pool_start_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__pool_valid_in_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__fc_start_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__conv_done_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__pool_done_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__fc_done_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__conv_filter_base_0_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__conv_filter_base_1_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__conv_filter_base_2_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__conv_filter_base_3_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__conv_bias_addr_0_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__fc_neuron_base_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__fc_input_len_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__act_wr_en_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__act_wr_bank_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__act_wr_addr_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__act_wr_data_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__act_rd_en_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__act_rd_bank_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__act_rd_addr_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__img_rd_en_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__img_rd_addr_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__bias_addr_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__conv_out_0_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__conv_out_1_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__conv_out_2_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__conv_out_3_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__fc_out_acc_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__bias_data_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__conv_rom_addr_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__fc_rom_addr_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__weight_data_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__in_fc = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__weight_rom_addr_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__in_conv = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__bias_rom_addr_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__img_rd_data_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__act_rd_data_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__pool_wr_en_r = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__pool_wr_bank = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__pool_wr_addr_r = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__pool_max_out = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__fb_wr_en = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__fb_wr_bank = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__fb_wr_addr = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__fb_wr_data = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__in_conv2 = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__conv_act_in = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__pool_pix_cnt = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__pool_out_cnt = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__pool_total = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__pool_p0 = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__pool_p1 = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__pool_p2 = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__pool_wr_en_reg = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__pool_wr_addr_reg = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__pool_done_r = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__fc_out_relu_w = 0;
    vlSelf->mnist_cnn_top__DOT____Vtogcov__fc_requant_shift_w = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3468382518310303933ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13961583733233640067ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__s_awaddr = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 14512925212837601501ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__s_awvalid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14085882430496051018ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__s_awready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6172532184061721999ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__s_wdata = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 8353459912634360383ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__s_wvalid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12344551856176812978ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__s_wready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16955538527608429916ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__s_bresp = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 3806722556771449936ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__s_bvalid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5324424063194387311ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__s_bready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17140419346610549476ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__s_araddr = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 7477125783641828378ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__s_arvalid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11436865540734323963ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__s_arready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5225381403445135983ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__s_rdata = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 8262879509824240088ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__s_rresp = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 17965551630719975374ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__s_rvalid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10483905480984017907ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__s_rready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5758446171937924713ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__ctrl_start = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2878677986518548971ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__status_done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9689572940514263222ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__status_busy = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10820443548898063289ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__result_class = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 2584999927189921241ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__img_wr_en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9163207844549378083ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__img_wr_addr = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 2042533726864435250ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__img_wr_data = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 17946636863209347734ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT__done_latch = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6746659431245734180ull);
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__clk = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__rst = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_awaddr = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_awvalid = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_awready = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_wdata = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_wvalid = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_wready = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_bresp = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_bvalid = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_bready = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_araddr = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_arvalid = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_arready = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rdata = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rresp = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rvalid = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rready = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__ctrl_start = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__status_done = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__status_busy = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__result_class = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__img_wr_en = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__img_wr_addr = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__img_wr_data = 0;
    vlSelf->mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__done_latch = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vlvbound_h82433602__0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vlvbound_h9e528d44__0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5779967884001499892ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12535482974569532242ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__start = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1401974300979982942ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__conv_start = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10068573324403329389ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__conv_done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9684367136504922917ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_0 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 8179767976734296255ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_1 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 13894294070188877978ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_2 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 11483380440257014010ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_3 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 12855454785335409556ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_0 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 4791069296165033146ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_1 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 8228917569043986310ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_2 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 837282621949014006ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_3 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 10038974195839113040ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__pool_start = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17921100139785879493ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__pool_valid_in = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 18163094772449794781ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__pool_done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17376400586468289146ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__fc_start = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8118951905574068769ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__fc_done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4049426060435587010ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__fc_neuron_base = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 5409728959810677035ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__fc_input_len = VL_SCOPED_RAND_RESET_I(11, __VscopeHash, 16025101277679534800ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__act_wr_en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8707661436780450060ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__act_wr_bank = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7461343299280298089ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr = VL_SCOPED_RAND_RESET_I(13, __VscopeHash, 4542298137084099649ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__act_wr_data = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 15710618645913559946ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__act_rd_en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 361118001450461417ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__act_rd_bank = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8749948232586346041ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__act_rd_addr = VL_SCOPED_RAND_RESET_I(13, __VscopeHash, 9076981029016580536ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__img_rd_en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2587704723276357066ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__img_rd_addr = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 1073476700313300275ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__bias_addr = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 6843236247101802238ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__fc_out_acc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 15328085434541061984ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__conv_out_0 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 1640867422646311723ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__conv_out_1 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 1160938031610166745ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__conv_out_2 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 16281294140623315703ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__conv_out_3 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 16251979055557490059ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__state = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 6771867690310557697ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__inference_done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15980428013369316943ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__busy = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3320875673015967836ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__result_class = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 4322605273573127210ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__fc_requant_shift = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 224220741955493542ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__sub = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 7745757772052653589ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 4794769093371690565ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 17824149239715031013ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 2909494337995240883ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__pool_rd_cnt = VL_SCOPED_RAND_RESET_I(13, __VscopeHash, 475797585165729131ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__argmax_cnt = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 14385401341495733972ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 3044835207796442602ull);
    for (int __Vi0 = 0; __Vi0 < 10; ++__Vi0) {
        vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__fc2_buf[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 6280674071623420951ull);
    }
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__max_val = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 3432254327536033902ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__f0 = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 9535495182252132493ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__f1 = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 17509138434803058913ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__f2 = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 6461766484751998531ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__f3 = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 13355680753027129956ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__c1_fb0 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 4308616833293870673ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__c1_fb1 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 11158136773492091972ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__c1_fb2 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 13638021299502131374ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__c1_fb3 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 9673112636823396671ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__c2_fb0 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 2597495926479308171ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__c2_fb1 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 13369244965502941270ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__c2_fb2 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 15172102333796462549ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__c2_fb3 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 947842968915392236ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__fc1_nb = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 2763076698106436346ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__fc2_nb = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 10480615692709721275ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT__i = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4169881710135127785ull);
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__clk = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__rst = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__start = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_start = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_done = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_bias_addr_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_bias_addr_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_bias_addr_2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_bias_addr_3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_start = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_valid_in = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_done = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_start = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_done = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_neuron_base = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_input_len = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_en = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_bank = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_addr = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_data = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_rd_en = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_rd_bank = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_rd_addr = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__img_rd_en = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__img_rd_addr = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__bias_addr = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_out_acc = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__state = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__inference_done = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__busy = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__result_class = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_requant_shift = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__sub = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pixel_cnt = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__filter_cnt = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__neuron_cnt = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_rd_cnt = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__argmax_cnt = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__wr4_cnt = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__max_val = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__f0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__f1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__f2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__f3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c1_fb0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c1_fb1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c1_fb2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c1_fb3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c2_fb0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c2_fb1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c2_fb2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__c2_fb3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc1_nb = 0;
    vlSelf->mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc2_nb = 0;
    vlSelf->mnist_cnn_top__DOT__u_weight_rom__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6720125902664041922ull);
    vlSelf->mnist_cnn_top__DOT__u_weight_rom__DOT__addr = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 10238430912258176107ull);
    vlSelf->mnist_cnn_top__DOT__u_weight_rom__DOT__data_out = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 16683029135685454817ull);
    for (int __Vi0 = 0; __Vi0 < 53704; ++__Vi0) {
        vlSelf->mnist_cnn_top__DOT__u_weight_rom__DOT__rom[__Vi0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 2584557979876181945ull);
    }
    vlSelf->mnist_cnn_top__DOT__u_weight_rom__DOT____Vtogcov__clk = 0;
    vlSelf->mnist_cnn_top__DOT__u_weight_rom__DOT____Vtogcov__addr = 0;
    vlSelf->mnist_cnn_top__DOT__u_weight_rom__DOT____Vtogcov__data_out = 0;
    vlSelf->mnist_cnn_top__DOT__u_bias_rom__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1826675263756328220ull);
    vlSelf->mnist_cnn_top__DOT__u_bias_rom__DOT__addr = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 461261160619807125ull);
    vlSelf->mnist_cnn_top__DOT__u_bias_rom__DOT__data_out = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4091985211636273335ull);
    for (int __Vi0 = 0; __Vi0 < 162; ++__Vi0) {
        vlSelf->mnist_cnn_top__DOT__u_bias_rom__DOT__mem[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 13782155205267454619ull);
    }
    vlSelf->mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__clk = 0;
    vlSelf->mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__addr = 0;
    vlSelf->mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__data_out = 0;
    vlSelf->mnist_cnn_top__DOT__u_img_buf__DOT____Vlvbound_h7fcd0403__0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_img_buf__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7313686059356769318ull);
    vlSelf->mnist_cnn_top__DOT__u_img_buf__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9910498309679350143ull);
    vlSelf->mnist_cnn_top__DOT__u_img_buf__DOT__wr_en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10880497862012443999ull);
    vlSelf->mnist_cnn_top__DOT__u_img_buf__DOT__rd_en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15430850817442024053ull);
    vlSelf->mnist_cnn_top__DOT__u_img_buf__DOT__wr_addr = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 10215116416516741001ull);
    vlSelf->mnist_cnn_top__DOT__u_img_buf__DOT__rd_addr = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 11364564526291110441ull);
    vlSelf->mnist_cnn_top__DOT__u_img_buf__DOT__wr_data = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 16310435723931122197ull);
    vlSelf->mnist_cnn_top__DOT__u_img_buf__DOT__rd_data = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 18193603317828080288ull);
    for (int __Vi0 = 0; __Vi0 < 784; ++__Vi0) {
        vlSelf->mnist_cnn_top__DOT__u_img_buf__DOT__mem[__Vi0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 13780275988068876523ull);
    }
    vlSelf->mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__clk = 0;
    vlSelf->mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__rst = 0;
    vlSelf->mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__wr_en = 0;
    vlSelf->mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__rd_en = 0;
    vlSelf->mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__wr_addr = 0;
    vlSelf->mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__rd_addr = 0;
    vlSelf->mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__wr_data = 0;
    vlSelf->mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__rd_data = 0;
    vlSelf->mnist_cnn_top__DOT__u_feat_buf__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3709717356688227767ull);
    vlSelf->mnist_cnn_top__DOT__u_feat_buf__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10150418711159491564ull);
    vlSelf->mnist_cnn_top__DOT__u_feat_buf__DOT__wr_en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 614722524886490741ull);
    vlSelf->mnist_cnn_top__DOT__u_feat_buf__DOT__wr_bank_sel = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 992426449341209695ull);
    vlSelf->mnist_cnn_top__DOT__u_feat_buf__DOT__wr_addr = VL_SCOPED_RAND_RESET_I(13, __VscopeHash, 132796940871310655ull);
    vlSelf->mnist_cnn_top__DOT__u_feat_buf__DOT__wr_data = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 12872392151556806979ull);
    vlSelf->mnist_cnn_top__DOT__u_feat_buf__DOT__rd_en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10385525505594178137ull);
    vlSelf->mnist_cnn_top__DOT__u_feat_buf__DOT__rd_bank_sel = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4858534404474459848ull);
    vlSelf->mnist_cnn_top__DOT__u_feat_buf__DOT__rd_addr = VL_SCOPED_RAND_RESET_I(13, __VscopeHash, 15297756766348639518ull);
    vlSelf->mnist_cnn_top__DOT__u_feat_buf__DOT__rd_data = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 4274882404395103213ull);
    for (int __Vi0 = 0; __Vi0 < 8192; ++__Vi0) {
        vlSelf->mnist_cnn_top__DOT__u_feat_buf__DOT__bank0[__Vi0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 1811888389746501326ull);
    }
    for (int __Vi0 = 0; __Vi0 < 8192; ++__Vi0) {
        vlSelf->mnist_cnn_top__DOT__u_feat_buf__DOT__bank1[__Vi0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 17636881414242110640ull);
    }
    vlSelf->mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__clk = 0;
    vlSelf->mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rst = 0;
    vlSelf->mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_en = 0;
    vlSelf->mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_bank_sel = 0;
    vlSelf->mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_addr = 0;
    vlSelf->mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_data = 0;
    vlSelf->mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rd_en = 0;
    vlSelf->mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rd_bank_sel = 0;
    vlSelf->mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rd_addr = 0;
    vlSelf->mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rd_data = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14294888132904243401ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14595622522024163924ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__start = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16864878607699327005ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__act_in = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 15847523230074469763ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__rom_addr = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 18231555268631386971ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__rom_data = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 14132136097932895295ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__filter_base_0 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 16653319138756203009ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__filter_base_1 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 12633895388969049379ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__filter_base_2 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 9019109419345534843ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__filter_base_3 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 16842954386165383548ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__bias_0 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4177574605873849600ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__bias_1 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4754587003481449345ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__bias_2 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 12327142722638908127ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__bias_3 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 505172200216210745ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__out_acc_0 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 3741933278377909121ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__out_acc_1 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 17803447980047152644ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__out_acc_2 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 8991937909922193244ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__out_acc_3 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 18130124930991501256ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__out_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17878976160323221197ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6066108883475795583ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__state = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 8351468539351966619ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__mac_cnt = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 10472237144290388148ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__flush_cnt = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 7306883681028720958ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__clear_cnt = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 665345659604746504ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__mac_en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12498674621572610741ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__mac_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14318262603489382220ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__mac_valid_0 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8162980678045856881ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__mac_valid_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7314348075181542777ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__mac_valid_2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17387999706936428546ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__mac_valid_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1203221568363250915ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__cur_bias_0 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 15939937178365397375ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__cur_bias_1 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 11497452373322919251ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__cur_bias_2 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 13724810614858389151ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__cur_bias_3 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 991740880607280367ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__cur_base_0 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 14769183140468332490ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__cur_base_1 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 6343861727034897522ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__cur_base_2 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 689442811057284001ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__cur_base_3 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 10385953758906758713ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__w_r0 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 16402698459414913263ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__w_r1 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 10262557604853411546ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__w_r2 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 14881866033650964492ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__w_r3 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 17838157461805084270ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__a_r = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 6628695400588828634ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__mac_acc_0 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 899672029337246263ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__mac_acc_1 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 647436963973637382ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__mac_acc_2 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 13429161947070298131ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__mac_acc_3 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 9272791565620130739ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__v0 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1785483445984135687ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__v1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8261334584856462979ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__v2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9168663972294243990ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__v3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3779901345262662874ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__clk = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__rst = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__start = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__act_in = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__rom_addr = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__rom_data = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__filter_base_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__filter_base_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__filter_base_2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__filter_base_3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__bias_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__bias_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__bias_2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__bias_3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__done = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__state = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_cnt = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__flush_cnt = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__clear_cnt = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_en = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_base_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_base_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_base_2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_base_3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__a_r = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5386471663611945040ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16575471324908328914ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12863705679460942729ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15752262763534909559ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_0 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2611825899889652274ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11362626029172046522ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5401682355487195824ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16601618485898592073ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_0 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 11055697553976467436ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_1 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 4933756532612010204ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_2 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 7833372402412942152ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_3 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 4922841072770923307ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_0 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 6278199016151799448ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_1 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 2826567820399191923ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_2 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 12346172503116248419ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_3 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 10181960604699834333ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_0 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 11737399789423492549ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_1 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 9569296971369087333ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_2 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 9639741886853662464ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_3 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 15025465348243431506ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_0 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 17320450445604368655ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_1 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 15156238547187924866ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_2 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 13609161036276288863ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_3 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4652336612922419580ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_0 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9909716345943828556ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 709886889627987487ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12309038806757036969ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 292667781169515408ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__clk = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__rst = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__en = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15233365652247048309ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5847749991329445852ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13358503747985853368ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15963447260017170140ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__valid_in = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12616883021800831270ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__weight = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 2921637632733413670ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__activation = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 617253251943338589ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10122047372214770773ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__accumulator = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 7143341103801041131ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__valid_out = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8169178135875655252ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_weight = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 10644630278282244629ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_act = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 4196782136031259986ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8960555737918946956ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15499133899979566035ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 15339129975770568861ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_product = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 1046288556569330174ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17111800630793541966ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10509794979426412502ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 3593365725406960779ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s3_acc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 3000395663488155147ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s3_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10539895362294716499ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clk = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__rst = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__en = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_in = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__weight = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__activation = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__bias = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__accumulator = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_out = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_weight = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_act = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_bias = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_product = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_bias = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s3_acc = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s3_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13038344726508752826ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15727825048626745785ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16041139788182374667ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2590669301414819875ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__valid_in = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5881826915320822428ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__weight = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 9462488014397631019ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__activation = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 10351356447279137576ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10149073936663200924ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__accumulator = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 11571117794477034504ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__valid_out = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3241451989080457307ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_weight = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 15661252797598418563ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_act = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 1554318007636340120ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1686203405579687339ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6500410546524203162ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10162333574599774411ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_product = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 1783436614483091774ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2701869561610804346ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2245998965320290337ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4223361359371455686ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s3_acc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 5887271257429887478ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s3_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9489402677279431532ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clk = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__rst = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__en = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__valid_in = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__weight = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__activation = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__bias = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__accumulator = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__valid_out = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_weight = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_act = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_bias = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_product = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_bias = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s3_acc = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s3_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2761394687429181489ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7015109052835437997ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12551290078755787274ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2097535565346800151ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__valid_in = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11911973445311816106ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__weight = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 15769749007789608667ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__activation = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 694497889381829180ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10801634585665782333ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__accumulator = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 9170845800195626803ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__valid_out = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5324885809821929098ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_weight = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 5696423573584569085ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_act = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 17783451999829860070ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 18341773593403023319ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2106717374754270551ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 13553513143683436894ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_product = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 16079794021469636999ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 161975876750003581ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 202929236151206546ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 15255139016102703415ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s3_acc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 8804122982966195786ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s3_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5145785524599759889ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clk = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__rst = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__en = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__valid_in = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__weight = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__activation = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__bias = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__accumulator = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__valid_out = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_weight = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_act = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_bias = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_product = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_bias = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s3_acc = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s3_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3768559906029482817ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17698310449372233909ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15537386731624201717ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11744125175283127731ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__valid_in = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3127366751921537899ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__weight = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 11668200558964155152ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__activation = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 14814648071885634559ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10890057174448357746ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__accumulator = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 3655409695857459746ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__valid_out = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 147214972239898850ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_weight = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 5045694093849083069ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_act = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 7146117340269998620ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4186155911924772427ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2112487260665064670ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 9775978291063882981ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_product = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 12871790814440674660ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10415332807807441968ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14214699842293967303ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4504251901310344275ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s3_acc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 17007687808021215985ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s3_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14622297632109330069ull);
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clk = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__rst = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__en = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__valid_in = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__weight = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__activation = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__bias = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__accumulator = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__valid_out = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_weight = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_act = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_bias = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_product = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_bias = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s3_acc = 0;
    vlSelf->mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s3_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_max_pool__DOT__in_0 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 3934076165590854742ull);
    vlSelf->mnist_cnn_top__DOT__u_max_pool__DOT__in_1 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 12667144296174536718ull);
    vlSelf->mnist_cnn_top__DOT__u_max_pool__DOT__in_2 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 16857526784066136524ull);
    vlSelf->mnist_cnn_top__DOT__u_max_pool__DOT__in_3 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 982684967397859365ull);
    vlSelf->mnist_cnn_top__DOT__u_max_pool__DOT__max_out = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 4005186722406436090ull);
    vlSelf->mnist_cnn_top__DOT__u_max_pool__DOT__max_01 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 5762973247392881422ull);
    vlSelf->mnist_cnn_top__DOT__u_max_pool__DOT__max_23 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 14164584144826123241ull);
    vlSelf->mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__in_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__in_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__in_2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__in_3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__max_out = 0;
    vlSelf->mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__max_01 = 0;
    vlSelf->mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__max_23 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6661536255732753785ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6284206712598253787ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__start = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16384751208151414744ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__input_len = VL_SCOPED_RAND_RESET_I(11, __VscopeHash, 16927071221558526358ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__neuron_base_addr = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 13793364786020316346ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__act_in_0 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 16787270729345746404ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__act_in_1 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 14710554527976886534ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__act_in_2 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 14183865587969779513ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__act_in_3 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 9727420240589064301ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__rom_addr = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 15698290861724602749ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__rom_data = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 11081007923828196655ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__out_relu = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 17290365274597069264ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__out_acc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 16628549170282678172ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__bias_in = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 7276189867227344554ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__requant_shift = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 17613650179937872658ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__out_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 44117927483992189ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3274127723127397507ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__mac_cnt = VL_SCOPED_RAND_RESET_I(11, __VscopeHash, 11912143318497817636ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__flush_cnt = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 14607567658609434460ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__clear_cnt = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 18332951509141793923ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__w_r = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 292177322055205858ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__a_r = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 11250147609550164425ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__state = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 327636224771282198ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__mac_en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 18015876035851859004ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__mac_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17038332642563188610ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__mac_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3541942042506400488ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__mac_acc_0 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 14434801995876478750ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__mac_acc_1 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 13526734516836935602ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__mac_acc_2 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 6133616067890605515ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__mac_acc_3 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 2067289419454941747ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__v0 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17430726507928788146ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__v1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15628512754677233869ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__v2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8067933458098754568ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__v3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13726532428096952206ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__act_mux = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 12599179020058040574ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__clk = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__rst = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__start = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__input_len = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__neuron_base_addr = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_in_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_in_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_in_2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_in_3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__rom_addr = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__rom_data = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__out_relu = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__out_acc = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__bias_in = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__requant_shift = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__out_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__done = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_cnt = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__flush_cnt = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__clear_cnt = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__w_r = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__a_r = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__state = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_en = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_mux = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7785002942745000873ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8277231878597441419ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4588062042831070863ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3457460149718325305ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_in_0 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12928511651123821678ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_in_1 = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_in_2 = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_in_3 = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__weight_0 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 13484895178864915499ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__weight_1 = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__weight_2 = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__weight_3 = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__act_0 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 7125509583564461326ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__act_1 = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__act_2 = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__act_3 = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__bias_0 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 8861721343456486202ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__bias_1 = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__bias_2 = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__bias_3 = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_0 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 12381769256709297451ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_1 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 7589428009029106636ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_2 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 391981944990434470ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_3 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 17734843103010169106ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_0 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13478631363135963934ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17874215108450487313ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 705542208847071990ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8079789654481309205ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__clk = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__rst = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__en = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_in_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_in_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__weight_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__weight_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__act_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__bias_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__bias_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_0 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_1 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_2 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_3 = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4537706599691395886ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12046301382671081712ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5379044853390175747ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17671957745360052879ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_in = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4762401552035603746ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__weight = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 9468487000733872726ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__activation = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 430197268624360672ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4130083712676919545ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__accumulator = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10098222126044520711ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_out = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13936141387695993985ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_weight = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 8419348530815600709ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_act = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 18223582716396494338ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11508750799438378689ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17515520982878439726ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 1348592953641603326ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_product = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 13883743988200725705ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3170186898619151701ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2803184232218854252ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 16656844687608665863ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s3_acc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 14652116972829032724ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s3_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11376206595199394708ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clk = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__rst = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__en = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_in = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__weight = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__activation = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__bias = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__accumulator = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_out = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_weight = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_act = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s1_bias = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_product = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_bias = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s3_acc = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s3_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15142852253694415788ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3648988759541165226ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16256733537733089502ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16876073845007333308ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__valid_in = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__weight = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__activation = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__bias = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__accumulator = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 1585614361338185738ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__valid_out = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7996831252483490255ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_weight = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 14079421570608633898ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_act = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 4932057987961893065ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1812598350083926127ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4548993834311544965ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 16014002051925274895ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_product = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 1937573066816285963ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15446657426092164546ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6376004353689344559ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 8797999687508810362ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s3_acc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 7880050684549514439ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s3_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 247078232257552978ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clk = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__rst = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__en = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__accumulator = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__valid_out = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_weight = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_act = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_bias = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_product = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_bias = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s3_acc = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s3_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1143198015890891902ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6911073341951320025ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4699284239731707416ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5343234410489978969ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__valid_in = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__weight = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__activation = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__bias = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__accumulator = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 9079335673355693802ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__valid_out = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11750973345570288749ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_weight = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 3929298412063307933ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_act = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 10201500186094296594ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5529784070189217683ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2456695905686827759ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 16198663120760798183ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_product = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 7589567917408655026ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12897480141128770042ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17654859042914948552ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 9193681624414252607ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s3_acc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 7330700841339614381ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s3_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4561764623086238128ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clk = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__rst = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__en = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__accumulator = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__valid_out = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_weight = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_act = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_bias = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_product = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_bias = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s3_acc = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s3_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12182278009735332163ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16272832724018787100ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13617360377155792692ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12696223774582559436ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__valid_in = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__weight = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__activation = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__bias = 0U;
    ;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__accumulator = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 6528516028021549721ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__valid_out = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9925076857579076063ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_weight = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 13670766330801332394ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_act = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 4042596985477894025ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7778103738275874544ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2502778686745531388ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 7955459209327367792ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_product = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 8006624657565439350ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 18400507834969690604ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16707318292711504919ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 18419791106310438521ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s3_acc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 11631548368073177870ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s3_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8938719348216503992ull);
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clk = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__rst = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__en = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__accumulator = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__valid_out = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_weight = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_act = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_bias = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_product = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_valid = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_clear = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_bias = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s3_acc = 0;
    vlSelf->mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s3_valid = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VstlTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VicoTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VactTriggered[__Vi0] = 0;
    }
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_axi__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fsm__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_bias_rom__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_img_buf__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_feat_buf__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__rst__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__rst__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__rst__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__rst__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__rst__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__rst__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__rst__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__rst__0 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
}

VL_ATTR_COLD void Vtop___024root___configure_coverage(Vtop___024root* vlSelf, bool first) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___configure_coverage\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    (void)first;  // Prevent unused variable warning
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[0]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 6, 24, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "clk");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[2]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 7, 24, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "rst");
    vlSelf->__vlCoverToggleInsert(0, 3, 1, &(vlSymsp->__Vcoverage[4]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 8, 24, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "s_awaddr");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[12]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 9, 24, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "s_awvalid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[14]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 10, 24, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "s_awready");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[16]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 11, 24, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "s_wdata");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[80]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 12, 24, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "s_wvalid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[82]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 13, 24, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "s_wready");
    vlSelf->__vlCoverToggleInsert(0, 1, 1, &(vlSymsp->__Vcoverage[84]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 14, 24, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "s_bresp");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[88]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 15, 24, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "s_bvalid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[90]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 16, 24, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "s_bready");
    vlSelf->__vlCoverToggleInsert(0, 3, 1, &(vlSymsp->__Vcoverage[92]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 17, 24, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "s_araddr");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[100]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 18, 24, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "s_arvalid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[102]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 19, 24, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "s_arready");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[104]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 20, 24, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "s_rdata");
    vlSelf->__vlCoverToggleInsert(0, 1, 1, &(vlSymsp->__Vcoverage[168]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 21, 24, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "s_rresp");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[172]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 22, 24, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "s_rvalid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[174]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 23, 24, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "s_rready");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[176]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 27, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "ctrl_start");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[178]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 28, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "status_done");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[180]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 29, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "status_busy");
    vlSelf->__vlCoverToggleInsert(0, 3, 1, &(vlSymsp->__Vcoverage[182]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 30, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "result_class_wire");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[190]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 31, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "img_wr_en_w");
    vlSelf->__vlCoverToggleInsert(0, 9, 1, &(vlSymsp->__Vcoverage[192]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 32, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "img_wr_addr_w");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[212]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 33, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "img_wr_data_w");
    vlSelf->__vlCoverToggleInsert(0, 3, 1, &(vlSymsp->__Vcoverage[228]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 51, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "fsm_state");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[236]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 52, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "fsm_inference_done");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[238]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 53, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "fsm_busy");
    vlSelf->__vlCoverToggleInsert(0, 3, 1, &(vlSymsp->__Vcoverage[240]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 54, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "fsm_result_class");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[248]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 55, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "conv_start_w");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[250]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 55, 27, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "pool_start_w");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[252]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 55, 41, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "pool_valid_in_w");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[254]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 55, 58, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "fc_start_w");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[256]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 56, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "conv_done_w");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[258]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 56, 26, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "pool_done_w");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[260]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 56, 39, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "fc_done_w");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[262]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 57, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "conv_filter_base_0_w");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[294]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 57, 35, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "conv_filter_base_1_w");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[326]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 58, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "conv_filter_base_2_w");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[358]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 58, 35, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "conv_filter_base_3_w");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[390]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 59, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "conv_bias_addr_0_w");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[406]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 60, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "fc_neuron_base_w");
    vlSelf->__vlCoverToggleInsert(0, 10, 1, &(vlSymsp->__Vcoverage[438]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 61, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "fc_input_len_w");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[460]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 62, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "act_wr_en_w");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[462]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 62, 26, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "act_wr_bank_w");
    vlSelf->__vlCoverToggleInsert(0, 12, 1, &(vlSymsp->__Vcoverage[464]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 63, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "act_wr_addr_w");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[490]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 64, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "act_wr_data_w");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[506]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 65, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "act_rd_en_w");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[508]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 65, 26, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "act_rd_bank_w");
    vlSelf->__vlCoverToggleInsert(0, 12, 1, &(vlSymsp->__Vcoverage[510]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 66, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "act_rd_addr_w");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[536]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 67, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "img_rd_en_w");
    vlSelf->__vlCoverToggleInsert(0, 9, 1, &(vlSymsp->__Vcoverage[538]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 68, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "img_rd_addr_w");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[558]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 69, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "bias_addr_w");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[574]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 70, 20, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "conv_out_0_w");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[638]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 70, 34, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "conv_out_1_w");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[702]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 70, 48, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "conv_out_2_w");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[766]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 70, 62, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "conv_out_3_w");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[830]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 71, 20, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "fc_out_acc_w");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[894]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 72, 20, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "bias_data_w");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[958]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 104, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "conv_rom_addr_w");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[990]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 105, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "fc_rom_addr_w");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[1022]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 106, 19, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "weight_data_w");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1038]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 107, 6, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "in_fc");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[1040]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 108, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "weight_rom_addr_w");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1072]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 117, 6, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "in_conv");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[1074]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 118, 12, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "bias_rom_addr_w");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[1090]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 127, 19, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "img_rd_data_w");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[1106]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 140, 19, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "act_rd_data_w");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1122]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 143, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "pool_wr_en_r");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1124]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 144, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "pool_wr_bank");
    vlSelf->__vlCoverToggleInsert(0, 12, 1, &(vlSymsp->__Vcoverage[1126]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 145, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "pool_wr_addr_r");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[1152]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 146, 19, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "pool_max_out");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1168]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 148, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "fb_wr_en");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1170]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 149, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "fb_wr_bank");
    vlSelf->__vlCoverToggleInsert(0, 12, 1, &(vlSymsp->__Vcoverage[1172]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 150, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "fb_wr_addr");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[1198]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 151, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "fb_wr_data");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1214]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 162, 6, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "in_conv2");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[1216]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 163, 19, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "conv_act_in");
    vlSelf->__vlCoverToggleInsert(0, 1, 1, &(vlSymsp->__Vcoverage[1232]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 183, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "pool_pix_cnt");
    vlSelf->__vlCoverToggleInsert(0, 10, 1, &(vlSymsp->__Vcoverage[1236]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 184, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "pool_out_cnt");
    vlSelf->__vlCoverToggleInsert(0, 10, 1, &(vlSymsp->__Vcoverage[1258]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 185, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "pool_total");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[1280]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 186, 18, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "pool_p0");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[1296]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 186, 27, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "pool_p1");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[1312]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 186, 36, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "pool_p2");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1328]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 187, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "pool_wr_en_reg");
    vlSelf->__vlCoverToggleInsert(0, 12, 1, &(vlSymsp->__Vcoverage[1330]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 188, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "pool_wr_addr_reg");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1356]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 189, 13, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "pool_done_r");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[1358]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 255, 19, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "fc_out_relu_w");
    vlSelf->__vlCoverToggleInsert(0, 1, 1, &(vlSymsp->__Vcoverage[1374]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 256, 12, ".mnist_cnn_top", "v_toggle/mnist_cnn_top", "fc_requant_shift_w");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1378]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 4, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "clk");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1380]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 5, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "rst");
    vlSelf->__vlCoverToggleInsert(0, 3, 1, &(vlSymsp->__Vcoverage[1382]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 6, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "s_awaddr");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1390]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 7, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "s_awvalid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1392]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 8, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "s_awready");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[1394]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 9, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "s_wdata");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1458]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 10, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "s_wvalid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1460]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 11, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "s_wready");
    vlSelf->__vlCoverToggleInsert(0, 1, 1, &(vlSymsp->__Vcoverage[1462]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 12, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "s_bresp");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1466]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 13, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "s_bvalid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1468]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 14, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "s_bready");
    vlSelf->__vlCoverToggleInsert(0, 3, 1, &(vlSymsp->__Vcoverage[1470]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 15, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "s_araddr");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1478]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 16, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "s_arvalid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1480]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 17, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "s_arready");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[1482]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 18, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "s_rdata");
    vlSelf->__vlCoverToggleInsert(0, 1, 1, &(vlSymsp->__Vcoverage[1546]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 19, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "s_rresp");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1550]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 20, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "s_rvalid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1552]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 21, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "s_rready");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1554]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 22, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "ctrl_start");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1556]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 23, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "status_done");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1558]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 24, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "status_busy");
    vlSelf->__vlCoverToggleInsert(0, 3, 1, &(vlSymsp->__Vcoverage[1560]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 25, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "result_class");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1568]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 26, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "img_wr_en");
    vlSelf->__vlCoverToggleInsert(0, 9, 1, &(vlSymsp->__Vcoverage[1570]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 27, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "img_wr_addr");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[1590]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 28, 24, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "img_wr_data");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1606]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/axi/axi_lite_slave.v", 31, 5, ".mnist_cnn_top.u_axi", "v_toggle/axi_lite_slave", "done_latch");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1608]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 8, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "clk");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1610]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 9, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "rst");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1612]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 10, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "start");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1614]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 12, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "conv_start");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1616]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 13, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "conv_done");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[1618]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 14, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "conv_filter_base_0");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[1650]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 15, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "conv_filter_base_1");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[1682]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 16, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "conv_filter_base_2");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[1714]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 17, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "conv_filter_base_3");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[1746]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 19, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "conv_bias_addr_0");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[1762]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 20, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "conv_bias_addr_1");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[1778]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 21, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "conv_bias_addr_2");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[1794]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 22, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "conv_bias_addr_3");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1810]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 24, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "pool_start");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1812]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 25, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "pool_valid_in");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1814]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 26, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "pool_done");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1816]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 28, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "fc_start");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1818]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 29, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "fc_done");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[1820]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 30, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "fc_neuron_base");
    vlSelf->__vlCoverToggleInsert(0, 10, 1, &(vlSymsp->__Vcoverage[1852]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 31, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "fc_input_len");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1874]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 33, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "act_wr_en");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1876]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 34, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "act_wr_bank");
    vlSelf->__vlCoverToggleInsert(0, 12, 1, &(vlSymsp->__Vcoverage[1878]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 35, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "act_wr_addr");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[1904]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 36, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "act_wr_data");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1920]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 37, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "act_rd_en");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1922]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 38, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "act_rd_bank");
    vlSelf->__vlCoverToggleInsert(0, 12, 1, &(vlSymsp->__Vcoverage[1924]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 39, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "act_rd_addr");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[1950]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 41, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "img_rd_en");
    vlSelf->__vlCoverToggleInsert(0, 9, 1, &(vlSymsp->__Vcoverage[1952]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 42, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "img_rd_addr");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[1972]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 44, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "bias_addr");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[1988]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 46, 31, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "fc_out_acc");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[2052]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 48, 31, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "conv_out_0");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[2116]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 49, 31, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "conv_out_1");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[2180]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 50, 31, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "conv_out_2");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[2244]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 51, 31, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "conv_out_3");
    vlSelf->__vlCoverToggleInsert(0, 3, 1, &(vlSymsp->__Vcoverage[2308]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 53, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "state");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[2316]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 54, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "inference_done");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[2318]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 55, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "busy");
    vlSelf->__vlCoverToggleInsert(0, 3, 1, &(vlSymsp->__Vcoverage[2320]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 56, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "result_class");
    vlSelf->__vlCoverToggleInsert(0, 1, 1, &(vlSymsp->__Vcoverage[2328]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 57, 24, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "fc_requant_shift");
    vlSelf->__vlCoverToggleInsert(0, 1, 1, &(vlSymsp->__Vcoverage[2332]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 76, 12, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "sub");
    vlSelf->__vlCoverToggleInsert(0, 9, 1, &(vlSymsp->__Vcoverage[2336]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 77, 12, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "pixel_cnt");
    vlSelf->__vlCoverToggleInsert(0, 4, 1, &(vlSymsp->__Vcoverage[2356]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 78, 12, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "filter_cnt");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[2366]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 79, 12, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "neuron_cnt");
    vlSelf->__vlCoverToggleInsert(0, 12, 1, &(vlSymsp->__Vcoverage[2382]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 80, 12, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "pool_rd_cnt");
    vlSelf->__vlCoverToggleInsert(0, 3, 1, &(vlSymsp->__Vcoverage[2408]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 81, 12, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "argmax_cnt");
    vlSelf->__vlCoverToggleInsert(0, 1, 1, &(vlSymsp->__Vcoverage[2416]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 82, 12, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "wr4_cnt");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[2420]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 84, 19, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "max_val");
    vlSelf->__vlCoverToggleInsert(0, 4, 1, &(vlSymsp->__Vcoverage[2484]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 90, 12, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "f0");
    vlSelf->__vlCoverToggleInsert(0, 4, 1, &(vlSymsp->__Vcoverage[2494]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 91, 12, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "f1");
    vlSelf->__vlCoverToggleInsert(0, 4, 1, &(vlSymsp->__Vcoverage[2504]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 92, 12, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "f2");
    vlSelf->__vlCoverToggleInsert(0, 4, 1, &(vlSymsp->__Vcoverage[2514]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 93, 12, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "f3");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[2524]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 95, 13, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "c1_fb0");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[2556]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 96, 13, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "c1_fb1");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[2588]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 97, 13, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "c1_fb2");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[2620]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 98, 13, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "c1_fb3");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[2652]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 100, 13, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "c2_fb0");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[2684]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 101, 13, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "c2_fb1");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[2716]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 102, 13, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "c2_fb2");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[2748]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 103, 13, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "c2_fb3");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[2780]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 106, 13, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "fc1_nb");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[2812]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/control/fsm_controller.v", 110, 13, ".mnist_cnn_top.u_fsm", "v_toggle/fsm_controller", "fc2_nb");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[2844]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/weight_rom.v", 3, 24, ".mnist_cnn_top.u_weight_rom", "v_toggle/weight_rom", "clk");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[2846]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/weight_rom.v", 4, 24, ".mnist_cnn_top.u_weight_rom", "v_toggle/weight_rom", "addr");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[2878]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/weight_rom.v", 5, 31, ".mnist_cnn_top.u_weight_rom", "v_toggle/weight_rom", "data_out");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[2894]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/bias_rom.v", 2, 24, ".mnist_cnn_top.u_bias_rom", "v_toggle/bias_rom", "clk");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[2896]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/bias_rom.v", 3, 24, ".mnist_cnn_top.u_bias_rom", "v_toggle/bias_rom", "addr");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[2912]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/bias_rom.v", 4, 31, ".mnist_cnn_top.u_bias_rom", "v_toggle/bias_rom", "data_out");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[2976]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/image_buffer.v", 18, 24, ".mnist_cnn_top.u_img_buf", "v_toggle/image_buffer", "clk");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[2978]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/image_buffer.v", 19, 24, ".mnist_cnn_top.u_img_buf", "v_toggle/image_buffer", "rst");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[2980]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/image_buffer.v", 20, 24, ".mnist_cnn_top.u_img_buf", "v_toggle/image_buffer", "wr_en");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[2982]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/image_buffer.v", 21, 24, ".mnist_cnn_top.u_img_buf", "v_toggle/image_buffer", "rd_en");
    vlSelf->__vlCoverToggleInsert(0, 9, 1, &(vlSymsp->__Vcoverage[2984]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/image_buffer.v", 22, 24, ".mnist_cnn_top.u_img_buf", "v_toggle/image_buffer", "wr_addr");
    vlSelf->__vlCoverToggleInsert(0, 9, 1, &(vlSymsp->__Vcoverage[3004]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/image_buffer.v", 23, 24, ".mnist_cnn_top.u_img_buf", "v_toggle/image_buffer", "rd_addr");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[3024]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/image_buffer.v", 24, 30, ".mnist_cnn_top.u_img_buf", "v_toggle/image_buffer", "wr_data");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[3040]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/image_buffer.v", 25, 30, ".mnist_cnn_top.u_img_buf", "v_toggle/image_buffer", "rd_data");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[3056]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/feature_buffer.v", 7, 24, ".mnist_cnn_top.u_feat_buf", "v_toggle/feature_buffer", "clk");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[3058]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/feature_buffer.v", 8, 24, ".mnist_cnn_top.u_feat_buf", "v_toggle/feature_buffer", "rst");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[3060]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/feature_buffer.v", 9, 24, ".mnist_cnn_top.u_feat_buf", "v_toggle/feature_buffer", "wr_en");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[3062]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/feature_buffer.v", 10, 24, ".mnist_cnn_top.u_feat_buf", "v_toggle/feature_buffer", "wr_bank_sel");
    vlSelf->__vlCoverToggleInsert(0, 12, 1, &(vlSymsp->__Vcoverage[3064]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/feature_buffer.v", 11, 24, ".mnist_cnn_top.u_feat_buf", "v_toggle/feature_buffer", "wr_addr");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[3090]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/feature_buffer.v", 12, 24, ".mnist_cnn_top.u_feat_buf", "v_toggle/feature_buffer", "wr_data");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[3106]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/feature_buffer.v", 13, 24, ".mnist_cnn_top.u_feat_buf", "v_toggle/feature_buffer", "rd_en");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[3108]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/feature_buffer.v", 14, 24, ".mnist_cnn_top.u_feat_buf", "v_toggle/feature_buffer", "rd_bank_sel");
    vlSelf->__vlCoverToggleInsert(0, 12, 1, &(vlSymsp->__Vcoverage[3110]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/feature_buffer.v", 15, 24, ".mnist_cnn_top.u_feat_buf", "v_toggle/feature_buffer", "rd_addr");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[3136]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/memory/feature_buffer.v", 16, 30, ".mnist_cnn_top.u_feat_buf", "v_toggle/feature_buffer", "rd_data");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[3152]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 6, 24, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "clk");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[3154]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 7, 24, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "rst");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[3156]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 8, 24, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "start");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[3158]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 9, 31, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "act_in");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[3174]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 10, 24, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "rom_addr");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[3206]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 11, 31, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "rom_data");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[3222]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 12, 24, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "filter_base_0");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[3254]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 13, 24, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "filter_base_1");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[3286]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 14, 24, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "filter_base_2");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[3318]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 15, 24, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "filter_base_3");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[3350]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 16, 31, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "bias_0");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[3414]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 17, 31, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "bias_1");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[3478]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 18, 31, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "bias_2");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[3542]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 19, 31, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "bias_3");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[3606]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 20, 31, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "out_acc_0");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[3670]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 21, 31, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "out_acc_1");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[3734]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 22, 31, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "out_acc_2");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[3798]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 23, 31, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "out_acc_3");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[3862]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 24, 24, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "out_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[3864]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 25, 24, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "done");
    vlSelf->__vlCoverToggleInsert(0, 2, 1, &(vlSymsp->__Vcoverage[3866]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 35, 12, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "state");
    vlSelf->__vlCoverToggleInsert(0, 3, 1, &(vlSymsp->__Vcoverage[3872]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 36, 12, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "mac_cnt");
    vlSelf->__vlCoverToggleInsert(0, 3, 1, &(vlSymsp->__Vcoverage[3880]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 37, 12, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "flush_cnt");
    vlSelf->__vlCoverToggleInsert(0, 1, 1, &(vlSymsp->__Vcoverage[3888]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 38, 12, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "clear_cnt");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[3892]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 39, 5, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "mac_en");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[3894]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 40, 5, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "mac_clear");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[3896]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 41, 5, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "mac_valid_0");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[3898]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 41, 18, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "mac_valid_1");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[3900]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 41, 31, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "mac_valid_2");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[3902]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 41, 44, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "mac_valid_3");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[3904]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 42, 19, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "cur_bias_0");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[3968]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 42, 31, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "cur_bias_1");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[4032]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 42, 43, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "cur_bias_2");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[4096]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 42, 55, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "cur_bias_3");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[4160]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 43, 12, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "cur_base_0");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[4192]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 45, 12, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "cur_base_1");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[4224]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 45, 24, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "cur_base_2");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[4256]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 45, 36, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "cur_base_3");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[4288]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 47, 18, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "w_r0");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[4304]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 47, 24, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "w_r1");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[4320]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 47, 30, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "w_r2");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[4336]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 47, 36, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "w_r3");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[4352]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 48, 18, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "a_r");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[4368]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 49, 20, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "mac_acc_0");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[4432]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 49, 31, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "mac_acc_1");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[4496]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 49, 42, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "mac_acc_2");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[4560]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 49, 53, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "mac_acc_3");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[4624]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 51, 6, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "v0");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[4626]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 51, 10, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "v1");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[4628]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 51, 14, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "v2");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[4630]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/conv/conv_engine.v", 51, 18, ".mnist_cnn_top.u_conv", "v_toggle/conv_engine", "v3");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[4632]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 7, 24, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "clk");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[4634]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 8, 24, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "rst");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[4636]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 9, 24, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "en");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[4638]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 10, 24, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "clear");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[4640]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 11, 24, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "valid_in_0");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[4642]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 12, 24, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "valid_in_1");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[4644]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 13, 24, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "valid_in_2");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[4646]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 14, 24, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "valid_in_3");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[4648]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 15, 31, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "weight_0");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[4664]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 16, 31, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "weight_1");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[4680]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 17, 31, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "weight_2");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[4696]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 18, 31, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "weight_3");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[4712]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 19, 31, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "act_0");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[4728]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 20, 31, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "act_1");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[4744]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 21, 31, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "act_2");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[4760]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 22, 31, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "act_3");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[4776]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 23, 31, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "bias_0");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[4840]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 24, 31, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "bias_1");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[4904]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 25, 31, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "bias_2");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[4968]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 26, 31, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "bias_3");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[5032]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 27, 31, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "acc_0");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[5096]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 28, 31, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "acc_1");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[5160]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 29, 31, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "acc_2");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[5224]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 30, 31, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "acc_3");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[5288]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 31, 24, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "valid_0");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[5290]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 32, 24, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "valid_1");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[5292]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 33, 24, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "valid_2");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[5294]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 34, 24, ".mnist_cnn_top.u_conv.u_mac_array", "v_toggle/mac_array", "valid_3");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[5296]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 3, 24, ".mnist_cnn_top.u_conv.u_mac_array.u0", "v_toggle/mac_unit", "clk");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[5298]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 4, 24, ".mnist_cnn_top.u_conv.u_mac_array.u0", "v_toggle/mac_unit", "rst");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[5300]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 5, 24, ".mnist_cnn_top.u_conv.u_mac_array.u0", "v_toggle/mac_unit", "en");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[5302]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 6, 24, ".mnist_cnn_top.u_conv.u_mac_array.u0", "v_toggle/mac_unit", "clear");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[5304]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 7, 24, ".mnist_cnn_top.u_conv.u_mac_array.u0", "v_toggle/mac_unit", "valid_in");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[5306]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 8, 31, ".mnist_cnn_top.u_conv.u_mac_array.u0", "v_toggle/mac_unit", "weight");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[5322]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 9, 31, ".mnist_cnn_top.u_conv.u_mac_array.u0", "v_toggle/mac_unit", "activation");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[5338]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 10, 31, ".mnist_cnn_top.u_conv.u_mac_array.u0", "v_toggle/mac_unit", "bias");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[5402]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 11, 31, ".mnist_cnn_top.u_conv.u_mac_array.u0", "v_toggle/mac_unit", "accumulator");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[5466]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 12, 24, ".mnist_cnn_top.u_conv.u_mac_array.u0", "v_toggle/mac_unit", "valid_out");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[5468]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 14, 19, ".mnist_cnn_top.u_conv.u_mac_array.u0", "v_toggle/mac_unit", "s1_weight");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[5484]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 15, 19, ".mnist_cnn_top.u_conv.u_mac_array.u0", "v_toggle/mac_unit", "s1_act");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[5500]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 16, 19, ".mnist_cnn_top.u_conv.u_mac_array.u0", "v_toggle/mac_unit", "s1_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[5502]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 17, 19, ".mnist_cnn_top.u_conv.u_mac_array.u0", "v_toggle/mac_unit", "s1_clear");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[5504]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 18, 19, ".mnist_cnn_top.u_conv.u_mac_array.u0", "v_toggle/mac_unit", "s1_bias");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[5568]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 19, 19, ".mnist_cnn_top.u_conv.u_mac_array.u0", "v_toggle/mac_unit", "s2_product");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[5600]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 20, 19, ".mnist_cnn_top.u_conv.u_mac_array.u0", "v_toggle/mac_unit", "s2_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[5602]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 21, 19, ".mnist_cnn_top.u_conv.u_mac_array.u0", "v_toggle/mac_unit", "s2_clear");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[5604]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 22, 19, ".mnist_cnn_top.u_conv.u_mac_array.u0", "v_toggle/mac_unit", "s2_bias");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[5668]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 23, 19, ".mnist_cnn_top.u_conv.u_mac_array.u0", "v_toggle/mac_unit", "s3_acc");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[5732]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 24, 19, ".mnist_cnn_top.u_conv.u_mac_array.u0", "v_toggle/mac_unit", "s3_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[5734]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 3, 24, ".mnist_cnn_top.u_conv.u_mac_array.u1", "v_toggle/mac_unit", "clk");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[5736]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 4, 24, ".mnist_cnn_top.u_conv.u_mac_array.u1", "v_toggle/mac_unit", "rst");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[5738]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 5, 24, ".mnist_cnn_top.u_conv.u_mac_array.u1", "v_toggle/mac_unit", "en");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[5740]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 6, 24, ".mnist_cnn_top.u_conv.u_mac_array.u1", "v_toggle/mac_unit", "clear");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[5742]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 7, 24, ".mnist_cnn_top.u_conv.u_mac_array.u1", "v_toggle/mac_unit", "valid_in");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[5744]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 8, 31, ".mnist_cnn_top.u_conv.u_mac_array.u1", "v_toggle/mac_unit", "weight");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[5760]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 9, 31, ".mnist_cnn_top.u_conv.u_mac_array.u1", "v_toggle/mac_unit", "activation");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[5776]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 10, 31, ".mnist_cnn_top.u_conv.u_mac_array.u1", "v_toggle/mac_unit", "bias");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[5840]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 11, 31, ".mnist_cnn_top.u_conv.u_mac_array.u1", "v_toggle/mac_unit", "accumulator");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[5904]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 12, 24, ".mnist_cnn_top.u_conv.u_mac_array.u1", "v_toggle/mac_unit", "valid_out");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[5906]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 14, 19, ".mnist_cnn_top.u_conv.u_mac_array.u1", "v_toggle/mac_unit", "s1_weight");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[5922]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 15, 19, ".mnist_cnn_top.u_conv.u_mac_array.u1", "v_toggle/mac_unit", "s1_act");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[5938]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 16, 19, ".mnist_cnn_top.u_conv.u_mac_array.u1", "v_toggle/mac_unit", "s1_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[5940]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 17, 19, ".mnist_cnn_top.u_conv.u_mac_array.u1", "v_toggle/mac_unit", "s1_clear");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[5942]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 18, 19, ".mnist_cnn_top.u_conv.u_mac_array.u1", "v_toggle/mac_unit", "s1_bias");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[6006]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 19, 19, ".mnist_cnn_top.u_conv.u_mac_array.u1", "v_toggle/mac_unit", "s2_product");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6038]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 20, 19, ".mnist_cnn_top.u_conv.u_mac_array.u1", "v_toggle/mac_unit", "s2_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6040]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 21, 19, ".mnist_cnn_top.u_conv.u_mac_array.u1", "v_toggle/mac_unit", "s2_clear");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[6042]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 22, 19, ".mnist_cnn_top.u_conv.u_mac_array.u1", "v_toggle/mac_unit", "s2_bias");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[6106]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 23, 19, ".mnist_cnn_top.u_conv.u_mac_array.u1", "v_toggle/mac_unit", "s3_acc");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6170]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 24, 19, ".mnist_cnn_top.u_conv.u_mac_array.u1", "v_toggle/mac_unit", "s3_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6172]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 3, 24, ".mnist_cnn_top.u_conv.u_mac_array.u2", "v_toggle/mac_unit", "clk");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6174]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 4, 24, ".mnist_cnn_top.u_conv.u_mac_array.u2", "v_toggle/mac_unit", "rst");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6176]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 5, 24, ".mnist_cnn_top.u_conv.u_mac_array.u2", "v_toggle/mac_unit", "en");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6178]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 6, 24, ".mnist_cnn_top.u_conv.u_mac_array.u2", "v_toggle/mac_unit", "clear");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6180]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 7, 24, ".mnist_cnn_top.u_conv.u_mac_array.u2", "v_toggle/mac_unit", "valid_in");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[6182]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 8, 31, ".mnist_cnn_top.u_conv.u_mac_array.u2", "v_toggle/mac_unit", "weight");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[6198]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 9, 31, ".mnist_cnn_top.u_conv.u_mac_array.u2", "v_toggle/mac_unit", "activation");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[6214]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 10, 31, ".mnist_cnn_top.u_conv.u_mac_array.u2", "v_toggle/mac_unit", "bias");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[6278]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 11, 31, ".mnist_cnn_top.u_conv.u_mac_array.u2", "v_toggle/mac_unit", "accumulator");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6342]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 12, 24, ".mnist_cnn_top.u_conv.u_mac_array.u2", "v_toggle/mac_unit", "valid_out");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[6344]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 14, 19, ".mnist_cnn_top.u_conv.u_mac_array.u2", "v_toggle/mac_unit", "s1_weight");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[6360]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 15, 19, ".mnist_cnn_top.u_conv.u_mac_array.u2", "v_toggle/mac_unit", "s1_act");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6376]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 16, 19, ".mnist_cnn_top.u_conv.u_mac_array.u2", "v_toggle/mac_unit", "s1_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6378]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 17, 19, ".mnist_cnn_top.u_conv.u_mac_array.u2", "v_toggle/mac_unit", "s1_clear");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[6380]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 18, 19, ".mnist_cnn_top.u_conv.u_mac_array.u2", "v_toggle/mac_unit", "s1_bias");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[6444]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 19, 19, ".mnist_cnn_top.u_conv.u_mac_array.u2", "v_toggle/mac_unit", "s2_product");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6476]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 20, 19, ".mnist_cnn_top.u_conv.u_mac_array.u2", "v_toggle/mac_unit", "s2_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6478]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 21, 19, ".mnist_cnn_top.u_conv.u_mac_array.u2", "v_toggle/mac_unit", "s2_clear");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[6480]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 22, 19, ".mnist_cnn_top.u_conv.u_mac_array.u2", "v_toggle/mac_unit", "s2_bias");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[6544]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 23, 19, ".mnist_cnn_top.u_conv.u_mac_array.u2", "v_toggle/mac_unit", "s3_acc");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6608]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 24, 19, ".mnist_cnn_top.u_conv.u_mac_array.u2", "v_toggle/mac_unit", "s3_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6610]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 3, 24, ".mnist_cnn_top.u_conv.u_mac_array.u3", "v_toggle/mac_unit", "clk");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6612]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 4, 24, ".mnist_cnn_top.u_conv.u_mac_array.u3", "v_toggle/mac_unit", "rst");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6614]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 5, 24, ".mnist_cnn_top.u_conv.u_mac_array.u3", "v_toggle/mac_unit", "en");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6616]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 6, 24, ".mnist_cnn_top.u_conv.u_mac_array.u3", "v_toggle/mac_unit", "clear");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6618]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 7, 24, ".mnist_cnn_top.u_conv.u_mac_array.u3", "v_toggle/mac_unit", "valid_in");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[6620]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 8, 31, ".mnist_cnn_top.u_conv.u_mac_array.u3", "v_toggle/mac_unit", "weight");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[6636]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 9, 31, ".mnist_cnn_top.u_conv.u_mac_array.u3", "v_toggle/mac_unit", "activation");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[6652]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 10, 31, ".mnist_cnn_top.u_conv.u_mac_array.u3", "v_toggle/mac_unit", "bias");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[6716]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 11, 31, ".mnist_cnn_top.u_conv.u_mac_array.u3", "v_toggle/mac_unit", "accumulator");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6780]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 12, 24, ".mnist_cnn_top.u_conv.u_mac_array.u3", "v_toggle/mac_unit", "valid_out");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[6782]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 14, 19, ".mnist_cnn_top.u_conv.u_mac_array.u3", "v_toggle/mac_unit", "s1_weight");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[6798]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 15, 19, ".mnist_cnn_top.u_conv.u_mac_array.u3", "v_toggle/mac_unit", "s1_act");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6814]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 16, 19, ".mnist_cnn_top.u_conv.u_mac_array.u3", "v_toggle/mac_unit", "s1_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6816]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 17, 19, ".mnist_cnn_top.u_conv.u_mac_array.u3", "v_toggle/mac_unit", "s1_clear");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[6818]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 18, 19, ".mnist_cnn_top.u_conv.u_mac_array.u3", "v_toggle/mac_unit", "s1_bias");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[6882]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 19, 19, ".mnist_cnn_top.u_conv.u_mac_array.u3", "v_toggle/mac_unit", "s2_product");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6914]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 20, 19, ".mnist_cnn_top.u_conv.u_mac_array.u3", "v_toggle/mac_unit", "s2_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[6916]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 21, 19, ".mnist_cnn_top.u_conv.u_mac_array.u3", "v_toggle/mac_unit", "s2_clear");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[6918]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 22, 19, ".mnist_cnn_top.u_conv.u_mac_array.u3", "v_toggle/mac_unit", "s2_bias");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[6982]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 23, 19, ".mnist_cnn_top.u_conv.u_mac_array.u3", "v_toggle/mac_unit", "s3_acc");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7046]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 24, 19, ".mnist_cnn_top.u_conv.u_mac_array.u3", "v_toggle/mac_unit", "s3_valid");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7048]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/pooling/max_pool.v", 9, 41, ".mnist_cnn_top.u_max_pool", "v_toggle/max_pool", "in_0");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7064]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/pooling/max_pool.v", 10, 41, ".mnist_cnn_top.u_max_pool", "v_toggle/max_pool", "in_1");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7080]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/pooling/max_pool.v", 11, 41, ".mnist_cnn_top.u_max_pool", "v_toggle/max_pool", "in_2");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7096]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/pooling/max_pool.v", 12, 41, ".mnist_cnn_top.u_max_pool", "v_toggle/max_pool", "in_3");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7112]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/pooling/max_pool.v", 13, 41, ".mnist_cnn_top.u_max_pool", "v_toggle/max_pool", "max_out");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7128]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/pooling/max_pool.v", 16, 30, ".mnist_cnn_top.u_max_pool", "v_toggle/max_pool", "max_01");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7144]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/pooling/max_pool.v", 17, 30, ".mnist_cnn_top.u_max_pool", "v_toggle/max_pool", "max_23");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7160]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 9, 24, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "clk");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7162]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 10, 24, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "rst");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7164]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 11, 24, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "start");
    vlSelf->__vlCoverToggleInsert(0, 10, 1, &(vlSymsp->__Vcoverage[7166]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 12, 24, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "input_len");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[7188]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 13, 24, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "neuron_base_addr");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7220]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 14, 30, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "act_in_0");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7236]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 15, 30, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "act_in_1");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7252]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 16, 30, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "act_in_2");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7268]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 17, 30, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "act_in_3");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[7284]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 18, 24, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "rom_addr");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7316]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 19, 30, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "rom_data");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7332]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 20, 31, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "out_relu");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[7348]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 21, 31, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "out_acc");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[7412]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 22, 31, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "bias_in");
    vlSelf->__vlCoverToggleInsert(0, 1, 1, &(vlSymsp->__Vcoverage[7476]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 23, 24, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "requant_shift");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7480]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 24, 24, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "out_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7482]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 25, 24, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "done");
    vlSelf->__vlCoverToggleInsert(0, 10, 1, &(vlSymsp->__Vcoverage[7484]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 28, 12, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "mac_cnt");
    vlSelf->__vlCoverToggleInsert(0, 2, 1, &(vlSymsp->__Vcoverage[7506]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 29, 12, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "flush_cnt");
    vlSelf->__vlCoverToggleInsert(0, 1, 1, &(vlSymsp->__Vcoverage[7512]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 30, 12, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "clear_cnt");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7516]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 31, 18, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "w_r");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7532]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 32, 18, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "a_r");
    vlSelf->__vlCoverToggleInsert(0, 2, 1, &(vlSymsp->__Vcoverage[7548]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 42, 11, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "state");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7554]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 43, 5, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "mac_en");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7556]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 44, 5, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "mac_clear");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7558]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 45, 5, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "mac_valid");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[7560]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 47, 20, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "mac_acc_0");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[7624]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 47, 31, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "mac_acc_1");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[7688]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 47, 42, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "mac_acc_2");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[7752]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 47, 53, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "mac_acc_3");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7816]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 48, 6, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "v0");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7818]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 48, 10, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "v1");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7820]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 48, 14, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "v2");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7822]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 48, 18, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "v3");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7824]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/fc/fc_layer.v", 65, 19, ".mnist_cnn_top.u_fc", "v_toggle/fc_layer", "act_mux");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7840]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 7, 24, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "clk");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7842]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 8, 24, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "rst");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7844]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 9, 24, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "en");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7846]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 10, 24, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "clear");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7848]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 11, 24, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "valid_in_0");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7850]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 12, 24, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "valid_in_1");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7850]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 13, 24, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "valid_in_2");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7850]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 14, 24, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "valid_in_3");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7852]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 15, 31, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "weight_0");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7868]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 16, 31, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "weight_1");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7868]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 17, 31, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "weight_2");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7868]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 18, 31, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "weight_3");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7884]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 19, 31, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "act_0");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7868]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 20, 31, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "act_1");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7868]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 21, 31, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "act_2");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7868]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 22, 31, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "act_3");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[7900]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 23, 31, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "bias_0");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[7964]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 24, 31, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "bias_1");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[7964]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 25, 31, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "bias_2");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[7964]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 26, 31, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "bias_3");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[8028]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 27, 31, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "acc_0");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[8092]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 28, 31, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "acc_1");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[8156]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 29, 31, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "acc_2");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[8220]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 30, 31, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "acc_3");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8284]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 31, 24, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "valid_0");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8286]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 32, 24, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "valid_1");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8288]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 33, 24, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "valid_2");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8290]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_array.v", 34, 24, ".mnist_cnn_top.u_fc.u_mac_array", "v_toggle/mac_array", "valid_3");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8292]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 3, 24, ".mnist_cnn_top.u_fc.u_mac_array.u0", "v_toggle/mac_unit", "clk");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8294]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 4, 24, ".mnist_cnn_top.u_fc.u_mac_array.u0", "v_toggle/mac_unit", "rst");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8296]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 5, 24, ".mnist_cnn_top.u_fc.u_mac_array.u0", "v_toggle/mac_unit", "en");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8298]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 6, 24, ".mnist_cnn_top.u_fc.u_mac_array.u0", "v_toggle/mac_unit", "clear");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8300]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 7, 24, ".mnist_cnn_top.u_fc.u_mac_array.u0", "v_toggle/mac_unit", "valid_in");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[8302]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 8, 31, ".mnist_cnn_top.u_fc.u_mac_array.u0", "v_toggle/mac_unit", "weight");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[8318]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 9, 31, ".mnist_cnn_top.u_fc.u_mac_array.u0", "v_toggle/mac_unit", "activation");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[8334]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 10, 31, ".mnist_cnn_top.u_fc.u_mac_array.u0", "v_toggle/mac_unit", "bias");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[8398]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 11, 31, ".mnist_cnn_top.u_fc.u_mac_array.u0", "v_toggle/mac_unit", "accumulator");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8462]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 12, 24, ".mnist_cnn_top.u_fc.u_mac_array.u0", "v_toggle/mac_unit", "valid_out");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[8464]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 14, 19, ".mnist_cnn_top.u_fc.u_mac_array.u0", "v_toggle/mac_unit", "s1_weight");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[8480]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 15, 19, ".mnist_cnn_top.u_fc.u_mac_array.u0", "v_toggle/mac_unit", "s1_act");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8496]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 16, 19, ".mnist_cnn_top.u_fc.u_mac_array.u0", "v_toggle/mac_unit", "s1_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8498]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 17, 19, ".mnist_cnn_top.u_fc.u_mac_array.u0", "v_toggle/mac_unit", "s1_clear");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[8500]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 18, 19, ".mnist_cnn_top.u_fc.u_mac_array.u0", "v_toggle/mac_unit", "s1_bias");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[8564]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 19, 19, ".mnist_cnn_top.u_fc.u_mac_array.u0", "v_toggle/mac_unit", "s2_product");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8596]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 20, 19, ".mnist_cnn_top.u_fc.u_mac_array.u0", "v_toggle/mac_unit", "s2_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8598]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 21, 19, ".mnist_cnn_top.u_fc.u_mac_array.u0", "v_toggle/mac_unit", "s2_clear");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[8600]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 22, 19, ".mnist_cnn_top.u_fc.u_mac_array.u0", "v_toggle/mac_unit", "s2_bias");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[8664]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 23, 19, ".mnist_cnn_top.u_fc.u_mac_array.u0", "v_toggle/mac_unit", "s3_acc");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8728]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 24, 19, ".mnist_cnn_top.u_fc.u_mac_array.u0", "v_toggle/mac_unit", "s3_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8730]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 3, 24, ".mnist_cnn_top.u_fc.u_mac_array.u1", "v_toggle/mac_unit", "clk");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8732]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 4, 24, ".mnist_cnn_top.u_fc.u_mac_array.u1", "v_toggle/mac_unit", "rst");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8734]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 5, 24, ".mnist_cnn_top.u_fc.u_mac_array.u1", "v_toggle/mac_unit", "en");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8736]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 6, 24, ".mnist_cnn_top.u_fc.u_mac_array.u1", "v_toggle/mac_unit", "clear");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7850]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 7, 24, ".mnist_cnn_top.u_fc.u_mac_array.u1", "v_toggle/mac_unit", "valid_in");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7868]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 8, 31, ".mnist_cnn_top.u_fc.u_mac_array.u1", "v_toggle/mac_unit", "weight");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7868]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 9, 31, ".mnist_cnn_top.u_fc.u_mac_array.u1", "v_toggle/mac_unit", "activation");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[7964]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 10, 31, ".mnist_cnn_top.u_fc.u_mac_array.u1", "v_toggle/mac_unit", "bias");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[8738]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 11, 31, ".mnist_cnn_top.u_fc.u_mac_array.u1", "v_toggle/mac_unit", "accumulator");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8802]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 12, 24, ".mnist_cnn_top.u_fc.u_mac_array.u1", "v_toggle/mac_unit", "valid_out");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[8804]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 14, 19, ".mnist_cnn_top.u_fc.u_mac_array.u1", "v_toggle/mac_unit", "s1_weight");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[8820]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 15, 19, ".mnist_cnn_top.u_fc.u_mac_array.u1", "v_toggle/mac_unit", "s1_act");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8836]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 16, 19, ".mnist_cnn_top.u_fc.u_mac_array.u1", "v_toggle/mac_unit", "s1_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8838]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 17, 19, ".mnist_cnn_top.u_fc.u_mac_array.u1", "v_toggle/mac_unit", "s1_clear");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[8840]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 18, 19, ".mnist_cnn_top.u_fc.u_mac_array.u1", "v_toggle/mac_unit", "s1_bias");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[8904]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 19, 19, ".mnist_cnn_top.u_fc.u_mac_array.u1", "v_toggle/mac_unit", "s2_product");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8936]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 20, 19, ".mnist_cnn_top.u_fc.u_mac_array.u1", "v_toggle/mac_unit", "s2_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[8938]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 21, 19, ".mnist_cnn_top.u_fc.u_mac_array.u1", "v_toggle/mac_unit", "s2_clear");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[8940]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 22, 19, ".mnist_cnn_top.u_fc.u_mac_array.u1", "v_toggle/mac_unit", "s2_bias");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[9004]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 23, 19, ".mnist_cnn_top.u_fc.u_mac_array.u1", "v_toggle/mac_unit", "s3_acc");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[9068]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 24, 19, ".mnist_cnn_top.u_fc.u_mac_array.u1", "v_toggle/mac_unit", "s3_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[9070]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 3, 24, ".mnist_cnn_top.u_fc.u_mac_array.u2", "v_toggle/mac_unit", "clk");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[9072]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 4, 24, ".mnist_cnn_top.u_fc.u_mac_array.u2", "v_toggle/mac_unit", "rst");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[9074]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 5, 24, ".mnist_cnn_top.u_fc.u_mac_array.u2", "v_toggle/mac_unit", "en");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[9076]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 6, 24, ".mnist_cnn_top.u_fc.u_mac_array.u2", "v_toggle/mac_unit", "clear");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7850]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 7, 24, ".mnist_cnn_top.u_fc.u_mac_array.u2", "v_toggle/mac_unit", "valid_in");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7868]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 8, 31, ".mnist_cnn_top.u_fc.u_mac_array.u2", "v_toggle/mac_unit", "weight");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7868]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 9, 31, ".mnist_cnn_top.u_fc.u_mac_array.u2", "v_toggle/mac_unit", "activation");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[7964]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 10, 31, ".mnist_cnn_top.u_fc.u_mac_array.u2", "v_toggle/mac_unit", "bias");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[9078]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 11, 31, ".mnist_cnn_top.u_fc.u_mac_array.u2", "v_toggle/mac_unit", "accumulator");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[9142]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 12, 24, ".mnist_cnn_top.u_fc.u_mac_array.u2", "v_toggle/mac_unit", "valid_out");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[9144]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 14, 19, ".mnist_cnn_top.u_fc.u_mac_array.u2", "v_toggle/mac_unit", "s1_weight");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[9160]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 15, 19, ".mnist_cnn_top.u_fc.u_mac_array.u2", "v_toggle/mac_unit", "s1_act");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[9176]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 16, 19, ".mnist_cnn_top.u_fc.u_mac_array.u2", "v_toggle/mac_unit", "s1_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[9178]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 17, 19, ".mnist_cnn_top.u_fc.u_mac_array.u2", "v_toggle/mac_unit", "s1_clear");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[9180]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 18, 19, ".mnist_cnn_top.u_fc.u_mac_array.u2", "v_toggle/mac_unit", "s1_bias");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[9244]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 19, 19, ".mnist_cnn_top.u_fc.u_mac_array.u2", "v_toggle/mac_unit", "s2_product");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[9276]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 20, 19, ".mnist_cnn_top.u_fc.u_mac_array.u2", "v_toggle/mac_unit", "s2_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[9278]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 21, 19, ".mnist_cnn_top.u_fc.u_mac_array.u2", "v_toggle/mac_unit", "s2_clear");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[9280]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 22, 19, ".mnist_cnn_top.u_fc.u_mac_array.u2", "v_toggle/mac_unit", "s2_bias");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[9344]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 23, 19, ".mnist_cnn_top.u_fc.u_mac_array.u2", "v_toggle/mac_unit", "s3_acc");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[9408]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 24, 19, ".mnist_cnn_top.u_fc.u_mac_array.u2", "v_toggle/mac_unit", "s3_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[9410]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 3, 24, ".mnist_cnn_top.u_fc.u_mac_array.u3", "v_toggle/mac_unit", "clk");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[9412]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 4, 24, ".mnist_cnn_top.u_fc.u_mac_array.u3", "v_toggle/mac_unit", "rst");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[9414]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 5, 24, ".mnist_cnn_top.u_fc.u_mac_array.u3", "v_toggle/mac_unit", "en");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[9416]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 6, 24, ".mnist_cnn_top.u_fc.u_mac_array.u3", "v_toggle/mac_unit", "clear");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[7850]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 7, 24, ".mnist_cnn_top.u_fc.u_mac_array.u3", "v_toggle/mac_unit", "valid_in");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7868]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 8, 31, ".mnist_cnn_top.u_fc.u_mac_array.u3", "v_toggle/mac_unit", "weight");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[7868]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 9, 31, ".mnist_cnn_top.u_fc.u_mac_array.u3", "v_toggle/mac_unit", "activation");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[7964]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 10, 31, ".mnist_cnn_top.u_fc.u_mac_array.u3", "v_toggle/mac_unit", "bias");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[9418]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 11, 31, ".mnist_cnn_top.u_fc.u_mac_array.u3", "v_toggle/mac_unit", "accumulator");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[9482]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 12, 24, ".mnist_cnn_top.u_fc.u_mac_array.u3", "v_toggle/mac_unit", "valid_out");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[9484]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 14, 19, ".mnist_cnn_top.u_fc.u_mac_array.u3", "v_toggle/mac_unit", "s1_weight");
    vlSelf->__vlCoverToggleInsert(0, 7, 1, &(vlSymsp->__Vcoverage[9500]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 15, 19, ".mnist_cnn_top.u_fc.u_mac_array.u3", "v_toggle/mac_unit", "s1_act");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[9516]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 16, 19, ".mnist_cnn_top.u_fc.u_mac_array.u3", "v_toggle/mac_unit", "s1_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[9518]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 17, 19, ".mnist_cnn_top.u_fc.u_mac_array.u3", "v_toggle/mac_unit", "s1_clear");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[9520]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 18, 19, ".mnist_cnn_top.u_fc.u_mac_array.u3", "v_toggle/mac_unit", "s1_bias");
    vlSelf->__vlCoverToggleInsert(0, 15, 1, &(vlSymsp->__Vcoverage[9584]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 19, 19, ".mnist_cnn_top.u_fc.u_mac_array.u3", "v_toggle/mac_unit", "s2_product");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[9616]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 20, 19, ".mnist_cnn_top.u_fc.u_mac_array.u3", "v_toggle/mac_unit", "s2_valid");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[9618]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 21, 19, ".mnist_cnn_top.u_fc.u_mac_array.u3", "v_toggle/mac_unit", "s2_clear");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[9620]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 22, 19, ".mnist_cnn_top.u_fc.u_mac_array.u3", "v_toggle/mac_unit", "s2_bias");
    vlSelf->__vlCoverToggleInsert(0, 31, 1, &(vlSymsp->__Vcoverage[9684]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 23, 19, ".mnist_cnn_top.u_fc.u_mac_array.u3", "v_toggle/mac_unit", "s3_acc");
    vlSelf->__vlCoverToggleInsert(0, 0, 0, &(vlSymsp->__Vcoverage[9748]), first, "/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/mac/mac_unit.v", 24, 19, ".mnist_cnn_top.u_fc.u_mac_array.u3", "v_toggle/mac_unit", "s3_valid");
}
