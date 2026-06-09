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
    vlSelf->fc_layer__DOT__requant_relu__Vstatic__scaled = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 17663255735603464131ull);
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

VL_ATTR_COLD void Vtop___024root___eval_static__TOP(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_static__TOP\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->fc_layer__DOT__requant_relu__Vstatic__scaled = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 17663255735603464131ull);
}

VL_ATTR_COLD void Vtop___024root___eval_initial(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_initial\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_in_1 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_in_2 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_in_3 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__weight_1 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__weight_2 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__weight_3 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__act_1 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__act_2 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__act_3 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__bias_1 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__bias_2 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__bias_3 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__valid_in = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__weight = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__activation = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__bias = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__valid_in = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__weight = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__activation = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__bias = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__valid_in = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__weight = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__activation = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__bias = 0U;
}

VL_ATTR_COLD void Vtop___024root___eval_initial__TOP(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_initial__TOP\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_in_1 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_in_2 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__valid_in_3 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__weight_1 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__weight_2 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__weight_3 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__act_1 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__act_2 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__act_3 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__bias_1 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__bias_2 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__bias_3 = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__valid_in = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__weight = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__activation = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u1__DOT__bias = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__valid_in = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__weight = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__activation = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u2__DOT__bias = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__valid_in = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__weight = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__activation = 0U;
    vlSelfRef.fc_layer__DOT__u_mac_array__DOT__u3__DOT__bias = 0U;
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
            VL_FATAL_MT("/home/ak_4682/mnist_cnn_asic/rtl/fc/fc_layer.v", 8, "", "DIDNOTCONVERGE: Settle region did not converge after '--converge-limit' of 10000 tries");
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

void Vtop___024root___ico_sequent__TOP__0(Vtop___024root* vlSelf);

VL_ATTR_COLD void Vtop___024root___eval_stl(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_stl\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VstlTriggered[0U])) {
        Vtop___024root___ico_sequent__TOP__0(vlSelf);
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
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(posedge fc_layer.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @(posedge fc_layer.u_mac_array.u0.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 2 is active: @(posedge fc_layer.u_mac_array.u0.rst)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 3U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 3 is active: @(posedge fc_layer.u_mac_array.u1.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 4U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 4 is active: @(posedge fc_layer.u_mac_array.u1.rst)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 5U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 5 is active: @(posedge fc_layer.u_mac_array.u2.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 6U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 6 is active: @(posedge fc_layer.u_mac_array.u2.rst)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 7U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 7 is active: @(posedge fc_layer.u_mac_array.u3.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 8U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 8 is active: @(posedge fc_layer.u_mac_array.u3.rst)\n");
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
    vlSelf->start = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9867861323841650631ull);
    vlSelf->input_len = VL_SCOPED_RAND_RESET_I(11, __VscopeHash, 3252704119958080131ull);
    vlSelf->neuron_base_addr = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 15266271883723225523ull);
    vlSelf->act_in_0 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 15151129422487565481ull);
    vlSelf->act_in_1 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 581529548120152949ull);
    vlSelf->act_in_2 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 13408853774888553359ull);
    vlSelf->act_in_3 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 16468757497921104615ull);
    vlSelf->rom_addr = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 5436879527849441316ull);
    vlSelf->rom_data = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 13914442448858418783ull);
    vlSelf->out_relu = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 4975802005213985241ull);
    vlSelf->out_acc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 17990732753292314583ull);
    vlSelf->bias_in = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 13525725657989020303ull);
    vlSelf->requant_shift = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 3893347437060150902ull);
    vlSelf->out_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2886291494070200219ull);
    vlSelf->done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10296494685231209730ull);
    vlSelf->fc_layer__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 652752407696566441ull);
    vlSelf->fc_layer__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6507785007875743061ull);
    vlSelf->fc_layer__DOT__start = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11072548086349467580ull);
    vlSelf->fc_layer__DOT__input_len = VL_SCOPED_RAND_RESET_I(11, __VscopeHash, 2333858940315372074ull);
    vlSelf->fc_layer__DOT__neuron_base_addr = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 10450574757150642511ull);
    vlSelf->fc_layer__DOT__act_in_0 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 6051466487824560614ull);
    vlSelf->fc_layer__DOT__act_in_1 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 17570073201011620606ull);
    vlSelf->fc_layer__DOT__act_in_2 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 13118203578723020353ull);
    vlSelf->fc_layer__DOT__act_in_3 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 16895366143204787628ull);
    vlSelf->fc_layer__DOT__rom_addr = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 11242921435716787922ull);
    vlSelf->fc_layer__DOT__rom_data = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 17460448381828977211ull);
    vlSelf->fc_layer__DOT__out_relu = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 10834335015532453820ull);
    vlSelf->fc_layer__DOT__out_acc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4262747014591747552ull);
    vlSelf->fc_layer__DOT__bias_in = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4575575685350483368ull);
    vlSelf->fc_layer__DOT__requant_shift = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 12954623898120662158ull);
    vlSelf->fc_layer__DOT__out_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16035301225136574026ull);
    vlSelf->fc_layer__DOT__done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10887577807820059655ull);
    vlSelf->fc_layer__DOT__mac_cnt = VL_SCOPED_RAND_RESET_I(11, __VscopeHash, 7941638488697184716ull);
    vlSelf->fc_layer__DOT__flush_cnt = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 15492735575705476974ull);
    vlSelf->fc_layer__DOT__clear_cnt = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 15831441650991844568ull);
    vlSelf->fc_layer__DOT__w_r = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 7271435690481167943ull);
    vlSelf->fc_layer__DOT__a_r = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 16131940602609219405ull);
    vlSelf->fc_layer__DOT__state = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 6949210056571964004ull);
    vlSelf->fc_layer__DOT__mac_en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14410756212227049394ull);
    vlSelf->fc_layer__DOT__mac_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 18246579607803110295ull);
    vlSelf->fc_layer__DOT__mac_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3974029889046962938ull);
    vlSelf->fc_layer__DOT__mac_acc_0 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 15706878227701872981ull);
    vlSelf->fc_layer__DOT__mac_acc_1 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 1209634887545260110ull);
    vlSelf->fc_layer__DOT__mac_acc_2 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 16182102940700688143ull);
    vlSelf->fc_layer__DOT__mac_acc_3 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 153385484408087975ull);
    vlSelf->fc_layer__DOT__v0 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13116002792269489761ull);
    vlSelf->fc_layer__DOT__v1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 566285066549972135ull);
    vlSelf->fc_layer__DOT__v2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 18026666946927402726ull);
    vlSelf->fc_layer__DOT__v3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9640583014369207402ull);
    vlSelf->fc_layer__DOT__act_mux = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 14427045593719409726ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11765594893303951220ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8521699635556533862ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3619833311847475216ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16437527440715522496ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__valid_in_0 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12254754708942998472ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__valid_in_1 = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__valid_in_2 = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__valid_in_3 = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__weight_0 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 4190454906856102208ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__weight_1 = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__weight_2 = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__weight_3 = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__act_0 = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 7096475812967847324ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__act_1 = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__act_2 = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__act_3 = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__bias_0 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4462751179994931101ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__bias_1 = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__bias_2 = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__bias_3 = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__acc_0 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 11024968789526727710ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__acc_1 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 8180499980162393730ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__acc_2 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 13234736124504981722ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__acc_3 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 1812266005134797021ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__valid_0 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12635880933917092438ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__valid_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16210987253239700232ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__valid_2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10758679103785661164ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__valid_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12437430510218805239ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u0__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12202568388315828897ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u0__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2343648621042402456ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u0__DOT__en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 453216155665619856ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u0__DOT__clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4226366538482065397ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u0__DOT__valid_in = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8262752362129441393ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u0__DOT__weight = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 12836046998793240494ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u0__DOT__activation = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 3124473275035647063ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u0__DOT__bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 13939582372072073790ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u0__DOT__accumulator = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4757632100770832416ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u0__DOT__valid_out = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3481931586875052190ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_weight = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 942695323762561035ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_act = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 352541800201666219ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2605593231506115164ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13551780347459284676ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 12050109565836985472ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_product = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 15015255728599908603ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 375812859876329979ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15842683278774147087ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 8862126646991960917ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_acc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 15755486912565880575ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6604119225246333219ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u1__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16561181513544461915ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u1__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5437315959746734019ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u1__DOT__en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16798855021824331430ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u1__DOT__clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11218690098942192254ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u1__DOT__valid_in = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u1__DOT__weight = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u1__DOT__activation = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u1__DOT__bias = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u1__DOT__accumulator = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4895689632722192440ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u1__DOT__valid_out = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11847391886283696525ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_weight = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 16963600297730470255ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_act = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 17097522196218280615ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17708431563540722372ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7984681369023415132ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4681675979112130810ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_product = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 10437268407995499677ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14277106999478978710ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11538374261568289450ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 9561737613432523618ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_acc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 12523788653837420512ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16636232743910446296ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u2__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17821930361235552920ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u2__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4956439139821022757ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u2__DOT__en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 418668135123180294ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u2__DOT__clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11852511725644425517ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u2__DOT__valid_in = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u2__DOT__weight = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u2__DOT__activation = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u2__DOT__bias = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u2__DOT__accumulator = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 9628826232620892502ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u2__DOT__valid_out = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16295027325353953961ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_weight = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 3867948588698818256ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_act = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 1462078629811459389ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3761142188722690138ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 50690845666171050ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 1993847497908135062ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_product = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 1552205897408169406ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4197437819447034262ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15188688912387954530ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 17887263863269189220ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_acc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 894018828857986431ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9847778379917392786ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u3__DOT__clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9577453015644391301ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u3__DOT__rst = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4389045782709444664ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u3__DOT__en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12530536948959497061ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u3__DOT__clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1477751392037070730ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u3__DOT__valid_in = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u3__DOT__weight = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u3__DOT__activation = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u3__DOT__bias = 0U;
    ;
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u3__DOT__accumulator = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10891747902834274368ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u3__DOT__valid_out = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10136727919370602278ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_weight = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 7453812755926379758ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_act = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 14028559173397885096ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16009427215563662233ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9259674173788956699ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 5358886723298505573ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_product = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 11188807980625737042ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11602276545029123844ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_clear = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12753562061979970741ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_bias = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 13210975292017165034ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_acc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 9778720500147686315ull);
    vlSelf->fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11578558040820415187ull);
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VstlTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VicoTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VactTriggered[__Vi0] = 0;
    }
    vlSelf->__Vtrigprevexpr___TOP__fc_layer__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u0__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u0__DOT__rst__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u1__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u1__DOT__rst__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u2__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u2__DOT__rst__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u3__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u3__DOT__rst__0 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
}
