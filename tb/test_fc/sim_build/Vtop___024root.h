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
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        VL_IN8(clk,0,0);
        VL_IN8(rst,0,0);
        VL_IN8(start,0,0);
        VL_IN8(act_in_0,7,0);
        VL_IN8(act_in_1,7,0);
        VL_IN8(act_in_2,7,0);
        VL_IN8(act_in_3,7,0);
        VL_IN8(rom_data,7,0);
        VL_OUT8(out_relu,7,0);
        VL_IN8(requant_shift,1,0);
        VL_OUT8(out_valid,0,0);
        VL_OUT8(done,0,0);
        CData/*0:0*/ fc_layer__DOT__clk;
        CData/*0:0*/ fc_layer__DOT__rst;
        CData/*0:0*/ fc_layer__DOT__start;
        CData/*7:0*/ fc_layer__DOT__act_in_0;
        CData/*7:0*/ fc_layer__DOT__act_in_1;
        CData/*7:0*/ fc_layer__DOT__act_in_2;
        CData/*7:0*/ fc_layer__DOT__act_in_3;
        CData/*7:0*/ fc_layer__DOT__rom_data;
        CData/*7:0*/ fc_layer__DOT__out_relu;
        CData/*1:0*/ fc_layer__DOT__requant_shift;
        CData/*0:0*/ fc_layer__DOT__out_valid;
        CData/*0:0*/ fc_layer__DOT__done;
        CData/*2:0*/ fc_layer__DOT__flush_cnt;
        CData/*1:0*/ fc_layer__DOT__clear_cnt;
        CData/*7:0*/ fc_layer__DOT__w_r;
        CData/*7:0*/ fc_layer__DOT__a_r;
        CData/*2:0*/ fc_layer__DOT__state;
        CData/*0:0*/ fc_layer__DOT__mac_en;
        CData/*0:0*/ fc_layer__DOT__mac_clear;
        CData/*0:0*/ fc_layer__DOT__mac_valid;
        CData/*0:0*/ fc_layer__DOT__v0;
        CData/*0:0*/ fc_layer__DOT__v1;
        CData/*0:0*/ fc_layer__DOT__v2;
        CData/*0:0*/ fc_layer__DOT__v3;
        CData/*7:0*/ fc_layer__DOT__act_mux;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__clk;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__rst;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__en;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__clear;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__valid_in_0;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__valid_in_1;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__valid_in_2;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__valid_in_3;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__weight_0;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__weight_1;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__weight_2;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__weight_3;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__act_0;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__act_1;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__act_2;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__act_3;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__valid_0;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__valid_1;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__valid_2;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__valid_3;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u0__DOT__clk;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u0__DOT__rst;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u0__DOT__en;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u0__DOT__clear;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u0__DOT__valid_in;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__u0__DOT__weight;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__u0__DOT__activation;
    };
    struct {
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u0__DOT__valid_out;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_weight;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_act;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_valid;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_clear;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_valid;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_clear;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_valid;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u1__DOT__clk;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u1__DOT__rst;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u1__DOT__en;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u1__DOT__clear;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u1__DOT__valid_in;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__u1__DOT__weight;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__u1__DOT__activation;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u1__DOT__valid_out;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_weight;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_act;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_valid;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_clear;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_valid;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_clear;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_valid;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u2__DOT__clk;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u2__DOT__rst;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u2__DOT__en;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u2__DOT__clear;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u2__DOT__valid_in;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__u2__DOT__weight;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__u2__DOT__activation;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u2__DOT__valid_out;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_weight;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_act;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_valid;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_clear;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_valid;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_clear;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_valid;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u3__DOT__clk;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u3__DOT__rst;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u3__DOT__en;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u3__DOT__clear;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u3__DOT__valid_in;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__u3__DOT__weight;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__u3__DOT__activation;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u3__DOT__valid_out;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_weight;
        CData/*7:0*/ fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_act;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_valid;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_clear;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_valid;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_clear;
        CData/*0:0*/ fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_valid;
        CData/*0:0*/ __VstlFirstIteration;
        CData/*0:0*/ __VstlPhaseResult;
        CData/*0:0*/ __VicoFirstIteration;
        CData/*0:0*/ __VicoPhaseResult;
        CData/*0:0*/ __Vtrigprevexpr___TOP__fc_layer__DOT__clk__0;
        CData/*0:0*/ __Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u0__DOT__clk__0;
        CData/*0:0*/ __Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u0__DOT__rst__0;
        CData/*0:0*/ __Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u1__DOT__clk__0;
        CData/*0:0*/ __Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u1__DOT__rst__0;
        CData/*0:0*/ __Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u2__DOT__clk__0;
        CData/*0:0*/ __Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u2__DOT__rst__0;
    };
    struct {
        CData/*0:0*/ __Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u3__DOT__clk__0;
        CData/*0:0*/ __Vtrigprevexpr___TOP__fc_layer__DOT__u_mac_array__DOT__u3__DOT__rst__0;
        CData/*0:0*/ __VactPhaseResult;
        CData/*0:0*/ __VnbaPhaseResult;
        VL_IN16(input_len,10,0);
        VL_IN16(neuron_base_addr,15,0);
        VL_OUT16(rom_addr,15,0);
        SData/*10:0*/ fc_layer__DOT__input_len;
        SData/*15:0*/ fc_layer__DOT__neuron_base_addr;
        SData/*15:0*/ fc_layer__DOT__rom_addr;
        SData/*10:0*/ fc_layer__DOT__mac_cnt;
        SData/*15:0*/ fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_product;
        SData/*15:0*/ fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_product;
        SData/*15:0*/ fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_product;
        SData/*15:0*/ fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_product;
        VL_OUT(out_acc,31,0);
        VL_IN(bias_in,31,0);
        IData/*31:0*/ fc_layer__DOT__out_acc;
        IData/*31:0*/ fc_layer__DOT__bias_in;
        IData/*31:0*/ fc_layer__DOT__mac_acc_0;
        IData/*31:0*/ fc_layer__DOT__mac_acc_1;
        IData/*31:0*/ fc_layer__DOT__mac_acc_2;
        IData/*31:0*/ fc_layer__DOT__mac_acc_3;
        IData/*31:0*/ fc_layer__DOT__requant_relu__Vstatic__scaled;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__bias_0;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__bias_1;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__bias_2;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__bias_3;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__acc_0;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__acc_1;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__acc_2;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__acc_3;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__u0__DOT__bias;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__u0__DOT__accumulator;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_bias;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_bias;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_acc;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__u1__DOT__bias;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__u1__DOT__accumulator;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_bias;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_bias;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_acc;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__u2__DOT__bias;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__u2__DOT__accumulator;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_bias;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_bias;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_acc;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__u3__DOT__bias;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__u3__DOT__accumulator;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_bias;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_bias;
        IData/*31:0*/ fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_acc;
        IData/*31:0*/ __VactIterCount;
        VlUnpacked<QData/*63:0*/, 1> __VstlTriggered;
        VlUnpacked<QData/*63:0*/, 1> __VicoTriggered;
        VlUnpacked<QData/*63:0*/, 1> __VactTriggered;
        VlUnpacked<QData/*63:0*/, 1> __VnbaTriggered;
    };

    // INTERNAL VARIABLES
    Vtop__Syms* vlSymsp;
    const char* vlNamep;

    // PARAMETERS
    static constexpr CData/*2:0*/ fc_layer__DOT__IDLE = 0U;
    static constexpr CData/*2:0*/ fc_layer__DOT__PRELOAD = 1U;
    static constexpr CData/*2:0*/ fc_layer__DOT__RUN = 2U;
    static constexpr CData/*2:0*/ fc_layer__DOT__LASTMAC = 3U;
    static constexpr CData/*2:0*/ fc_layer__DOT__FLUSH = 4U;
    static constexpr CData/*2:0*/ fc_layer__DOT__DONE_S = 5U;
    static constexpr CData/*2:0*/ fc_layer__DOT__CLEAR = 6U;

    // CONSTRUCTORS
    Vtop___024root(Vtop__Syms* symsp, const char* namep);
    ~Vtop___024root();
    VL_UNCOPYABLE(Vtop___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
