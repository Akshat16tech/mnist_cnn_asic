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
    VL_IN8(en,0,0);
    VL_IN8(clear,0,0);
    VL_IN8(valid_in,0,0);
    VL_IN8(weight,7,0);
    VL_IN8(activation,7,0);
    VL_OUT8(valid_out,0,0);
    CData/*0:0*/ mac_unit__DOT__clk;
    CData/*0:0*/ mac_unit__DOT__rst;
    CData/*0:0*/ mac_unit__DOT__en;
    CData/*0:0*/ mac_unit__DOT__clear;
    CData/*0:0*/ mac_unit__DOT__valid_in;
    CData/*7:0*/ mac_unit__DOT__weight;
    CData/*7:0*/ mac_unit__DOT__activation;
    CData/*0:0*/ mac_unit__DOT__valid_out;
    CData/*7:0*/ mac_unit__DOT__s1_weight;
    CData/*7:0*/ mac_unit__DOT__s1_act;
    CData/*0:0*/ mac_unit__DOT__s1_valid;
    CData/*0:0*/ mac_unit__DOT__s1_clear;
    CData/*0:0*/ mac_unit__DOT__s2_valid;
    CData/*0:0*/ mac_unit__DOT__s2_clear;
    CData/*0:0*/ mac_unit__DOT__s3_valid;
    CData/*0:0*/ __VstlFirstIteration;
    CData/*0:0*/ __VstlPhaseResult;
    CData/*0:0*/ __VicoFirstIteration;
    CData/*0:0*/ __VicoPhaseResult;
    CData/*0:0*/ __Vtrigprevexpr___TOP__mac_unit__DOT__clk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__mac_unit__DOT__rst__0;
    CData/*0:0*/ __VactPhaseResult;
    CData/*0:0*/ __VnbaPhaseResult;
    SData/*15:0*/ mac_unit__DOT__s2_product;
    VL_IN(bias,31,0);
    VL_OUT(accumulator,31,0);
    IData/*31:0*/ mac_unit__DOT__bias;
    IData/*31:0*/ mac_unit__DOT__accumulator;
    IData/*31:0*/ mac_unit__DOT__s1_bias;
    IData/*31:0*/ mac_unit__DOT__s2_bias;
    IData/*31:0*/ mac_unit__DOT__s3_acc;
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
