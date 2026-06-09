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
    vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__clk 
        = vlSelfRef.mnist_cnn_top__DOT__clk;
    vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__clk 
        = vlSelfRef.mnist_cnn_top__DOT__clk;
    vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__clk 
        = vlSelfRef.mnist_cnn_top__DOT__clk;
    vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__clk 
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
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__clk) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT____Vtogcov__clk))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 2844, vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__clk, vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT____Vtogcov__clk);
        vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT____Vtogcov__clk 
            = vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__clk;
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
                                                    ((((((((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__rst) 
                                                           & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__rst__0))) 
                                                          << 3U) 
                                                         | (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clk) 
                                                             & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clk__0))) 
                                                            << 2U)) 
                                                        | ((((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__rst) 
                                                             & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__rst__0))) 
                                                            << 1U) 
                                                           | ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clk) 
                                                              & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clk__0))))) 
                                                       << 0x00000014U) 
                                                      | ((((((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__rst) 
                                                             & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__rst__0))) 
                                                            << 3U) 
                                                           | (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clk) 
                                                               & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clk__0))) 
                                                              << 2U)) 
                                                          | ((((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__rst) 
                                                               & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__rst__0))) 
                                                              << 1U) 
                                                             | ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clk) 
                                                                & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clk__0))))) 
                                                         << 0x00000010U)) 
                                                     | ((((((((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__clk) 
                                                              & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fc__DOT__clk__0))) 
                                                             << 3U) 
                                                            | (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__rst) 
                                                                & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__rst__0))) 
                                                               << 2U)) 
                                                           | ((((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__clk) 
                                                                & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__clk__0))) 
                                                               << 1U) 
                                                              | ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__rst) 
                                                                 & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__rst__0))))) 
                                                          << 0x0000000cU) 
                                                         | ((((((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__clk) 
                                                                & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__clk__0))) 
                                                               << 3U) 
                                                              | (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__rst) 
                                                                  & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__rst__0))) 
                                                                 << 2U)) 
                                                             | ((((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__clk) 
                                                                  & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__clk__0))) 
                                                                 << 1U) 
                                                                | ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__rst) 
                                                                   & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__rst__0))))) 
                                                            << 8U)) 
                                                        | (((((((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__clk) 
                                                                & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__clk__0))) 
                                                               << 3U) 
                                                              | (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__clk) 
                                                                  & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_conv__DOT__clk__0))) 
                                                                 << 2U)) 
                                                             | ((((IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__clk) 
                                                                  & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_feat_buf__DOT__clk__0))) 
                                                                 << 1U) 
                                                                | ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__clk) 
                                                                   & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_img_buf__DOT__clk__0))))) 
                                                            << 4U) 
                                                           | (((((IData)(vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__clk) 
                                                                 & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_bias_rom__DOT__clk__0))) 
                                                                << 3U) 
                                                               | (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__clk) 
                                                                   & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_fsm__DOT__clk__0))) 
                                                                  << 2U)) 
                                                              | ((((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__clk) 
                                                                   & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__u_axi__DOT__clk__0))) 
                                                                  << 1U) 
                                                                 | ((IData)(vlSelfRef.mnist_cnn_top__DOT__clk) 
                                                                    & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mnist_cnn_top__DOT__clk__0))))))))));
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
    CData/*7:0*/ __VdlyVal__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0;
    __VdlyVal__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0 = 0;
    SData/*9:0*/ __VdlyDim0__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0;
    __VdlyDim0__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0 = 0;
    CData/*0:0*/ __VdlySet__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0;
    __VdlySet__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0 = 0;
    // Body
    __VdlySet__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0 = 0U;
    if ((1U & (~ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rst)))) {
        if (vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__wr_en) {
            vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vlvbound_h7fcd0403__0 
                = vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__wr_data;
            if ((0x030fU >= (IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__wr_addr))) {
                __VdlyVal__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0 
                    = vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vlvbound_h7fcd0403__0;
                __VdlyDim0__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0 
                    = vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__wr_addr;
                __VdlySet__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0 = 1U;
            }
        }
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_data = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_en) {
        vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_data 
            = ((0x030fU >= (IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_addr))
                ? vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__mem
               [vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_addr]
                : 0U);
    }
    if (__VdlySet__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0) {
        vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__mem[__VdlyDim0__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0] 
            = __VdlyVal__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_data) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__rd_data))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 3040, vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_data, vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__rd_data);
        vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__rd_data 
            = vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_data;
    }
    vlSelfRef.mnist_cnn_top__DOT__img_rd_data_w = vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_data;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__img_rd_data_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_rd_data_w))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1090, vlSelfRef.mnist_cnn_top__DOT__img_rd_data_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_rd_data_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_rd_data_w 
            = vlSelfRef.mnist_cnn_top__DOT__img_rd_data_w;
    }
}

void Vtop___024root___nba_sequent__TOP__1(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__1\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*7:0*/ __VdlyVal__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0;
    __VdlyVal__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0 = 0;
    SData/*12:0*/ __VdlyDim0__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0;
    __VdlyDim0__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0 = 0;
    CData/*0:0*/ __VdlySet__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0;
    __VdlySet__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0 = 0;
    CData/*7:0*/ __VdlyVal__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0;
    __VdlyVal__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0 = 0;
    SData/*12:0*/ __VdlyDim0__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0;
    __VdlyDim0__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0 = 0;
    CData/*0:0*/ __VdlySet__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0;
    __VdlySet__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0 = 0;
    // Body
    __VdlySet__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0 = 0U;
    __VdlySet__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0 = 0U;
    if ((1U & (~ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rst)))) {
        if (vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_en) {
            if (vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_bank_sel) {
                __VdlyVal__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0 
                    = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_data;
                __VdlyDim0__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0 
                    = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_addr;
                __VdlySet__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0 = 1U;
            }
            if ((1U & (~ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_bank_sel)))) {
                __VdlyVal__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0 
                    = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_data;
                __VdlyDim0__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0 
                    = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_addr;
                __VdlySet__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0 = 1U;
            }
        }
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_data = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_en) {
        vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_data 
            = ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_bank_sel)
                ? vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__bank1
               [vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_addr]
                : vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__bank0
               [vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_addr]);
    }
    if (__VdlySet__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0) {
        vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__bank1[__VdlyDim0__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0] 
            = __VdlyVal__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0;
    }
    if (__VdlySet__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0) {
        vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__bank0[__VdlyDim0__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0] 
            = __VdlyVal__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_data) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rd_data))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 3136, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_data, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rd_data);
        vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rd_data 
            = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_data;
    }
}

void Vtop___024root___nba_sequent__TOP__2(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__2\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_awready;
    __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_awready = 0;
    CData/*0:0*/ __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_wready;
    __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_wready = 0;
    CData/*0:0*/ __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_bvalid;
    __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_bvalid = 0;
    CData/*0:0*/ __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_arready;
    __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_arready = 0;
    CData/*0:0*/ __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_rvalid;
    __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_rvalid = 0;
    // Body
    __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_awready 
        = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awready;
    __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_wready 
        = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wready;
    __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_bvalid 
        = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bvalid;
    __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_arready 
        = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_arready;
    __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_rvalid 
        = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rvalid;
    __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_awready 
        = ((1U & (~ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__rst))) 
           && ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awvalid) 
               & (~ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awready))));
    __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_wready 
        = ((1U & (~ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__rst))) 
           && ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wvalid) 
               & (~ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wready))));
    if (vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__rst) {
        __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_bvalid = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bvalid 
            = __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_bvalid;
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bresp = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_en = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_addr = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_data = 0U;
        __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_arready = 0U;
        __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_rvalid = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rdata = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rresp = 0U;
    } else {
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bvalid) 
             & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bready))) {
            __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_bvalid = 0U;
        }
        if (((((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awvalid) 
               & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awready)) 
              & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wvalid)) 
             & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wready))) {
            __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_bvalid = 1U;
            vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bvalid 
                = __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_bvalid;
            vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_en = 0U;
            vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bresp = 0U;
            if ((0U != (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awaddr))) {
                if ((4U != (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awaddr))) {
                    if ((8U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awaddr))) {
                        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_en = 1U;
                        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_data 
                            = (0x000000ffU & vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wdata);
                    }
                }
                if ((4U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awaddr))) {
                    vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_addr 
                        = (0x000003ffU & vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wdata);
                }
            }
        } else {
            vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bvalid 
                = __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_bvalid;
            vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_en = 0U;
        }
        __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_arready 
            = ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_arvalid) 
               & (~ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_arready)));
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_arvalid) 
             & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_arready))) {
            __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_rvalid = 1U;
            vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rresp = 0U;
            vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rdata 
                = ((0U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_araddr))
                    ? 0U : ((4U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_araddr))
                             ? (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__status_busy) 
                                 << 1U) | (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__done_latch))
                             : ((8U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_araddr))
                                 ? (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__result_class)
                                 : 0U)));
        } else if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rvalid) 
                    & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rready))) {
            __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_rvalid = 0U;
            vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rdata = 0U;
        }
    }
    vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_arready 
        = __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_arready;
    vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rvalid 
        = __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_rvalid;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bvalid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_bvalid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1466, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bvalid, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_bvalid);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_bvalid 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bvalid;
    }
    vlSelfRef.mnist_cnn_top__DOT__s_bvalid = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bvalid;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bresp) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_bresp))) {
        VL_COV_TOGGLE_CHG_ST_I(2, vlSymsp->__Vcoverage + 1462, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bresp, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_bresp);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_bresp 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bresp;
    }
    vlSelfRef.mnist_cnn_top__DOT__s_bresp = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_bresp;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__img_wr_en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1568, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_en, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__img_wr_en);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__img_wr_en 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_en;
    }
    vlSelfRef.mnist_cnn_top__DOT__img_wr_en_w = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_en;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_addr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__img_wr_addr))) {
        VL_COV_TOGGLE_CHG_ST_I(10, vlSymsp->__Vcoverage + 1570, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_addr, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__img_wr_addr);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__img_wr_addr 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_addr;
    }
    vlSelfRef.mnist_cnn_top__DOT__img_wr_addr_w = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_addr;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_data) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__img_wr_data))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1590, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_data, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__img_wr_data);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__img_wr_data 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_data;
    }
    vlSelfRef.mnist_cnn_top__DOT__img_wr_data_w = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__img_wr_data;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_arready) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_arready))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1480, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_arready, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_arready);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_arready 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_arready;
    }
    vlSelfRef.mnist_cnn_top__DOT__s_arready = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_arready;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rvalid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rvalid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1550, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rvalid, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rvalid);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rvalid 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rvalid;
    }
    vlSelfRef.mnist_cnn_top__DOT__s_rvalid = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rvalid;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rdata 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rdata)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 1482, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rdata, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rdata);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rdata 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rdata;
    }
    vlSelfRef.mnist_cnn_top__DOT__s_rdata = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rdata;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rresp) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rresp))) {
        VL_COV_TOGGLE_CHG_ST_I(2, vlSymsp->__Vcoverage + 1546, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rresp, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rresp);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_rresp 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rresp;
    }
    vlSelfRef.mnist_cnn_top__DOT__s_rresp = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_rresp;
    if (vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__done_latch = 0U;
    } else {
        if (vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__status_done) {
            vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__done_latch = 1U;
        }
        if (vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__ctrl_start) {
            vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__done_latch = 0U;
        }
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__s_bvalid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_bvalid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 88, vlSelfRef.mnist_cnn_top__DOT__s_bvalid, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_bvalid);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_bvalid 
            = vlSelfRef.mnist_cnn_top__DOT__s_bvalid;
    }
    vlSelfRef.s_bvalid = vlSelfRef.mnist_cnn_top__DOT__s_bvalid;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__s_bresp) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_bresp))) {
        VL_COV_TOGGLE_CHG_ST_I(2, vlSymsp->__Vcoverage + 84, vlSelfRef.mnist_cnn_top__DOT__s_bresp, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_bresp);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_bresp 
            = vlSelfRef.mnist_cnn_top__DOT__s_bresp;
    }
    vlSelfRef.s_bresp = vlSelfRef.mnist_cnn_top__DOT__s_bresp;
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
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__s_arready) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_arready))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 102, vlSelfRef.mnist_cnn_top__DOT__s_arready, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_arready);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_arready 
            = vlSelfRef.mnist_cnn_top__DOT__s_arready;
    }
    vlSelfRef.s_arready = vlSelfRef.mnist_cnn_top__DOT__s_arready;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__s_rvalid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_rvalid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 172, vlSelfRef.mnist_cnn_top__DOT__s_rvalid, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_rvalid);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__s_rvalid 
            = vlSelfRef.mnist_cnn_top__DOT__s_rvalid;
    }
    vlSelfRef.s_rvalid = vlSelfRef.mnist_cnn_top__DOT__s_rvalid;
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
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__done_latch) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__done_latch))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1606, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__done_latch, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__done_latch);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__done_latch 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__done_latch;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__ctrl_start = 0U;
    } else {
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__ctrl_start = 0U;
        if (((((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awvalid) 
               & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awready)) 
              & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wvalid)) 
             & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wready))) {
            if ((0U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awaddr))) {
                vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__ctrl_start 
                    = (1U & vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wdata);
            }
        }
    }
    vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awready 
        = __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_awready;
    vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wready 
        = __Vdly__mnist_cnn_top__DOT__u_axi__DOT__s_wready;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__ctrl_start) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__ctrl_start))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1554, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__ctrl_start, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__ctrl_start);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__ctrl_start 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__ctrl_start;
    }
    vlSelfRef.mnist_cnn_top__DOT__ctrl_start = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__ctrl_start;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awready) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_awready))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1392, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awready, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_awready);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_awready 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awready;
    }
    vlSelfRef.mnist_cnn_top__DOT__s_awready = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_awready;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wready) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_wready))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1460, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wready, vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_wready);
        vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT____Vtogcov__s_wready 
            = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wready;
    }
    vlSelfRef.mnist_cnn_top__DOT__s_wready = vlSelfRef.mnist_cnn_top__DOT__u_axi__DOT__s_wready;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__ctrl_start) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__ctrl_start))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 176, vlSelfRef.mnist_cnn_top__DOT__ctrl_start, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__ctrl_start);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__ctrl_start 
            = vlSelfRef.mnist_cnn_top__DOT__ctrl_start;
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
}

void Vtop___024root___nba_sequent__TOP__3(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__3\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*7:0*/ __Vfunc_mnist_cnn_top__DOT__u_fc__DOT__requant_relu__9__Vfuncout;
    __Vfunc_mnist_cnn_top__DOT__u_fc__DOT__requant_relu__9__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mnist_cnn_top__DOT__u_fc__DOT__requant_relu__9__acc;
    __Vfunc_mnist_cnn_top__DOT__u_fc__DOT__requant_relu__9__acc = 0;
    CData/*1:0*/ __Vfunc_mnist_cnn_top__DOT__u_fc__DOT__requant_relu__9__shift;
    __Vfunc_mnist_cnn_top__DOT__u_fc__DOT__requant_relu__9__shift = 0;
    CData/*2:0*/ __Vdly__mnist_cnn_top__DOT__u_fc__DOT__state;
    __Vdly__mnist_cnn_top__DOT__u_fc__DOT__state = 0;
    SData/*10:0*/ __Vdly__mnist_cnn_top__DOT__u_fc__DOT__mac_cnt;
    __Vdly__mnist_cnn_top__DOT__u_fc__DOT__mac_cnt = 0;
    CData/*2:0*/ __Vdly__mnist_cnn_top__DOT__u_fc__DOT__flush_cnt;
    __Vdly__mnist_cnn_top__DOT__u_fc__DOT__flush_cnt = 0;
    CData/*1:0*/ __Vdly__mnist_cnn_top__DOT__u_fc__DOT__clear_cnt;
    __Vdly__mnist_cnn_top__DOT__u_fc__DOT__clear_cnt = 0;
    // Body
    __Vdly__mnist_cnn_top__DOT__u_fc__DOT__state = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__state;
    __Vdly__mnist_cnn_top__DOT__u_fc__DOT__flush_cnt 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__flush_cnt;
    __Vdly__mnist_cnn_top__DOT__u_fc__DOT__clear_cnt 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__clear_cnt;
    __Vdly__mnist_cnn_top__DOT__u_fc__DOT__mac_cnt 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_cnt;
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rst) {
        __Vdly__mnist_cnn_top__DOT__u_fc__DOT__state = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_en = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_clear = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_valid = 0U;
        __Vdly__mnist_cnn_top__DOT__u_fc__DOT__mac_cnt = 0U;
        __Vdly__mnist_cnn_top__DOT__u_fc__DOT__flush_cnt = 0U;
        __Vdly__mnist_cnn_top__DOT__u_fc__DOT__clear_cnt = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rom_addr = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__w_r = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__a_r = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_acc = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_relu = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_valid = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__done = 0U;
    } else {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_clear = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_valid = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_valid = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__done = 0U;
        if ((4U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__state))) {
            if ((2U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__state))) {
                if ((1U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__state))) {
                    __Vdly__mnist_cnn_top__DOT__u_fc__DOT__state = 0U;
                } else {
                    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_en = 1U;
                    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_clear = 1U;
                    if ((2U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__clear_cnt))) {
                        __Vdly__mnist_cnn_top__DOT__u_fc__DOT__clear_cnt = 0U;
                        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_clear = 0U;
                        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rom_addr 
                            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__neuron_base_addr;
                        __Vdly__mnist_cnn_top__DOT__u_fc__DOT__state = 1U;
                    } else {
                        __Vdly__mnist_cnn_top__DOT__u_fc__DOT__clear_cnt 
                            = (3U & ((IData)(1U) + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__clear_cnt)));
                    }
                }
            } else if ((1U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__state))) {
                vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__done = 1U;
                __Vdly__mnist_cnn_top__DOT__u_fc__DOT__state = 0U;
            } else {
                vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_en = 1U;
                __Vdly__mnist_cnn_top__DOT__u_fc__DOT__flush_cnt 
                    = (7U & ((IData)(1U) + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__flush_cnt)));
                if ((4U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__flush_cnt))) {
                    __Vfunc_mnist_cnn_top__DOT__u_fc__DOT__requant_relu__9__shift 
                        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__requant_shift;
                    __Vfunc_mnist_cnn_top__DOT__u_fc__DOT__requant_relu__9__acc 
                        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_0;
                    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_acc 
                        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_0;
                    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__requant_relu__Vstatic__scaled 
                        = VL_SHIFTRS_III(32,32,2, __Vfunc_mnist_cnn_top__DOT__u_fc__DOT__requant_relu__9__acc, (IData)(__Vfunc_mnist_cnn_top__DOT__u_fc__DOT__requant_relu__9__shift));
                    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_valid = 1U;
                    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_en = 0U;
                    __Vdly__mnist_cnn_top__DOT__u_fc__DOT__state = 5U;
                    __Vfunc_mnist_cnn_top__DOT__u_fc__DOT__requant_relu__9__Vfuncout 
                        = ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__requant_relu__Vstatic__scaled 
                            >> 0x1fU) ? 0U : (VL_LTS_III(32, 0x0000007fU, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__requant_relu__Vstatic__scaled)
                                               ? 0x0000007fU
                                               : (0x000000ffU 
                                                  & vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__requant_relu__Vstatic__scaled)));
                    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_relu 
                        = __Vfunc_mnist_cnn_top__DOT__u_fc__DOT__requant_relu__9__Vfuncout;
                }
            }
        } else if ((2U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__state))) {
            if ((1U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__state))) {
                vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_en = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_valid = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__w_r 
                    = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rom_data;
                vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__a_r 
                    = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_mux;
                __Vdly__mnist_cnn_top__DOT__u_fc__DOT__flush_cnt = 0U;
                __Vdly__mnist_cnn_top__DOT__u_fc__DOT__state = 4U;
            } else {
                vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_en = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_valid = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__w_r 
                    = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rom_data;
                vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__a_r 
                    = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_mux;
                if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_cnt) 
                     < (0x000007ffU & ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__input_len) 
                                       - (IData)(2U))))) {
                    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rom_addr 
                        = (0x0000ffffU & ((IData)(1U) 
                                          + ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__neuron_base_addr) 
                                             + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_cnt))));
                    __Vdly__mnist_cnn_top__DOT__u_fc__DOT__mac_cnt 
                        = (0x000007ffU & ((IData)(1U) 
                                          + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_cnt)));
                } else {
                    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rom_addr 
                        = (0x0000ffffU & ((IData)(1U) 
                                          + ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__neuron_base_addr) 
                                             + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_cnt))));
                    __Vdly__mnist_cnn_top__DOT__u_fc__DOT__state = 3U;
                    __Vdly__mnist_cnn_top__DOT__u_fc__DOT__mac_cnt 
                        = (0x000007ffU & ((IData)(1U) 
                                          + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_cnt)));
                }
            }
        } else if ((1U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__state))) {
            vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_valid = 1U;
            vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_en = 1U;
            vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__w_r 
                = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rom_data;
            vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__a_r 
                = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_mux;
            __Vdly__mnist_cnn_top__DOT__u_fc__DOT__mac_cnt = 1U;
            vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rom_addr 
                = (0x0000ffffU & ((IData)(1U) + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__neuron_base_addr)));
            __Vdly__mnist_cnn_top__DOT__u_fc__DOT__state 
                = ((1U >= (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__input_len))
                    ? 3U : 2U);
        } else {
            vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_en = 0U;
            __Vdly__mnist_cnn_top__DOT__u_fc__DOT__mac_cnt = 0U;
            __Vdly__mnist_cnn_top__DOT__u_fc__DOT__clear_cnt = 0U;
            if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__start) {
                vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_clear = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_en = 1U;
                __Vdly__mnist_cnn_top__DOT__u_fc__DOT__state = 6U;
            }
        }
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__state 
        = __Vdly__mnist_cnn_top__DOT__u_fc__DOT__state;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__flush_cnt 
        = __Vdly__mnist_cnn_top__DOT__u_fc__DOT__flush_cnt;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__clear_cnt 
        = __Vdly__mnist_cnn_top__DOT__u_fc__DOT__clear_cnt;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_cnt 
        = __Vdly__mnist_cnn_top__DOT__u_fc__DOT__mac_cnt;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__state) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__state))) {
        VL_COV_TOGGLE_CHG_ST_I(3, vlSymsp->__Vcoverage + 7548, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__state, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__state);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__state 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__state;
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
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__out_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7480, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_valid, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__out_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__out_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_relu) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__out_relu))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7332, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_relu, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__out_relu);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__out_relu 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_relu;
    }
    vlSelfRef.mnist_cnn_top__DOT__fc_out_relu_w = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_relu;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_cnt) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_cnt))) {
        VL_COV_TOGGLE_CHG_ST_I(11, vlSymsp->__Vcoverage + 7484, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_cnt, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_cnt);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_cnt 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_cnt;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7558, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_valid, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_valid;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_in_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_valid;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__w_r) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__w_r))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7516, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__w_r, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__w_r);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__w_r 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__w_r;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__weight_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__w_r;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__a_r) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__a_r))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7532, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__a_r, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__a_r);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__a_r 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__a_r;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__act_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__a_r;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_acc 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__out_acc)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 7348, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_acc, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__out_acc);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__out_acc 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_acc;
    }
    vlSelfRef.mnist_cnn_top__DOT__fc_out_acc_w = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__out_acc;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__done) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__done))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7482, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__done, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__done);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__done 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__done;
    }
    vlSelfRef.mnist_cnn_top__DOT__fc_done_w = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__done;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7554, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_en, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_en);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_en 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_en;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__en 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_en;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7556, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_clear;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clear 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_clear;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rom_addr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__rom_addr))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 7284, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rom_addr, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__rom_addr);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__rom_addr 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rom_addr;
    }
    vlSelfRef.mnist_cnn_top__DOT__fc_rom_addr_w = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__rom_addr;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__fc_out_relu_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_out_relu_w))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1358, vlSelfRef.mnist_cnn_top__DOT__fc_out_relu_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_out_relu_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_out_relu_w 
            = vlSelfRef.mnist_cnn_top__DOT__fc_out_relu_w;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_in_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_in_0))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7848, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_in_0, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_in_0);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_in_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_in_0;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__weight_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__weight_0))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7852, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__weight_0, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__weight_0);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__weight_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__weight_0;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__act_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__act_0))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7884, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__act_0, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__act_0);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__act_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__act_0;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__fc_out_acc_w 
         ^ vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_out_acc_w)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 830, vlSelfRef.mnist_cnn_top__DOT__fc_out_acc_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_out_acc_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_out_acc_w 
            = vlSelfRef.mnist_cnn_top__DOT__fc_out_acc_w;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__fc_done_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_done_w))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 260, vlSelfRef.mnist_cnn_top__DOT__fc_done_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_done_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_done_w 
            = vlSelfRef.mnist_cnn_top__DOT__fc_done_w;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7844, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__en);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7846, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clear;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__fc_rom_addr_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_rom_addr_w))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 990, vlSelfRef.mnist_cnn_top__DOT__fc_rom_addr_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_rom_addr_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_rom_addr_w 
            = vlSelfRef.mnist_cnn_top__DOT__fc_rom_addr_w;
    }
}

void Vtop___024root___nba_sequent__TOP__4(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__4\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*1:0*/ __Vdly__mnist_cnn_top__DOT__pool_pix_cnt;
    __Vdly__mnist_cnn_top__DOT__pool_pix_cnt = 0;
    SData/*10:0*/ __Vdly__mnist_cnn_top__DOT__pool_out_cnt;
    __Vdly__mnist_cnn_top__DOT__pool_out_cnt = 0;
    // Body
    __Vdly__mnist_cnn_top__DOT__pool_pix_cnt = vlSelfRef.mnist_cnn_top__DOT__pool_pix_cnt;
    __Vdly__mnist_cnn_top__DOT__pool_out_cnt = vlSelfRef.mnist_cnn_top__DOT__pool_out_cnt;
    if (vlSelfRef.mnist_cnn_top__DOT__rst) {
        __Vdly__mnist_cnn_top__DOT__pool_pix_cnt = 0U;
        __Vdly__mnist_cnn_top__DOT__pool_out_cnt = 0U;
        vlSelfRef.mnist_cnn_top__DOT__pool_p0 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__pool_p1 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__pool_p2 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_reg = 0U;
        vlSelfRef.mnist_cnn_top__DOT__pool_wr_addr_reg = 0U;
        vlSelfRef.mnist_cnn_top__DOT__pool_done_r = 0U;
    } else {
        vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_reg = 0U;
        vlSelfRef.mnist_cnn_top__DOT__pool_done_r = 0U;
        if (vlSelfRef.mnist_cnn_top__DOT__pool_start_w) {
            __Vdly__mnist_cnn_top__DOT__pool_pix_cnt = 0U;
            __Vdly__mnist_cnn_top__DOT__pool_out_cnt = 0U;
            vlSelfRef.mnist_cnn_top__DOT__pool_wr_addr_reg = 0U;
        }
        if (vlSelfRef.mnist_cnn_top__DOT__pool_valid_in_w) {
            if ((2U & (IData)(vlSelfRef.mnist_cnn_top__DOT__pool_pix_cnt))) {
                if ((1U & (IData)(vlSelfRef.mnist_cnn_top__DOT__pool_pix_cnt))) {
                    vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_reg = 1U;
                    vlSelfRef.mnist_cnn_top__DOT__pool_wr_addr_reg 
                        = vlSelfRef.mnist_cnn_top__DOT__pool_out_cnt;
                    __Vdly__mnist_cnn_top__DOT__pool_out_cnt 
                        = (0x000007ffU & ((IData)(1U) 
                                          + (IData)(vlSelfRef.mnist_cnn_top__DOT__pool_out_cnt)));
                    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_out_cnt) 
                         == (0x000007ffU & ((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_total) 
                                            - (IData)(1U))))) {
                        vlSelfRef.mnist_cnn_top__DOT__pool_done_r = 1U;
                    }
                } else {
                    vlSelfRef.mnist_cnn_top__DOT__pool_p2 
                        = vlSelfRef.mnist_cnn_top__DOT__act_rd_data_w;
                }
            } else if ((1U & (IData)(vlSelfRef.mnist_cnn_top__DOT__pool_pix_cnt))) {
                vlSelfRef.mnist_cnn_top__DOT__pool_p1 
                    = vlSelfRef.mnist_cnn_top__DOT__act_rd_data_w;
            } else {
                vlSelfRef.mnist_cnn_top__DOT__pool_p0 
                    = vlSelfRef.mnist_cnn_top__DOT__act_rd_data_w;
            }
            __Vdly__mnist_cnn_top__DOT__pool_pix_cnt 
                = (3U & ((IData)(1U) + (IData)(vlSelfRef.mnist_cnn_top__DOT__pool_pix_cnt)));
        }
    }
    vlSelfRef.mnist_cnn_top__DOT__pool_pix_cnt = __Vdly__mnist_cnn_top__DOT__pool_pix_cnt;
    vlSelfRef.mnist_cnn_top__DOT__pool_out_cnt = __Vdly__mnist_cnn_top__DOT__pool_out_cnt;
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
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_done_r) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_done_r))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1356, vlSelfRef.mnist_cnn_top__DOT__pool_done_r, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_done_r);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_done_r 
            = vlSelfRef.mnist_cnn_top__DOT__pool_done_r;
    }
    vlSelfRef.mnist_cnn_top__DOT__pool_done_w = vlSelfRef.mnist_cnn_top__DOT__pool_done_r;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_wr_addr_reg) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_addr_reg))) {
        VL_COV_TOGGLE_CHG_ST_I(13, vlSymsp->__Vcoverage + 1330, vlSelfRef.mnist_cnn_top__DOT__pool_wr_addr_reg, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_addr_reg);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_addr_reg 
            = vlSelfRef.mnist_cnn_top__DOT__pool_wr_addr_reg;
    }
    vlSelfRef.mnist_cnn_top__DOT__pool_wr_addr_r = vlSelfRef.mnist_cnn_top__DOT__pool_wr_addr_reg;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_p0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_p0))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1280, vlSelfRef.mnist_cnn_top__DOT__pool_p0, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_p0);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_p0 
            = vlSelfRef.mnist_cnn_top__DOT__pool_p0;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_0 
        = vlSelfRef.mnist_cnn_top__DOT__pool_p0;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_p1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_p1))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1296, vlSelfRef.mnist_cnn_top__DOT__pool_p1, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_p1);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_p1 
            = vlSelfRef.mnist_cnn_top__DOT__pool_p1;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_1 
        = vlSelfRef.mnist_cnn_top__DOT__pool_p1;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_p2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_p2))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1312, vlSelfRef.mnist_cnn_top__DOT__pool_p2, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_p2);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_p2 
            = vlSelfRef.mnist_cnn_top__DOT__pool_p2;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_2 
        = vlSelfRef.mnist_cnn_top__DOT__pool_p2;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_reg) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_en_reg))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1328, vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_reg, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_en_reg);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_en_reg 
            = vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_reg;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__pool_total = 0x0548U;
    } else if ((3U == (IData)(vlSelfRef.mnist_cnn_top__DOT__fsm_state))) {
        vlSelfRef.mnist_cnn_top__DOT__pool_total = 0x0548U;
    } else if ((5U == (IData)(vlSelfRef.mnist_cnn_top__DOT__fsm_state))) {
        vlSelfRef.mnist_cnn_top__DOT__pool_total = 0x0790U;
    }
    vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_r = vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_reg;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_done_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_done_w))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 258, vlSelfRef.mnist_cnn_top__DOT__pool_done_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_done_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_done_w 
            = vlSelfRef.mnist_cnn_top__DOT__pool_done_w;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_wr_addr_r) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_addr_r))) {
        VL_COV_TOGGLE_CHG_ST_I(13, vlSymsp->__Vcoverage + 1126, vlSelfRef.mnist_cnn_top__DOT__pool_wr_addr_r, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_addr_r);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_addr_r 
            = vlSelfRef.mnist_cnn_top__DOT__pool_wr_addr_r;
    }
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
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_r) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_en_r))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1122, vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_r, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_en_r);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_en_r 
            = vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_r;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_01) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__max_01))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7128, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_01, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__max_01);
        vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__max_01 
            = vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_01;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_total) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_total))) {
        VL_COV_TOGGLE_CHG_ST_I(11, vlSymsp->__Vcoverage + 1258, vlSelfRef.mnist_cnn_top__DOT__pool_total, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_total);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_total 
            = vlSelfRef.mnist_cnn_top__DOT__pool_total;
    }
}

void Vtop___024root___nba_sequent__TOP__5(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__5\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*2:0*/ __Vdly__mnist_cnn_top__DOT__u_conv__DOT__state;
    __Vdly__mnist_cnn_top__DOT__u_conv__DOT__state = 0;
    CData/*3:0*/ __Vdly__mnist_cnn_top__DOT__u_conv__DOT__mac_cnt;
    __Vdly__mnist_cnn_top__DOT__u_conv__DOT__mac_cnt = 0;
    CData/*3:0*/ __Vdly__mnist_cnn_top__DOT__u_conv__DOT__flush_cnt;
    __Vdly__mnist_cnn_top__DOT__u_conv__DOT__flush_cnt = 0;
    CData/*1:0*/ __Vdly__mnist_cnn_top__DOT__u_conv__DOT__clear_cnt;
    __Vdly__mnist_cnn_top__DOT__u_conv__DOT__clear_cnt = 0;
    SData/*15:0*/ __Vdly__mnist_cnn_top__DOT__u_conv__DOT__cur_base_0;
    __Vdly__mnist_cnn_top__DOT__u_conv__DOT__cur_base_0 = 0;
    // Body
    __Vdly__mnist_cnn_top__DOT__u_conv__DOT__state 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__state;
    __Vdly__mnist_cnn_top__DOT__u_conv__DOT__mac_cnt 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_cnt;
    __Vdly__mnist_cnn_top__DOT__u_conv__DOT__flush_cnt 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__flush_cnt;
    __Vdly__mnist_cnn_top__DOT__u_conv__DOT__clear_cnt 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__clear_cnt;
    __Vdly__mnist_cnn_top__DOT__u_conv__DOT__cur_base_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_0;
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rst) {
        __Vdly__mnist_cnn_top__DOT__u_conv__DOT__state = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_en = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_clear = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_0 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_1 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_2 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_3 = 0U;
        __Vdly__mnist_cnn_top__DOT__u_conv__DOT__mac_cnt = 0U;
        __Vdly__mnist_cnn_top__DOT__u_conv__DOT__flush_cnt = 0U;
        __Vdly__mnist_cnn_top__DOT__u_conv__DOT__clear_cnt = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_addr = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_0 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_1 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_2 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_3 = 0U;
        __Vdly__mnist_cnn_top__DOT__u_conv__DOT__cur_base_0 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_1 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_2 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_3 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r0 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r1 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r2 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r3 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__a_r = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_0 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_1 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_2 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_3 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_valid = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__done = 0U;
    } else {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_clear = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_0 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_1 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_2 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_3 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_valid = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__done = 0U;
        if ((4U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__state))) {
            if ((2U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__state))) {
                if ((1U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__state))) {
                    __Vdly__mnist_cnn_top__DOT__u_conv__DOT__state = 0U;
                } else {
                    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_valid = 1U;
                    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__done = 1U;
                    __Vdly__mnist_cnn_top__DOT__u_conv__DOT__state = 0U;
                }
            } else if ((1U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__state))) {
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_en = 1U;
                __Vdly__mnist_cnn_top__DOT__u_conv__DOT__flush_cnt 
                    = (0x0000000fU & ((IData)(1U) + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__flush_cnt)));
                if ((8U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__flush_cnt))) {
                    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_0 
                        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_0;
                    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_1 
                        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_1;
                    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_2 
                        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_2;
                    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_3 
                        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_3;
                    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_en = 0U;
                    __Vdly__mnist_cnn_top__DOT__u_conv__DOT__state = 6U;
                }
            } else {
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_en = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_0 = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_1 = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_2 = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_3 = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r0 
                    = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_data;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r1 
                    = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_data;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r2 
                    = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_data;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r3 
                    = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_data;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__a_r 
                    = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__act_in;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_addr 
                    = (0x0000ffffU & ((IData)(2U) + 
                                      ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_0) 
                                       + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_cnt))));
                __Vdly__mnist_cnn_top__DOT__u_conv__DOT__mac_cnt 
                    = (0x0000000fU & ((IData)(1U) + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_cnt)));
                if ((8U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_cnt))) {
                    __Vdly__mnist_cnn_top__DOT__u_conv__DOT__flush_cnt = 0U;
                    __Vdly__mnist_cnn_top__DOT__u_conv__DOT__state = 5U;
                }
            }
        } else if ((2U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__state))) {
            if ((1U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__state))) {
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_en = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_0 = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_1 = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_2 = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_3 = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__a_r 
                    = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__act_in;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_addr 
                    = (0x0000ffffU & ((IData)(2U) + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_0)));
                __Vdly__mnist_cnn_top__DOT__u_conv__DOT__mac_cnt = 1U;
                __Vdly__mnist_cnn_top__DOT__u_conv__DOT__state = 4U;
            } else {
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_en = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r0 
                    = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_data;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r1 
                    = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_data;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r2 
                    = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_data;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r3 
                    = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_data;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__a_r 
                    = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__act_in;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_addr 
                    = (0x0000ffffU & ((IData)(1U) + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_0)));
                __Vdly__mnist_cnn_top__DOT__u_conv__DOT__state = 3U;
            }
        } else if ((1U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__state))) {
            vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_en = 1U;
            vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_clear = 1U;
            __Vdly__mnist_cnn_top__DOT__u_conv__DOT__mac_cnt = 0U;
            vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_addr 
                = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_0;
            if ((2U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__clear_cnt))) {
                __Vdly__mnist_cnn_top__DOT__u_conv__DOT__clear_cnt = 0U;
                __Vdly__mnist_cnn_top__DOT__u_conv__DOT__state = 2U;
            } else {
                __Vdly__mnist_cnn_top__DOT__u_conv__DOT__clear_cnt 
                    = (3U & ((IData)(1U) + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__clear_cnt)));
            }
        } else {
            vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_en = 0U;
            __Vdly__mnist_cnn_top__DOT__u_conv__DOT__clear_cnt = 0U;
            if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__start) {
                __Vdly__mnist_cnn_top__DOT__u_conv__DOT__cur_base_0 
                    = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__filter_base_0;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_0 
                    = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__bias_0;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_1 
                    = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__filter_base_1;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_1 
                    = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__bias_1;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_2 
                    = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__filter_base_2;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_2 
                    = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__bias_2;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_3 
                    = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__filter_base_3;
                vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_3 
                    = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__bias_3;
                __Vdly__mnist_cnn_top__DOT__u_conv__DOT__state = 1U;
            }
        }
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__state 
        = __Vdly__mnist_cnn_top__DOT__u_conv__DOT__state;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_cnt 
        = __Vdly__mnist_cnn_top__DOT__u_conv__DOT__mac_cnt;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__flush_cnt 
        = __Vdly__mnist_cnn_top__DOT__u_conv__DOT__flush_cnt;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__clear_cnt 
        = __Vdly__mnist_cnn_top__DOT__u_conv__DOT__clear_cnt;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_base_0 
        = __Vdly__mnist_cnn_top__DOT__u_conv__DOT__cur_base_0;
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
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3862, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_valid, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_0))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3896, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_0;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_0;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_1))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3898, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_1;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_1 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_1;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_2))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3900, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_2;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_2 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_2;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_3))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3902, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_valid_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_3;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_3 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_valid_3;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_0 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_0)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 3904, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_0;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_0;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_1 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_1)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 3968, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_1;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_1 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_1;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_2 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_2)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 4032, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_2;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_2 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_2;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_3 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_3)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 4096, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__cur_bias_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_3;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_3 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__cur_bias_3;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r0))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4288, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r0;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r0;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r1))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4304, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r1;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_1 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r1;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r2))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4320, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r2;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_2 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r2;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r3))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4336, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__w_r3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r3;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_3 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__w_r3;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_0 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_0)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 3606, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_0;
    }
    vlSelfRef.mnist_cnn_top__DOT__conv_out_0_w = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_0;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_1 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_1)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 3670, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_1;
    }
    vlSelfRef.mnist_cnn_top__DOT__conv_out_1_w = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_1;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_2 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_2)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 3734, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_2;
    }
    vlSelfRef.mnist_cnn_top__DOT__conv_out_2_w = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_2;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_3 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_3)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 3798, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__out_acc_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_3;
    }
    vlSelfRef.mnist_cnn_top__DOT__conv_out_3_w = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__out_acc_3;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__done) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__done))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3864, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__done, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__done);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__done 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__done;
    }
    vlSelfRef.mnist_cnn_top__DOT__conv_done_w = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__done;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3892, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_en, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_en);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_en 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_en;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__en 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_en;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3894, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_clear;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clear 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_clear;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_addr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__rom_addr))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 3174, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_addr, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__rom_addr);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__rom_addr 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_addr;
    }
    vlSelfRef.mnist_cnn_top__DOT__conv_rom_addr_w = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__rom_addr;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__a_r) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__a_r))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4352, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__a_r, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__a_r);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__a_r 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__a_r;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__a_r;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_1 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__a_r;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_2 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__a_r;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_3 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__a_r;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_0))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 4640, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_0;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_1))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 4642, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_1;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_2))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 4644, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_2;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_3))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 4646, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_in_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_3;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_0 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_0)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 4776, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_0;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_1 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_1)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 4840, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_1;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_2 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_2)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 4904, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_2;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_3 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_3)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 4968, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__bias_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_3;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_0))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4648, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_0;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_1))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4664, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_1;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_2))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4680, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_2;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_3))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4696, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__weight_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_3;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__conv_out_0_w 
         ^ vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_0_w)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 574, vlSelfRef.mnist_cnn_top__DOT__conv_out_0_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_0_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_0_w 
            = vlSelfRef.mnist_cnn_top__DOT__conv_out_0_w;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__conv_out_1_w 
         ^ vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_1_w)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 638, vlSelfRef.mnist_cnn_top__DOT__conv_out_1_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_1_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_1_w 
            = vlSelfRef.mnist_cnn_top__DOT__conv_out_1_w;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__conv_out_2_w 
         ^ vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_2_w)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 702, vlSelfRef.mnist_cnn_top__DOT__conv_out_2_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_2_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_2_w 
            = vlSelfRef.mnist_cnn_top__DOT__conv_out_2_w;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__conv_out_3_w 
         ^ vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_3_w)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 766, vlSelfRef.mnist_cnn_top__DOT__conv_out_3_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_3_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_out_3_w 
            = vlSelfRef.mnist_cnn_top__DOT__conv_out_3_w;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__conv_done_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_done_w))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 256, vlSelfRef.mnist_cnn_top__DOT__conv_done_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_done_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_done_w 
            = vlSelfRef.mnist_cnn_top__DOT__conv_done_w;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 4636, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__en);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 4638, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clear;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__conv_rom_addr_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_rom_addr_w))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 958, vlSelfRef.mnist_cnn_top__DOT__conv_rom_addr_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_rom_addr_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_rom_addr_w 
            = vlSelfRef.mnist_cnn_top__DOT__conv_rom_addr_w;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_0))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4712, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_0;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_1))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4728, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_1;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_2))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4744, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_2;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_3))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 4760, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__act_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_3;
    }
}

void Vtop___024root___nba_sequent__TOP__6(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__6\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s3_acc;
    __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s3_acc = 0;
    // Body
    __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s3_acc 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s3_acc;
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__valid_out = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s3_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__valid_out) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__valid_out))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8802, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__valid_out, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__valid_out);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__valid_out;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_1 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__valid_out;
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__rst) {
        __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s3_acc = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s3_valid = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__accumulator = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__en) {
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_valid) 
             | (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_clear))) {
            __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s3_acc 
                = ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_clear)
                    ? vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_bias
                    : (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s3_acc 
                       + (((- (IData)((1U & ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_product) 
                                             >> 0x0fU)))) 
                           << 0x00000010U) | (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_product))));
        }
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s3_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_valid;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s3_acc;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_1))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8286, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_1, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_1);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_1;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v1 = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_1;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s3_acc 
        = __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s3_acc;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v1))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7818, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v1, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v1);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v1 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v1;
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
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__accumulator 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__accumulator)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 8738, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__accumulator, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__accumulator);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__accumulator;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_1 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__accumulator;
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_valid = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_bias = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_clear = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_product = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_valid;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_bias;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_clear;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_product 
            = (0x0000ffffU & VL_MULS_III(16, (0x0000ffffU 
                                              & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_weight))), 
                                         (0x0000ffffU 
                                          & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_act)))));
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_1 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_1)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 8092, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_1, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_1);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_1;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_1 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_1;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_1 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_1)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 7624, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_1, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_1);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_1;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8936, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_valid, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_valid;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_valid = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_valid = 0U;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 8940, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_bias, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_bias;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_bias = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_bias = 0U;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8938, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_clear;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_clear = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clear;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_product) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_product))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 8904, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_product, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_product);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_product 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s2_product;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_weight = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_act = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_weight = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_act = 0U;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8836, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_valid, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_valid;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 8840, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_bias, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_bias;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8838, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s1_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__s1_clear;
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
}

void Vtop___024root___nba_sequent__TOP__7(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__7\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s3_acc;
    __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s3_acc = 0;
    // Body
    __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s3_acc 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s3_acc;
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__valid_out = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s3_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__valid_out) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__valid_out))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9142, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__valid_out, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__valid_out);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__valid_out;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_2 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__valid_out;
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__rst) {
        __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s3_acc = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s3_valid = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__accumulator = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__en) {
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_valid) 
             | (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_clear))) {
            __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s3_acc 
                = ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_clear)
                    ? vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_bias
                    : (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s3_acc 
                       + (((- (IData)((1U & ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_product) 
                                             >> 0x0fU)))) 
                           << 0x00000010U) | (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_product))));
        }
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s3_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_valid;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s3_acc;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_2))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8288, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_2, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_2);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_2;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v2 = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_2;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s3_acc 
        = __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s3_acc;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v2))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7820, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v2, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v2);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v2 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v2;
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
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__accumulator 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__accumulator)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 9078, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__accumulator, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__accumulator);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__accumulator;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_2 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__accumulator;
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_valid = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_bias = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_clear = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_product = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_valid;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_bias;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_clear;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_product 
            = (0x0000ffffU & VL_MULS_III(16, (0x0000ffffU 
                                              & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_weight))), 
                                         (0x0000ffffU 
                                          & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_act)))));
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_2 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_2)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 8156, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_2, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_2);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_2;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_2 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_2;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_2 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_2)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 7688, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_2, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_2);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_2;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9276, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_valid, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_valid;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_valid = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_valid = 0U;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 9280, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_bias, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_bias;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_bias = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_bias = 0U;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9278, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_clear;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_clear = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clear;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_product) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_product))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 9244, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_product, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_product);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_product 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s2_product;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_weight = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_act = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_weight = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_act = 0U;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9176, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_valid, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_valid;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 9180, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_bias, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_bias;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9178, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s1_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__s1_clear;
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
}

void Vtop___024root___nba_sequent__TOP__8(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__8\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s3_acc;
    __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s3_acc = 0;
    // Body
    __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s3_acc 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s3_acc;
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__valid_out = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s3_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__valid_out) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__valid_out))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9482, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__valid_out, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__valid_out);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__valid_out;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_3 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__valid_out;
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__rst) {
        __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s3_acc = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s3_valid = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__accumulator = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__en) {
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_valid) 
             | (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_clear))) {
            __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s3_acc 
                = ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_clear)
                    ? vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_bias
                    : (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s3_acc 
                       + (((- (IData)((1U & ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_product) 
                                             >> 0x0fU)))) 
                           << 0x00000010U) | (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_product))));
        }
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s3_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_valid;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s3_acc;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_3))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8290, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_3, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_3);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_3;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v3 = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_3;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s3_acc 
        = __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s3_acc;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v3))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7822, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v3, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v3);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v3 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v3;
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
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__accumulator 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__accumulator)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 9418, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__accumulator, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__accumulator);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__accumulator;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_3 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__accumulator;
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_valid = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_bias = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_clear = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_product = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_valid;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_bias;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_clear;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_product 
            = (0x0000ffffU & VL_MULS_III(16, (0x0000ffffU 
                                              & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_weight))), 
                                         (0x0000ffffU 
                                          & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_act)))));
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_3 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_3)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 8220, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_3, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_3);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_3;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_3 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_3;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_3 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_3)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 7752, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_3, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_3);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_3;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9616, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_valid, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_valid;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_valid = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_valid = 0U;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 9620, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_bias, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_bias;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_bias = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_bias = 0U;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9618, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_clear;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_clear = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clear;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_product) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_product))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 9584, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_product, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_product);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_product 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s2_product;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_weight = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_act = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_weight = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_act = 0U;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9516, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_valid, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_valid;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 9520, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_bias, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_bias;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9518, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s1_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__s1_clear;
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
}

void Vtop___024root___nba_sequent__TOP__9(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__9\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s3_acc;
    __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s3_acc = 0;
    // Body
    __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s3_acc 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s3_acc;
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__valid_out = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s3_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__valid_out) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_out))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5466, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__valid_out, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_out);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__valid_out;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__valid_out;
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__rst) {
        __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s3_acc = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s3_valid = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__accumulator = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__en) {
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_valid) 
             | (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_clear))) {
            __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s3_acc 
                = ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_clear)
                    ? vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_bias
                    : (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s3_acc 
                       + (((- (IData)((1U & ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_product) 
                                             >> 0x0fU)))) 
                           << 0x00000010U) | (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_product))));
        }
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s3_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_valid;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s3_acc;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_0))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5288, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_0;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v0 = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_0;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s3_acc 
        = __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s3_acc;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v0))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 4624, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v0;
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
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__accumulator 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__accumulator)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 5402, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__accumulator, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__accumulator);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__accumulator;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__accumulator;
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_valid = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_clear = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_bias = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_product = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_valid;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_clear;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_bias;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_product 
            = (0x0000ffffU & VL_MULS_III(16, (0x0000ffffU 
                                              & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_weight))), 
                                         (0x0000ffffU 
                                          & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_act)))));
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_0 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_0)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 5032, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_0;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_0;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_0 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_0)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 4368, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_0, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_0);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_0;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5600, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_valid, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_valid;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_valid = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__valid_in;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5602, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_clear;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_clear = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 5604, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_bias, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_bias;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_bias = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__bias;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_product) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_product))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 5568, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_product, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_product);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_product 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s2_product;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_weight = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_act = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_weight 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__weight;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__s1_act 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__activation;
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
}

void Vtop___024root___nba_sequent__TOP__10(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__10\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s3_acc;
    __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s3_acc = 0;
    // Body
    __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s3_acc 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s3_acc;
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__valid_out = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s3_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__valid_out) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__valid_out))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5904, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__valid_out, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__valid_out);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__valid_out;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_1 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__valid_out;
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__rst) {
        __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s3_acc = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s3_valid = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__accumulator = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__en) {
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_valid) 
             | (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_clear))) {
            __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s3_acc 
                = ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_clear)
                    ? vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_bias
                    : (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s3_acc 
                       + (((- (IData)((1U & ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_product) 
                                             >> 0x0fU)))) 
                           << 0x00000010U) | (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_product))));
        }
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s3_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_valid;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s3_acc;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_1))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5290, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_1;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v1 = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_1;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s3_acc 
        = __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s3_acc;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v1))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 4626, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v1;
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
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__accumulator 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__accumulator)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 5840, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__accumulator, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__accumulator);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__accumulator;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_1 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__accumulator;
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_valid = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_clear = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_bias = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_product = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_valid;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_clear;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_bias;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_product 
            = (0x0000ffffU & VL_MULS_III(16, (0x0000ffffU 
                                              & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_weight))), 
                                         (0x0000ffffU 
                                          & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_act)))));
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_1 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_1)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 5096, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_1;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_1 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_1;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_1 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_1)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 4432, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_1, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_1);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_1;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6038, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_valid, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_valid;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_valid = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__valid_in;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6040, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_clear;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_clear = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 6042, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_bias, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_bias;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_bias = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__bias;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_product) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_product))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 6006, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_product, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_product);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__s2_product 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s2_product;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_weight = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_act = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_weight 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__weight;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__s1_act 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__activation;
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
}

void Vtop___024root___nba_sequent__TOP__11(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__11\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s3_acc;
    __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s3_acc = 0;
    // Body
    __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s3_acc 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s3_acc;
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__valid_out = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s3_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__valid_out) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__valid_out))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6342, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__valid_out, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__valid_out);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__valid_out;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_2 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__valid_out;
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__rst) {
        __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s3_acc = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s3_valid = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__accumulator = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__en) {
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_valid) 
             | (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_clear))) {
            __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s3_acc 
                = ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_clear)
                    ? vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_bias
                    : (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s3_acc 
                       + (((- (IData)((1U & ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_product) 
                                             >> 0x0fU)))) 
                           << 0x00000010U) | (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_product))));
        }
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s3_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_valid;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s3_acc;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_2))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5292, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_2;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v2 = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_2;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s3_acc 
        = __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s3_acc;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v2))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 4628, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v2;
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
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__accumulator 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__accumulator)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 6278, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__accumulator, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__accumulator);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__accumulator;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_2 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__accumulator;
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_valid = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_clear = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_bias = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_product = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_valid;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_clear;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_bias;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_product 
            = (0x0000ffffU & VL_MULS_III(16, (0x0000ffffU 
                                              & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_weight))), 
                                         (0x0000ffffU 
                                          & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_act)))));
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_2 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_2)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 5160, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_2;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_2 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_2;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_2 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_2)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 4496, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_2, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_2);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_2;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6476, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_valid, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_valid;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_valid = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__valid_in;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6478, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_clear;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_clear = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 6480, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_bias, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_bias;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_bias = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__bias;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_product) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_product))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 6444, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_product, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_product);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__s2_product 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s2_product;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_weight = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_act = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_weight 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__weight;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__s1_act 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__activation;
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
}

void Vtop___024root___nba_sequent__TOP__12(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__12\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s3_acc;
    __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s3_acc = 0;
    // Body
    __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s3_acc 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s3_acc;
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__valid_out = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s3_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__valid_out) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__valid_out))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6780, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__valid_out, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__valid_out);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__valid_out;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_3 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__valid_out;
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__rst) {
        __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s3_acc = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s3_valid = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__accumulator = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__en) {
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_valid) 
             | (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_clear))) {
            __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s3_acc 
                = ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_clear)
                    ? vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_bias
                    : (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s3_acc 
                       + (((- (IData)((1U & ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_product) 
                                             >> 0x0fU)))) 
                           << 0x00000010U) | (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_product))));
        }
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s3_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_valid;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s3_acc;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_3))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5294, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__valid_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_3;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v3 = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_3;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s3_acc 
        = __Vdly__mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s3_acc;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v3))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 4630, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__v3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__v3;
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
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__accumulator 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__accumulator)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 6716, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__accumulator, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__accumulator);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__accumulator;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_3 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__accumulator;
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_valid = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_clear = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_bias = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_product = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_valid;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_clear;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_bias;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_product 
            = (0x0000ffffU & VL_MULS_III(16, (0x0000ffffU 
                                              & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_weight))), 
                                         (0x0000ffffU 
                                          & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_act)))));
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_3 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_3)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 5224, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT____Vtogcov__acc_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_3;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_3 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__acc_3;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_3 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_3)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 4560, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_3, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_3);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__mac_acc_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__mac_acc_3;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6914, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_valid, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_valid;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_valid = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__valid_in;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6916, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_clear;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_clear = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 6918, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_bias, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_bias;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_bias = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__bias;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_product) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_product))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 6882, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_product, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_product);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__s2_product 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s2_product;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_weight = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_act = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_weight 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__weight;
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__s1_act 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__activation;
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
}

void Vtop___024root___nba_sequent__TOP__13(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__13\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s3_acc;
    __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s3_acc = 0;
    // Body
    __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s3_acc 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s3_acc;
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_out = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s3_valid;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_out) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_out))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8462, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_out, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_out);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_out;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_out;
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__rst) {
        __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s3_acc = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s3_valid = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__accumulator = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__en) {
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_valid) 
             | (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_clear))) {
            __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s3_acc 
                = ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_clear)
                    ? vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_bias
                    : (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s3_acc 
                       + (((- (IData)((1U & ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_product) 
                                             >> 0x0fU)))) 
                           << 0x00000010U) | (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_product))));
        }
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s3_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_valid;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s3_acc;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_0))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8284, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_0, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_0);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__valid_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_0;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v0 = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_0;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s3_acc 
        = __Vdly__mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s3_acc;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v0))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 7816, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v0, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v0);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__v0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__v0;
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
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__accumulator 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__accumulator)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 8398, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__accumulator, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__accumulator);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__accumulator 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__accumulator;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__accumulator;
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_valid = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_clear = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_bias = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_product = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_valid;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_clear;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_bias;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_product 
            = (0x0000ffffU & VL_MULS_III(16, (0x0000ffffU 
                                              & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_weight))), 
                                         (0x0000ffffU 
                                          & VL_EXTENDS_II(16,8, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_act)))));
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_0 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_0)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 8028, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_0, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_0);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__acc_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_0;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_0 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__acc_0;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_0 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_0)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 7560, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_0, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_0);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__mac_acc_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_acc_0;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_valid) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_valid))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8596, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_valid, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_valid);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_valid;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_valid = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_valid 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_in;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8598, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_clear;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_clear = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 8600, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_bias, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_bias);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_bias;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_bias = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__bias;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_product) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_product))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 8564, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_product, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_product);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__s2_product 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s2_product;
    }
    if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_weight = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_act = 0U;
    } else if (vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__en) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_weight 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__weight;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__s1_act 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__activation;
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
}

void Vtop___024root___nba_sequent__TOP__14(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__14\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*7:0*/ __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__0__Vfuncout;
    __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__0__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__0__x;
    __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__0__x = 0;
    CData/*7:0*/ __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__1__Vfuncout;
    __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__1__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__1__x;
    __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__1__x = 0;
    CData/*7:0*/ __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__2__Vfuncout;
    __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__2__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__2__x;
    __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__2__x = 0;
    CData/*7:0*/ __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__3__Vfuncout;
    __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__3__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__3__x;
    __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__3__x = 0;
    CData/*7:0*/ __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__4__Vfuncout;
    __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__4__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__4__x;
    __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__4__x = 0;
    CData/*7:0*/ __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__5__Vfuncout;
    __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__5__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__5__x;
    __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__5__x = 0;
    CData/*7:0*/ __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__6__Vfuncout;
    __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__6__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__6__x;
    __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__6__x = 0;
    CData/*7:0*/ __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__7__Vfuncout;
    __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__7__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__7__x;
    __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__7__x = 0;
    CData/*7:0*/ __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__8__Vfuncout;
    __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__8__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__8__x;
    __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__8__x = 0;
    CData/*3:0*/ __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__state;
    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__state = 0;
    CData/*1:0*/ __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub;
    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 0;
    SData/*9:0*/ __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt;
    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt = 0;
    CData/*4:0*/ __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt;
    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt = 0;
    CData/*7:0*/ __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt;
    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt = 0;
    SData/*12:0*/ __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__pool_rd_cnt;
    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__pool_rd_cnt = 0;
    CData/*3:0*/ __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__argmax_cnt;
    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__argmax_cnt = 0;
    CData/*1:0*/ __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt;
    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt = 0;
    SData/*12:0*/ __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr;
    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr = 0;
    IData/*31:0*/ __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__max_val;
    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__max_val = 0;
    IData/*31:0*/ __VdlyVal__mnist_cnn_top__DOT__u_fsm__DOT__fc2_buf__v0;
    __VdlyVal__mnist_cnn_top__DOT__u_fsm__DOT__fc2_buf__v0 = 0;
    CData/*3:0*/ __VdlyDim0__mnist_cnn_top__DOT__u_fsm__DOT__fc2_buf__v0;
    __VdlyDim0__mnist_cnn_top__DOT__u_fsm__DOT__fc2_buf__v0 = 0;
    IData/*31:0*/ __VdlyVal__mnist_cnn_top__DOT__u_fsm__DOT__fc2_buf__v1;
    __VdlyVal__mnist_cnn_top__DOT__u_fsm__DOT__fc2_buf__v1 = 0;
    CData/*3:0*/ __VdlyDim0__mnist_cnn_top__DOT__u_fsm__DOT__fc2_buf__v1;
    __VdlyDim0__mnist_cnn_top__DOT__u_fsm__DOT__fc2_buf__v1 = 0;
    // Body
    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__sub;
    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt;
    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__pool_rd_cnt 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_rd_cnt;
    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__argmax_cnt 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__argmax_cnt;
    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt;
    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__max_val 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__max_val;
    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt;
    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr;
    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt;
    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__state = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__state;
    if (vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__rst) {
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__i = 0U;
        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__state = 0U;
        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_start = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_start = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_valid_in = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_start = 0U;
        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt = 0U;
        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt = 0U;
        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt = 0U;
        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__pool_rd_cnt = 0U;
        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__argmax_cnt = 0U;
        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_en = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_bank = 0U;
        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_data = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_en = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_bank = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_addr = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__img_rd_en = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__img_rd_addr = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__bias_addr = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_0 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_1 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_2 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_3 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_0 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_1 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_2 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_3 = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_neuron_base = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_input_len = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__inference_done = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__busy = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__result_class = 0U;
        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__max_val = 0x80000000U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_requant_shift = 0U;
        while (VL_GTS_III(32, 0x0000000aU, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__i)) {
            vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vlvbound_h9e528d44__0 = 0U;
            if (VL_LIKELY(((9U >= (0x0000000fU & vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__i))))) {
                __VdlyVal__mnist_cnn_top__DOT__u_fsm__DOT__fc2_buf__v0 
                    = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vlvbound_h9e528d44__0;
                __VdlyDim0__mnist_cnn_top__DOT__u_fsm__DOT__fc2_buf__v0 
                    = (0x0000000fU & vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__i);
                vlSelfRef.__VdlyCommitQueuemnist_cnn_top__DOT__u_fsm__DOT__fc2_buf.enqueue(__VdlyVal__mnist_cnn_top__DOT__u_fsm__DOT__fc2_buf__v0, (IData)(__VdlyDim0__mnist_cnn_top__DOT__u_fsm__DOT__fc2_buf__v0));
            }
            vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__i 
                = ((IData)(1U) + vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__i);
        }
    } else {
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_start = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_start = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_valid_in = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_start = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_en = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_en = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__img_rd_en = 0U;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__inference_done = 0U;
        if ((8U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__state))) {
            if ((4U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__state))) {
                __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__state = 0U;
            } else if ((2U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__state))) {
                __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__state = 0U;
            } else if ((1U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__state))) {
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__inference_done = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__busy = 0U;
                __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt = 0U;
                __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt = 0U;
                __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt = 0U;
                __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__state 
                    = ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__start)
                        ? 1U : 0U);
            } else if ((0x0aU > (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__argmax_cnt))) {
                if (VL_GTS_III(32, ((9U >= (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__argmax_cnt))
                                     ? vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc2_buf
                                    [vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__argmax_cnt]
                                     : 0U), vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__max_val)) {
                    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__max_val 
                        = ((9U >= (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__argmax_cnt))
                            ? vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc2_buf
                           [vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__argmax_cnt]
                            : 0U);
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__result_class 
                        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__argmax_cnt;
                }
                __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__argmax_cnt 
                    = (0x0000000fU & ((IData)(1U) + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__argmax_cnt)));
            } else {
                __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__state = 9U;
            }
        } else if ((4U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__state))) {
            if ((2U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__state))) {
                if ((1U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__state))) {
                    if ((0U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__sub))) {
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_neuron_base 
                            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc2_nb;
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_input_len = 0x0080U;
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__bias_addr 
                            = (0x000000ffU & ((IData)(0x98U) 
                                              + (0x0000000fU 
                                                 & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt))));
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_requant_shift = 0U;
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_en = 1U;
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_bank = 0U;
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_start = 1U;
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 1U;
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_addr 
                            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt;
                    } else if ((1U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__sub))) {
                        if (vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_done) {
                            vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vlvbound_h82433602__0 
                                = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_out_acc;
                            if ((9U >= (0x0000000fU 
                                        & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt)))) {
                                __VdlyVal__mnist_cnn_top__DOT__u_fsm__DOT__fc2_buf__v1 
                                    = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vlvbound_h82433602__0;
                                __VdlyDim0__mnist_cnn_top__DOT__u_fsm__DOT__fc2_buf__v1 
                                    = (0x0000000fU 
                                       & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt));
                                vlSelfRef.__VdlyCommitQueuemnist_cnn_top__DOT__u_fsm__DOT__fc2_buf.enqueue(__VdlyVal__mnist_cnn_top__DOT__u_fsm__DOT__fc2_buf__v1, (IData)(__VdlyDim0__mnist_cnn_top__DOT__u_fsm__DOT__fc2_buf__v1));
                            }
                            __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 2U;
                        }
                    } else if ((2U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__sub))) {
                        if ((9U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt))) {
                            __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt = 0U;
                            __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__state = 8U;
                            __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 0U;
                            __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__max_val = 0x80000000U;
                            vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_requant_shift = 0U;
                            __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__argmax_cnt = 0U;
                        } else {
                            __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt 
                                = (0x000000ffU & ((IData)(1U) 
                                                  + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt)));
                            __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 0U;
                        }
                    } else {
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 0U;
                    }
                } else if ((0U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__sub))) {
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_neuron_base 
                        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc1_nb;
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_input_len = 0x0190U;
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__bias_addr 
                        = (0x000000ffU & ((IData)(0x18U) 
                                          + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt)));
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_en = 1U;
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_bank = 1U;
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_start = 1U;
                    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 1U;
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_addr 
                        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt;
                } else if ((1U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__sub))) {
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_en = 1U;
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_requant_shift = 2U;
                    if (vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_done) {
                        __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__0__x 
                            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_out_acc;
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled 
                            = VL_SHIFTRS_III(32,32,2, __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__0__x, 2U);
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_en = 1U;
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_bank = 0U;
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr 
                            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt;
                        __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__0__Vfuncout 
                            = (VL_GTES_III(32, 0U, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)
                                ? 0U : (VL_LTS_III(32, 0x0000007fU, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)
                                         ? 0x0000007fU
                                         : (0x000000ffU 
                                            & vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)));
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 2U;
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_data 
                            = __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__0__Vfuncout;
                    }
                } else if ((2U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__sub))) {
                    if ((0x7fU == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt))) {
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt = 0U;
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr = 0U;
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__state = 7U;
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 0U;
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_bank = 1U;
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_bank = 0U;
                    } else {
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt 
                            = (0x000000ffU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt)));
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 0U;
                    }
                } else {
                    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 0U;
                }
            } else if ((1U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__state))) {
                if ((0U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__sub))) {
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_start = 1U;
                    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__pool_rd_cnt = 0U;
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_bank = 0U;
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_addr = 0U;
                    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr = 0U;
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_bank = 1U;
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_en = 1U;
                    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 1U;
                } else if ((1U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__sub))) {
                    if (vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_done) {
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__state = 6U;
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 0U;
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt = 0U;
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr = 0U;
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_bank = 0U;
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_bank = 1U;
                    } else {
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_en = 1U;
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_addr 
                            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_rd_cnt;
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_valid_in = 1U;
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__pool_rd_cnt 
                            = (0x00001fffU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_rd_cnt)));
                    }
                } else {
                    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 0U;
                }
            } else if ((2U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__sub))) {
                if ((1U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__sub))) {
                    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr 
                        = (0x00001fffU & ((IData)(1U) 
                                          + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr)));
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_en = 1U;
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_bank = 0U;
                    if ((2U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt))) {
                        if ((1U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt))) {
                            __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__1__x 
                                = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_3;
                            vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled 
                                = VL_SHIFTRS_III(32,32,2, __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__1__x, 2U);
                            __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__1__Vfuncout 
                                = (VL_GTES_III(32, 0U, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)
                                    ? 0U : (VL_LTS_III(32, 0x0000007fU, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)
                                             ? 0x0000007fU
                                             : (0x000000ffU 
                                                & vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)));
                            vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_data 
                                = __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__1__Vfuncout;
                        } else {
                            __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__2__x 
                                = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_2;
                            vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled 
                                = VL_SHIFTRS_III(32,32,2, __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__2__x, 2U);
                            __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__2__Vfuncout 
                                = (VL_GTES_III(32, 0U, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)
                                    ? 0U : (VL_LTS_III(32, 0x0000007fU, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)
                                             ? 0x0000007fU
                                             : (0x000000ffU 
                                                & vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)));
                            vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_data 
                                = __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__2__Vfuncout;
                        }
                    } else if ((1U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt))) {
                        __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__3__x 
                            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_1;
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled 
                            = VL_SHIFTRS_III(32,32,2, __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__3__x, 2U);
                        __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__3__Vfuncout 
                            = (VL_GTES_III(32, 0U, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)
                                ? 0U : (VL_LTS_III(32, 0x0000007fU, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)
                                         ? 0x0000007fU
                                         : (0x000000ffU 
                                            & vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)));
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_data 
                            = __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__3__Vfuncout;
                    } else {
                        __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__4__x 
                            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_0;
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled 
                            = VL_SHIFTRS_III(32,32,2, __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__4__x, 2U);
                        __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__4__Vfuncout 
                            = (VL_GTES_III(32, 0U, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)
                                ? 0U : (VL_LTS_III(32, 0x0000007fU, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)
                                         ? 0x0000007fU
                                         : (0x000000ffU 
                                            & vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)));
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_data 
                            = __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__4__Vfuncout;
                    }
                    if ((3U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt))) {
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 2U;
                    } else {
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt 
                            = (3U & ((IData)(1U) + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt)));
                    }
                } else if ((0x0cU <= (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt))) {
                    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt = 0U;
                    if ((0x0078U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt))) {
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt = 0U;
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr = 0U;
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__state = 5U;
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 0U;
                    } else {
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt 
                            = (0x000003ffU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt)));
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 0U;
                    }
                } else {
                    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt 
                        = (0x0000001fU & ((IData)(4U) 
                                          + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt)));
                    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 0U;
                }
            } else if ((1U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__sub))) {
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_en = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_addr 
                    = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt;
                if (vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_done) {
                    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt = 0U;
                    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 3U;
                }
            } else {
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_0 
                    = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c2_fb0;
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_1 
                    = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c2_fb1;
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_2 
                    = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c2_fb2;
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_3 
                    = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c2_fb3;
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_0 
                    = (0x000000ffU & ((IData)(8U) + 
                                      (0x0000000fU 
                                       & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt))));
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_en = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_bank = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_addr 
                    = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt;
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_start = 1U;
                __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_1 
                    = (0x000000ffU & ((IData)(9U) + 
                                      (0x0000000fU 
                                       & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt))));
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_2 
                    = (0x000000ffU & ((IData)(0x0aU) 
                                      + (0x0000000fU 
                                         & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt))));
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_3 
                    = (0x000000ffU & ((IData)(0x0bU) 
                                      + (0x0000000fU 
                                         & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt))));
            }
        } else if ((2U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__state))) {
            if ((1U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__state))) {
                if ((0U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__sub))) {
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_start = 1U;
                    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__pool_rd_cnt = 0U;
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_bank = 0U;
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_addr = 0U;
                    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr = 0U;
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_bank = 1U;
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_en = 1U;
                    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 1U;
                } else if ((1U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__sub))) {
                    if (vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_done) {
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__state = 4U;
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 0U;
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt = 0U;
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt = 0U;
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr = 0U;
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_bank = 0U;
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_bank = 1U;
                    } else {
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_en = 1U;
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_addr 
                            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_rd_cnt;
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_valid_in = 1U;
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__pool_rd_cnt 
                            = (0x00001fffU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_rd_cnt)));
                    }
                } else {
                    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 0U;
                }
            } else if ((2U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__sub))) {
                if ((1U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__sub))) {
                    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr 
                        = (0x00001fffU & ((IData)(1U) 
                                          + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr)));
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_en = 1U;
                    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_bank = 0U;
                    if ((2U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt))) {
                        if ((1U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt))) {
                            __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__5__x 
                                = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_3;
                            vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled 
                                = VL_SHIFTRS_III(32,32,2, __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__5__x, 1U);
                            __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__5__Vfuncout 
                                = (VL_GTES_III(32, 0U, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)
                                    ? 0U : (VL_LTS_III(32, 0x0000007fU, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)
                                             ? 0x0000007fU
                                             : (0x000000ffU 
                                                & vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)));
                            vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_data 
                                = __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__5__Vfuncout;
                        } else {
                            __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__6__x 
                                = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_2;
                            vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled 
                                = VL_SHIFTRS_III(32,32,2, __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__6__x, 1U);
                            __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__6__Vfuncout 
                                = (VL_GTES_III(32, 0U, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)
                                    ? 0U : (VL_LTS_III(32, 0x0000007fU, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)
                                             ? 0x0000007fU
                                             : (0x000000ffU 
                                                & vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)));
                            vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_data 
                                = __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__6__Vfuncout;
                        }
                    } else if ((1U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt))) {
                        __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__7__x 
                            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_1;
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled 
                            = VL_SHIFTRS_III(32,32,2, __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__7__x, 1U);
                        __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__7__Vfuncout 
                            = (VL_GTES_III(32, 0U, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)
                                ? 0U : (VL_LTS_III(32, 0x0000007fU, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)
                                         ? 0x0000007fU
                                         : (0x000000ffU 
                                            & vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)));
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_data 
                            = __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__7__Vfuncout;
                    } else {
                        __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__8__x 
                            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_0;
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled 
                            = VL_SHIFTRS_III(32,32,2, __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__8__x, 1U);
                        __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__8__Vfuncout 
                            = (VL_GTES_III(32, 0U, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)
                                ? 0U : (VL_LTS_III(32, 0x0000007fU, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)
                                         ? 0x0000007fU
                                         : (0x000000ffU 
                                            & vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__Vstatic__scaled)));
                        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_data 
                            = __Vfunc_mnist_cnn_top__DOT__u_fsm__DOT__requant_relu_clip__8__Vfuncout;
                    }
                    if ((3U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt))) {
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 2U;
                    } else {
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt 
                            = (3U & ((IData)(1U) + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt)));
                    }
                } else if ((4U <= (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt))) {
                    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt = 0U;
                    if ((0x02a3U == (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt))) {
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt = 0U;
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr = 0U;
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__state = 3U;
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 0U;
                    } else {
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt 
                            = (0x000003ffU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt)));
                        __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 0U;
                    }
                } else {
                    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt 
                        = (0x0000001fU & ((IData)(4U) 
                                          + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt)));
                    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 0U;
                }
            } else if ((1U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__sub))) {
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__img_rd_en = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__img_rd_addr 
                    = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt;
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_start = 0U;
                if (vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_done) {
                    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt = 0U;
                    __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 3U;
                }
            } else {
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_0 
                    = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c1_fb0;
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_1 
                    = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c1_fb1;
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_2 
                    = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c1_fb2;
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_3 
                    = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__c1_fb3;
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_0 
                    = (7U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt));
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__img_rd_en = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__img_rd_addr 
                    = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt;
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_start = 1U;
                __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_1 
                    = (0x000000ffU & ((IData)(1U) + 
                                      (7U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt))));
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_2 
                    = (0x000000ffU & ((IData)(2U) + 
                                      (7U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt))));
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_3 
                    = (0x000000ffU & ((IData)(3U) + 
                                      (7U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt))));
            }
        } else if ((1U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__state))) {
            __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__state = 2U;
            __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 0U;
            __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt = 0U;
            __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt = 0U;
            __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr = 0U;
            vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_bank = 0U;
            vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_bank = 0U;
        } else {
            vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__busy = 0U;
            __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub = 0U;
            if (vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__start) {
                __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__state = 1U;
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__busy = 1U;
                __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt = 0U;
                __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt = 0U;
                __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt = 0U;
                __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr = 0U;
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_addr = 0U;
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_bank = 0U;
                vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_bank = 0U;
            }
        }
    }
    vlSelfRef.__VdlyCommitQueuemnist_cnn_top__DOT__u_fsm__DOT__fc2_buf.commit(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc2_buf);
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__sub = __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__sub;
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt 
        = __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__pixel_cnt;
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_rd_cnt 
        = __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__pool_rd_cnt;
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__argmax_cnt 
        = __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__argmax_cnt;
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt 
        = __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__wr4_cnt;
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__max_val 
        = __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__max_val;
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt 
        = __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt;
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr 
        = __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr;
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt 
        = __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt;
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__state 
        = __Vdly__mnist_cnn_top__DOT__u_fsm__DOT__state;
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
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__max_val 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__max_val)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 2420, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__max_val, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__max_val);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__max_val 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__max_val;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_start) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_start))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1810, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_start, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_start);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_start 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_start;
    }
    vlSelfRef.mnist_cnn_top__DOT__pool_start_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_start;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_valid_in) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_valid_in))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1812, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_valid_in, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_valid_in);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_valid_in 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_valid_in;
    }
    vlSelfRef.mnist_cnn_top__DOT__pool_valid_in_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_valid_in;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_start) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_start))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1614, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_start, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_start);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_start 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_start;
    }
    vlSelfRef.mnist_cnn_top__DOT__conv_start_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_start;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_start) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_start))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1816, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_start, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_start);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_start 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_start;
    }
    vlSelfRef.mnist_cnn_top__DOT__fc_start_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_start;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__neuron_cnt))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 2366, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__neuron_cnt);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__neuron_cnt 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc1_nb 
        = (0x0000ffffU & ((IData)(0x04c8U) + (VL_SHIFTL_III(16,16,32, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt), 8U) 
                                              + (VL_SHIFTL_III(16,16,32, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt), 7U) 
                                                 + 
                                                 VL_SHIFTL_III(16,16,32, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt), 4U)))));
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc2_nb 
        = (0x0000ffffU & ((IData)(0xccc8U) + (0x00000780U 
                                              & ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__neuron_cnt) 
                                                 << 7U))));
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_rd_en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1920, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_en, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_rd_en);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_rd_en 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_en;
    }
    vlSelfRef.mnist_cnn_top__DOT__act_rd_en_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_en;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_bank) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_rd_bank))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1922, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_bank, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_rd_bank);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_rd_bank 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_bank;
    }
    vlSelfRef.mnist_cnn_top__DOT__act_rd_bank_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_bank;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_addr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_rd_addr))) {
        VL_COV_TOGGLE_CHG_ST_I(13, vlSymsp->__Vcoverage + 1924, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_addr, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_rd_addr);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_rd_addr 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_addr;
    }
    vlSelfRef.mnist_cnn_top__DOT__act_rd_addr_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_rd_addr;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__img_rd_en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__img_rd_en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1950, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__img_rd_en, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__img_rd_en);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__img_rd_en 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__img_rd_en;
    }
    vlSelfRef.mnist_cnn_top__DOT__img_rd_en_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__img_rd_en;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__img_rd_addr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__img_rd_addr))) {
        VL_COV_TOGGLE_CHG_ST_I(10, vlSymsp->__Vcoverage + 1952, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__img_rd_addr, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__img_rd_addr);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__img_rd_addr 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__img_rd_addr;
    }
    vlSelfRef.mnist_cnn_top__DOT__img_rd_addr_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__img_rd_addr;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_0))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 1618, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_0, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_0);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_0;
    }
    vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_0_w 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_0;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_1) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_1))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 1650, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_1, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_1);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_1;
    }
    vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_1_w 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_1;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_2) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_2))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 1682, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_2, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_2);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_2;
    }
    vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_2_w 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_2;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_3))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 1714, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_3, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_3);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_filter_base_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_3;
    }
    vlSelfRef.mnist_cnn_top__DOT__conv_filter_base_3_w 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_filter_base_3;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_neuron_base) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_neuron_base))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 1820, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_neuron_base, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_neuron_base);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_neuron_base 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_neuron_base;
    }
    vlSelfRef.mnist_cnn_top__DOT__fc_neuron_base_w 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_neuron_base;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_input_len) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_input_len))) {
        VL_COV_TOGGLE_CHG_ST_I(11, vlSymsp->__Vcoverage + 1852, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_input_len, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_input_len);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_input_len 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_input_len;
    }
    vlSelfRef.mnist_cnn_top__DOT__fc_input_len_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_input_len;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_requant_shift) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_requant_shift))) {
        VL_COV_TOGGLE_CHG_ST_I(2, vlSymsp->__Vcoverage + 2328, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_requant_shift, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_requant_shift);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_requant_shift 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_requant_shift;
    }
    vlSelfRef.mnist_cnn_top__DOT__fc_requant_shift_w 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_requant_shift;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__inference_done) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__inference_done))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 2316, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__inference_done, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__inference_done);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__inference_done 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__inference_done;
    }
    vlSelfRef.mnist_cnn_top__DOT__fsm_inference_done 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__inference_done;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__busy) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__busy))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 2318, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__busy, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__busy);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__busy 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__busy;
    }
    vlSelfRef.mnist_cnn_top__DOT__fsm_busy = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__busy;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__result_class) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__result_class))) {
        VL_COV_TOGGLE_CHG_ST_I(4, vlSymsp->__Vcoverage + 2320, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__result_class, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__result_class);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__result_class 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__result_class;
    }
    vlSelfRef.mnist_cnn_top__DOT__fsm_result_class 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__result_class;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1874, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_en, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_en);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_en 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_en;
    }
    vlSelfRef.mnist_cnn_top__DOT__act_wr_en_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_en;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_addr))) {
        VL_COV_TOGGLE_CHG_ST_I(13, vlSymsp->__Vcoverage + 1878, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_addr);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_addr 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr;
    }
    vlSelfRef.mnist_cnn_top__DOT__act_wr_addr_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_addr;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_data) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_data))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1904, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_data, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_data);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_data 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_data;
    }
    vlSelfRef.mnist_cnn_top__DOT__act_wr_data_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_data;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__bias_addr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__bias_addr))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1972, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__bias_addr, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__bias_addr);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__bias_addr 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__bias_addr;
    }
    vlSelfRef.mnist_cnn_top__DOT__bias_addr_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__bias_addr;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_0) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_bias_addr_0))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1746, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_0, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_bias_addr_0);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_bias_addr_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_0;
    }
    vlSelfRef.mnist_cnn_top__DOT__conv_bias_addr_0_w 
        = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_bias_addr_0;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_bank) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_bank))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1876, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_bank, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_bank);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__act_wr_bank 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_bank;
    }
    vlSelfRef.mnist_cnn_top__DOT__act_wr_bank_w = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__act_wr_bank;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__filter_cnt))) {
        VL_COV_TOGGLE_CHG_ST_I(5, vlSymsp->__Vcoverage + 2356, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__filter_cnt);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__filter_cnt 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f0 = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt;
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f1 = 
        (0x0000001fU & ((IData)(1U) + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt)));
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f2 = 
        (0x0000001fU & ((IData)(2U) + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt)));
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__f3 = 
        (0x0000001fU & ((IData)(3U) + (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__filter_cnt)));
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__state) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__state))) {
        VL_COV_TOGGLE_CHG_ST_I(4, vlSymsp->__Vcoverage + 2308, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__state, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__state);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__state 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__state;
    }
    vlSelfRef.mnist_cnn_top__DOT__fsm_state = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__state;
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
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__fc_requant_shift_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_requant_shift_w))) {
        VL_COV_TOGGLE_CHG_ST_I(2, vlSymsp->__Vcoverage + 1374, vlSelfRef.mnist_cnn_top__DOT__fc_requant_shift_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_requant_shift_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fc_requant_shift_w 
            = vlSelfRef.mnist_cnn_top__DOT__fc_requant_shift_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__requant_shift 
        = vlSelfRef.mnist_cnn_top__DOT__fc_requant_shift_w;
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
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__act_wr_en_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_wr_en_w))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 460, vlSelfRef.mnist_cnn_top__DOT__act_wr_en_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_wr_en_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_wr_en_w 
            = vlSelfRef.mnist_cnn_top__DOT__act_wr_en_w;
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
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__bias_addr_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__bias_addr_w))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 558, vlSelfRef.mnist_cnn_top__DOT__bias_addr_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__bias_addr_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__bias_addr_w 
            = vlSelfRef.mnist_cnn_top__DOT__bias_addr_w;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__conv_bias_addr_0_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_bias_addr_0_w))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 390, vlSelfRef.mnist_cnn_top__DOT__conv_bias_addr_0_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_bias_addr_0_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_bias_addr_0_w 
            = vlSelfRef.mnist_cnn_top__DOT__conv_bias_addr_0_w;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__act_wr_bank_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_wr_bank_w))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 462, vlSelfRef.mnist_cnn_top__DOT__act_wr_bank_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_wr_bank_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__act_wr_bank_w 
            = vlSelfRef.mnist_cnn_top__DOT__act_wr_bank_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__pool_wr_bank = vlSelfRef.mnist_cnn_top__DOT__act_wr_bank_w;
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
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__requant_shift) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__requant_shift))) {
        VL_COV_TOGGLE_CHG_ST_I(2, vlSymsp->__Vcoverage + 7476, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__requant_shift, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__requant_shift);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__requant_shift 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__requant_shift;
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
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_wr_bank) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_bank))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1124, vlSelfRef.mnist_cnn_top__DOT__pool_wr_bank, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_bank);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_wr_bank 
            = vlSelfRef.mnist_cnn_top__DOT__pool_wr_bank;
    }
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
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__in_fc) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__in_fc))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1038, vlSelfRef.mnist_cnn_top__DOT__in_fc, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__in_fc);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__in_fc 
            = vlSelfRef.mnist_cnn_top__DOT__in_fc;
    }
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
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__bias_rom_addr_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__bias_rom_addr_w))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1074, vlSelfRef.mnist_cnn_top__DOT__bias_rom_addr_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__bias_rom_addr_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__bias_rom_addr_w 
            = vlSelfRef.mnist_cnn_top__DOT__bias_rom_addr_w;
    }
}

void Vtop___024root___nba_sequent__TOP__15(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__15\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__data_out 
        = ((0xa1U >= (IData)(vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__addr))
            ? vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__mem
           [vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__addr]
            : 0U);
    if ((vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__data_out 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__data_out)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 2912, vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__data_out, vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__data_out);
        vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__data_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__data_out;
    }
    vlSelfRef.mnist_cnn_top__DOT__bias_data_w = vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__data_out;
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
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__bias_0 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__bias_0)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 7900, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__bias_0, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__bias_0);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__bias_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__bias_0;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__bias 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__bias_0;
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 8334, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__bias, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__bias);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__bias;
    }
}

void Vtop___024root___nba_sequent__TOP__16(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__16\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.mnist_cnn_top__DOT__act_rd_data_w = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_data;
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
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_3) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__in_3))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7096, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_3, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__in_3);
        vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__in_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_3;
    }
}

void Vtop___024root___nba_sequent__TOP__17(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__17\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clear 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clear;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__en 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__en;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clear 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clear;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__en 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__en;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clear 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clear;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__en 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__en;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_in 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_in_0;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clear 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clear;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__weight 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__weight_0;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__activation 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__act_0;
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__en 
        = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__en;
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_done 
        = vlSelfRef.mnist_cnn_top__DOT__fc_done_w;
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_out_acc 
        = vlSelfRef.mnist_cnn_top__DOT__fc_out_acc_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8736, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clear;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8734, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__en);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9076, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clear;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9074, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__en);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9416, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clear;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9414, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__en);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_in) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_in))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8300, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_in, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_in);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_in 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_in;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8298, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clear);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clear;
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
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8296, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__en);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_done) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_done))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1818, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_done, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_done);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_done 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_done;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_out_acc 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_out_acc)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 1988, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_out_acc, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_out_acc);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_out_acc 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_out_acc;
    }
}

void Vtop___024root___nba_sequent__TOP__18(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__18\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__valid_in 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_0;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__clear 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clear;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__bias 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_0;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__weight 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_0;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__activation 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_0;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__en 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__en;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__valid_in 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_1;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__clear 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clear;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__bias 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_1;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__weight 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_1;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__activation 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_1;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__en 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__en;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__valid_in 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_2;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__clear 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clear;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__bias 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_2;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__weight 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_2;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__activation 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_2;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__en 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__en;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__valid_in 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__valid_in_3;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__clear 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__clear;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__bias 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__bias_3;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__weight 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__weight_3;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__activation 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__act_3;
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__en 
        = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__en;
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_3 
        = vlSelfRef.mnist_cnn_top__DOT__conv_out_3_w;
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_2 
        = vlSelfRef.mnist_cnn_top__DOT__conv_out_2_w;
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_1 
        = vlSelfRef.mnist_cnn_top__DOT__conv_out_1_w;
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_0 
        = vlSelfRef.mnist_cnn_top__DOT__conv_out_0_w;
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_done 
        = vlSelfRef.mnist_cnn_top__DOT__conv_done_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__valid_in) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_in))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5304, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__valid_in, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_in);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_in 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__valid_in;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5302, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 5338, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__bias, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__bias);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__bias;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__weight) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__weight))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 5306, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__weight, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__weight);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__weight 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__weight;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__activation) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__activation))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 5322, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__activation, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__activation);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__activation 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__activation;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5300, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__en);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u0__DOT__en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__valid_in) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__valid_in))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5742, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__valid_in, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__valid_in);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__valid_in 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__valid_in;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5740, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 5776, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__bias, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__bias);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__bias;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__weight) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__weight))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 5744, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__weight, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__weight);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__weight 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__weight;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__activation) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__activation))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 5760, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__activation, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__activation);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__activation 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__activation;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 5738, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__en);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u1__DOT__en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__valid_in) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__valid_in))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6180, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__valid_in, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__valid_in);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__valid_in 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__valid_in;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6178, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 6214, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__bias, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__bias);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__bias;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__weight) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__weight))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 6182, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__weight, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__weight);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__weight 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__weight;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__activation) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__activation))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 6198, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__activation, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__activation);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__activation 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__activation;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6176, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__en);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u2__DOT__en;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__valid_in) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__valid_in))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6618, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__valid_in, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__valid_in);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__valid_in 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__valid_in;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__clear) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clear))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6616, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clear);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__clear;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__bias 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__bias)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 6652, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__bias, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__bias);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__bias;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__weight) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__weight))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 6620, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__weight, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__weight);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__weight 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__weight;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__activation) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__activation))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 6636, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__activation, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__activation);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__activation 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__activation;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__en) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__en))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 6614, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__en);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__u_mac_array__DOT__u3__DOT__en;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_3 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_3)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 2244, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_3, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_3);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_3 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_3;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_2 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_2)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 2180, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_2, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_2);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_2 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_2;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_1 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_1)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 2116, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_1, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_1);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_1 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_1;
    }
    if ((vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_0 
         ^ vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_0)) {
        VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 2052, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_0, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_0);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_out_0 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_out_0;
    }
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_done) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_done))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1616, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_done, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_done);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__conv_done 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__conv_done;
    }
}

void Vtop___024root___nba_sequent__TOP__19(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__19\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__start 
        = vlSelfRef.mnist_cnn_top__DOT__ctrl_start;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__start) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__start))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1612, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__start, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__start);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__start 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__start;
    }
}

void Vtop___024root___nba_sequent__TOP__20(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__20\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_done 
        = vlSelfRef.mnist_cnn_top__DOT__pool_done_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_done) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_done))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1814, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_done, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_done);
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_done 
            = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_done;
    }
}

void Vtop___024root___nba_comb__TOP__0(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_comb__TOP__0\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.mnist_cnn_top__DOT__fb_wr_en = ((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_r) 
                                              | (IData)(vlSelfRef.mnist_cnn_top__DOT__act_wr_en_w));
    if (vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_r) {
        vlSelfRef.mnist_cnn_top__DOT__fb_wr_addr = vlSelfRef.mnist_cnn_top__DOT__pool_wr_addr_r;
        vlSelfRef.mnist_cnn_top__DOT__fb_wr_bank = vlSelfRef.mnist_cnn_top__DOT__pool_wr_bank;
    } else {
        vlSelfRef.mnist_cnn_top__DOT__fb_wr_addr = vlSelfRef.mnist_cnn_top__DOT__act_wr_addr_w;
        vlSelfRef.mnist_cnn_top__DOT__fb_wr_bank = vlSelfRef.mnist_cnn_top__DOT__act_wr_bank_w;
    }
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
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__fb_wr_bank) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_bank))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1170, vlSelfRef.mnist_cnn_top__DOT__fb_wr_bank, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_bank);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_bank 
            = vlSelfRef.mnist_cnn_top__DOT__fb_wr_bank;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_bank_sel 
        = vlSelfRef.mnist_cnn_top__DOT__fb_wr_bank;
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
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_bank_sel) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_bank_sel))) {
        VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3062, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_bank_sel, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_bank_sel);
        vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_bank_sel 
            = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_bank_sel;
    }
}

void Vtop___024root___nba_comb__TOP__1(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_comb__TOP__1\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.mnist_cnn_top__DOT__weight_rom_addr_w 
        = ((IData)(vlSelfRef.mnist_cnn_top__DOT__in_fc)
            ? (IData)(vlSelfRef.mnist_cnn_top__DOT__fc_rom_addr_w)
            : (IData)(vlSelfRef.mnist_cnn_top__DOT__conv_rom_addr_w));
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__weight_rom_addr_w) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__weight_rom_addr_w))) {
        VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 1040, vlSelfRef.mnist_cnn_top__DOT__weight_rom_addr_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__weight_rom_addr_w);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__weight_rom_addr_w 
            = vlSelfRef.mnist_cnn_top__DOT__weight_rom_addr_w;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__addr 
        = vlSelfRef.mnist_cnn_top__DOT__weight_rom_addr_w;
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
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__data_out) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT____Vtogcov__data_out))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 2878, vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__data_out, vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT____Vtogcov__data_out);
        vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT____Vtogcov__data_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__data_out;
    }
    vlSelfRef.mnist_cnn_top__DOT__weight_data_w = vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__data_out;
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
}

void Vtop___024root___nba_sequent__TOP__21(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_sequent__TOP__21\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__addr 
        = vlSelfRef.mnist_cnn_top__DOT__bias_rom_addr_w;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__addr) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__addr))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 2896, vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__addr, vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__addr);
        vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__addr 
            = vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__addr;
    }
}

void Vtop___024root___nba_comb__TOP__2(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_comb__TOP__2\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.mnist_cnn_top__DOT__conv_act_in = ((IData)(vlSelfRef.mnist_cnn_top__DOT__in_conv2)
                                                  ? (IData)(vlSelfRef.mnist_cnn_top__DOT__act_rd_data_w)
                                                  : (IData)(vlSelfRef.mnist_cnn_top__DOT__img_rd_data_w));
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__conv_act_in) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_act_in))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1216, vlSelfRef.mnist_cnn_top__DOT__conv_act_in, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_act_in);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_act_in 
            = vlSelfRef.mnist_cnn_top__DOT__conv_act_in;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__act_in 
        = vlSelfRef.mnist_cnn_top__DOT__conv_act_in;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__act_in) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__act_in))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 3158, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__act_in, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__act_in);
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__act_in 
            = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__act_in;
    }
}

void Vtop___024root___nba_comb__TOP__3(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_comb__TOP__3\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_mux 
        = ((0U == (3U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_cnt)))
            ? (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_0)
            : ((1U == (3U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_cnt)))
                ? (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_1)
                : ((2U == (3U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_cnt)))
                    ? (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_2)
                    : (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_3))));
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_mux) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_mux))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7824, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_mux, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_mux);
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_mux 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_mux;
    }
}

void Vtop___024root___nba_comb__TOP__4(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_comb__TOP__4\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_23 
        = (VL_GTS_III(8, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_2), (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_3))
            ? (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_2)
            : (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_3));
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
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_out) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__max_out))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7112, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_out, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__max_out);
        vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__max_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_out;
    }
    vlSelfRef.mnist_cnn_top__DOT__pool_max_out = vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_out;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_max_out) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_max_out))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1152, vlSelfRef.mnist_cnn_top__DOT__pool_max_out, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_max_out);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_max_out 
            = vlSelfRef.mnist_cnn_top__DOT__pool_max_out;
    }
}

void Vtop___024root___nba_comb__TOP__5(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___nba_comb__TOP__5\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.mnist_cnn_top__DOT__fb_wr_data = ((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_r)
                                                 ? (IData)(vlSelfRef.mnist_cnn_top__DOT__pool_max_out)
                                                 : (IData)(vlSelfRef.mnist_cnn_top__DOT__act_wr_data_w));
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__fb_wr_data) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_data))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1198, vlSelfRef.mnist_cnn_top__DOT__fb_wr_data, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_data);
        vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_data 
            = vlSelfRef.mnist_cnn_top__DOT__fb_wr_data;
    }
    vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_data 
        = vlSelfRef.mnist_cnn_top__DOT__fb_wr_data;
    if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_data) 
         ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_data))) {
        VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 3090, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_data, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_data);
        vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_data 
            = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_data;
    }
}

void Vtop___024root___eval_nba(Vtop___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_nba\n"); );
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*7:0*/ __Vinline__nba_sequent__TOP__0___VdlyVal__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0;
    __Vinline__nba_sequent__TOP__0___VdlyVal__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0 = 0;
    SData/*9:0*/ __Vinline__nba_sequent__TOP__0___VdlyDim0__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0;
    __Vinline__nba_sequent__TOP__0___VdlyDim0__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vinline__nba_sequent__TOP__0___VdlySet__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0;
    __Vinline__nba_sequent__TOP__0___VdlySet__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0 = 0;
    CData/*7:0*/ __Vinline__nba_sequent__TOP__1___VdlyVal__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0;
    __Vinline__nba_sequent__TOP__1___VdlyVal__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0 = 0;
    SData/*12:0*/ __Vinline__nba_sequent__TOP__1___VdlyDim0__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0;
    __Vinline__nba_sequent__TOP__1___VdlyDim0__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0 = 0;
    CData/*0:0*/ __Vinline__nba_sequent__TOP__1___VdlySet__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0;
    __Vinline__nba_sequent__TOP__1___VdlySet__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0 = 0;
    CData/*7:0*/ __Vinline__nba_sequent__TOP__1___VdlyVal__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0;
    __Vinline__nba_sequent__TOP__1___VdlyVal__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0 = 0;
    SData/*12:0*/ __Vinline__nba_sequent__TOP__1___VdlyDim0__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0;
    __Vinline__nba_sequent__TOP__1___VdlyDim0__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0 = 0;
    CData/*0:0*/ __Vinline__nba_sequent__TOP__1___VdlySet__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0;
    __Vinline__nba_sequent__TOP__1___VdlySet__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0 = 0;
    // Body
    if ((0x0000000000000010ULL & vlSelfRef.__VnbaTriggered[0U])) {
        __Vinline__nba_sequent__TOP__0___VdlySet__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0 = 0U;
        if ((1U & (~ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rst)))) {
            if (vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__wr_en) {
                vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vlvbound_h7fcd0403__0 
                    = vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__wr_data;
                if ((0x030fU >= (IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__wr_addr))) {
                    __Vinline__nba_sequent__TOP__0___VdlyVal__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0 
                        = vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vlvbound_h7fcd0403__0;
                    __Vinline__nba_sequent__TOP__0___VdlyDim0__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0 
                        = vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__wr_addr;
                    __Vinline__nba_sequent__TOP__0___VdlySet__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0 = 1U;
                }
            }
        }
        if (vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rst) {
            vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_data = 0U;
        } else if (vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_en) {
            vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_data 
                = ((0x030fU >= (IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_addr))
                    ? vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__mem
                   [vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_addr]
                    : 0U);
        }
        if (__Vinline__nba_sequent__TOP__0___VdlySet__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0) {
            vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__mem[__Vinline__nba_sequent__TOP__0___VdlyDim0__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0] 
                = __Vinline__nba_sequent__TOP__0___VdlyVal__mnist_cnn_top__DOT__u_img_buf__DOT__mem__v0;
        }
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_data) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__rd_data))) {
            VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 3040, vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_data, vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__rd_data);
            vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT____Vtogcov__rd_data 
                = vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_data;
        }
        vlSelfRef.mnist_cnn_top__DOT__img_rd_data_w 
            = vlSelfRef.mnist_cnn_top__DOT__u_img_buf__DOT__rd_data;
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__img_rd_data_w) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_rd_data_w))) {
            VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1090, vlSelfRef.mnist_cnn_top__DOT__img_rd_data_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_rd_data_w);
            vlSelfRef.mnist_cnn_top__DOT____Vtogcov__img_rd_data_w 
                = vlSelfRef.mnist_cnn_top__DOT__img_rd_data_w;
        }
    }
    if ((0x0000000000000020ULL & vlSelfRef.__VnbaTriggered[0U])) {
        __Vinline__nba_sequent__TOP__1___VdlySet__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0 = 0U;
        __Vinline__nba_sequent__TOP__1___VdlySet__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0 = 0U;
        if ((1U & (~ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rst)))) {
            if (vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_en) {
                if (vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_bank_sel) {
                    __Vinline__nba_sequent__TOP__1___VdlyVal__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0 
                        = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_data;
                    __Vinline__nba_sequent__TOP__1___VdlyDim0__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0 
                        = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_addr;
                    __Vinline__nba_sequent__TOP__1___VdlySet__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0 = 1U;
                }
                if ((1U & (~ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_bank_sel)))) {
                    __Vinline__nba_sequent__TOP__1___VdlyVal__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0 
                        = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_data;
                    __Vinline__nba_sequent__TOP__1___VdlyDim0__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0 
                        = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_addr;
                    __Vinline__nba_sequent__TOP__1___VdlySet__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0 = 1U;
                }
            }
        }
        if (vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rst) {
            vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_data = 0U;
        } else if (vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_en) {
            vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_data 
                = ((IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_bank_sel)
                    ? vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__bank1
                   [vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_addr]
                    : vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__bank0
                   [vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_addr]);
        }
        if (__Vinline__nba_sequent__TOP__1___VdlySet__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0) {
            vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__bank1[__Vinline__nba_sequent__TOP__1___VdlyDim0__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0] 
                = __Vinline__nba_sequent__TOP__1___VdlyVal__mnist_cnn_top__DOT__u_feat_buf__DOT__bank1__v0;
        }
        if (__Vinline__nba_sequent__TOP__1___VdlySet__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0) {
            vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__bank0[__Vinline__nba_sequent__TOP__1___VdlyDim0__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0] 
                = __Vinline__nba_sequent__TOP__1___VdlyVal__mnist_cnn_top__DOT__u_feat_buf__DOT__bank0__v0;
        }
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_data) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rd_data))) {
            VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 3136, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_data, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rd_data);
            vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__rd_data 
                = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_data;
        }
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered[0U])) {
        Vtop___024root___nba_sequent__TOP__2(vlSelf);
    }
    if ((0x0000000000008000ULL & vlSelfRef.__VnbaTriggered[0U])) {
        Vtop___024root___nba_sequent__TOP__3(vlSelf);
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
        Vtop___024root___nba_sequent__TOP__4(vlSelf);
    }
    if ((0x0000000000000040ULL & vlSelfRef.__VnbaTriggered[0U])) {
        Vtop___024root___nba_sequent__TOP__5(vlSelf);
    }
    if ((0x00000000000c0000ULL & vlSelfRef.__VnbaTriggered[0U])) {
        Vtop___024root___nba_sequent__TOP__6(vlSelf);
    }
    if ((0x0000000000300000ULL & vlSelfRef.__VnbaTriggered[0U])) {
        Vtop___024root___nba_sequent__TOP__7(vlSelf);
    }
    if ((0x0000000000c00000ULL & vlSelfRef.__VnbaTriggered[0U])) {
        Vtop___024root___nba_sequent__TOP__8(vlSelf);
    }
    if ((0x0000000000000180ULL & vlSelfRef.__VnbaTriggered[0U])) {
        Vtop___024root___nba_sequent__TOP__9(vlSelf);
    }
    if ((0x0000000000000600ULL & vlSelfRef.__VnbaTriggered[0U])) {
        Vtop___024root___nba_sequent__TOP__10(vlSelf);
    }
    if ((0x0000000000001800ULL & vlSelfRef.__VnbaTriggered[0U])) {
        Vtop___024root___nba_sequent__TOP__11(vlSelf);
    }
    if ((0x0000000000006000ULL & vlSelfRef.__VnbaTriggered[0U])) {
        Vtop___024root___nba_sequent__TOP__12(vlSelf);
    }
    if ((0x0000000000030000ULL & vlSelfRef.__VnbaTriggered[0U])) {
        Vtop___024root___nba_sequent__TOP__13(vlSelf);
    }
    if ((4ULL & vlSelfRef.__VnbaTriggered[0U])) {
        Vtop___024root___nba_sequent__TOP__14(vlSelf);
    }
    if ((8ULL & vlSelfRef.__VnbaTriggered[0U])) {
        vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__data_out 
            = ((0xa1U >= (IData)(vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__addr))
                ? vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__mem
               [vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__addr]
                : 0U);
        if ((vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__data_out 
             ^ vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__data_out)) {
            VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 2912, vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__data_out, vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__data_out);
            vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__data_out 
                = vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__data_out;
        }
        vlSelfRef.mnist_cnn_top__DOT__bias_data_w = vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__data_out;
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
        if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__bias_0 
             ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__bias_0)) {
            VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 7900, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__bias_0, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__bias_0);
            vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT____Vtogcov__bias_0 
                = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__bias_0;
        }
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__bias 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__bias_0;
        if ((vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__bias 
             ^ vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__bias)) {
            VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 8334, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__bias, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__bias);
            vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__bias 
                = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__bias;
        }
    }
    if ((0x0000000000000020ULL & vlSelfRef.__VnbaTriggered[0U])) {
        vlSelfRef.mnist_cnn_top__DOT__act_rd_data_w 
            = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__rd_data;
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
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_3) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__in_3))) {
            VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7096, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_3, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__in_3);
            vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__in_3 
                = vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_3;
        }
    }
    if ((0x0000000000008000ULL & vlSelfRef.__VnbaTriggered[0U])) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clear;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__en;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clear;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__en;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clear;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__en;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_in 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__valid_in_0;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clear 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__clear;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__weight 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__weight_0;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__activation 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__act_0;
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__en 
            = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__en;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_done 
            = vlSelfRef.mnist_cnn_top__DOT__fc_done_w;
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_out_acc 
            = vlSelfRef.mnist_cnn_top__DOT__fc_out_acc_w;
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clear) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clear))) {
            VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8736, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clear);
            vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__clear 
                = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__clear;
        }
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__en) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__en))) {
            VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8734, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__en);
            vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT____Vtogcov__en 
                = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u1__DOT__en;
        }
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clear) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clear))) {
            VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9076, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clear);
            vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__clear 
                = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__clear;
        }
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__en) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__en))) {
            VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9074, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__en);
            vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT____Vtogcov__en 
                = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u2__DOT__en;
        }
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clear) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clear))) {
            VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9416, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clear);
            vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__clear 
                = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__clear;
        }
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__en) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__en))) {
            VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 9414, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__en);
            vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT____Vtogcov__en 
                = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u3__DOT__en;
        }
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_in) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_in))) {
            VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8300, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_in, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_in);
            vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__valid_in 
                = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__valid_in;
        }
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clear) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clear))) {
            VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8298, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clear, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clear);
            vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__clear 
                = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__clear;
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
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__en) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__en))) {
            VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 8296, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__en, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__en);
            vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT____Vtogcov__en 
                = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__u_mac_array__DOT__u0__DOT__en;
        }
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_done) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_done))) {
            VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1818, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_done, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_done);
            vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_done 
                = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_done;
        }
        if ((vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_out_acc 
             ^ vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_out_acc)) {
            VL_COV_TOGGLE_CHG_ST_I(32, vlSymsp->__Vcoverage + 1988, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_out_acc, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_out_acc);
            vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__fc_out_acc 
                = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__fc_out_acc;
        }
    }
    if ((0x0000000000000040ULL & vlSelfRef.__VnbaTriggered[0U])) {
        Vtop___024root___nba_sequent__TOP__18(vlSelf);
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered[0U])) {
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__start 
            = vlSelfRef.mnist_cnn_top__DOT__ctrl_start;
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__start) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__start))) {
            VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1612, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__start, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__start);
            vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__start 
                = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__start;
        }
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
        vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_done 
            = vlSelfRef.mnist_cnn_top__DOT__pool_done_w;
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_done) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_done))) {
            VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1814, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_done, vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_done);
            vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT____Vtogcov__pool_done 
                = vlSelfRef.mnist_cnn_top__DOT__u_fsm__DOT__pool_done;
        }
    }
    if ((5ULL & vlSelfRef.__VnbaTriggered[0U])) {
        vlSelfRef.mnist_cnn_top__DOT__fb_wr_en = ((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_r) 
                                                  | (IData)(vlSelfRef.mnist_cnn_top__DOT__act_wr_en_w));
        if (vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_r) {
            vlSelfRef.mnist_cnn_top__DOT__fb_wr_addr 
                = vlSelfRef.mnist_cnn_top__DOT__pool_wr_addr_r;
            vlSelfRef.mnist_cnn_top__DOT__fb_wr_bank 
                = vlSelfRef.mnist_cnn_top__DOT__pool_wr_bank;
        } else {
            vlSelfRef.mnist_cnn_top__DOT__fb_wr_addr 
                = vlSelfRef.mnist_cnn_top__DOT__act_wr_addr_w;
            vlSelfRef.mnist_cnn_top__DOT__fb_wr_bank 
                = vlSelfRef.mnist_cnn_top__DOT__act_wr_bank_w;
        }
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
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__fb_wr_bank) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_bank))) {
            VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 1170, vlSelfRef.mnist_cnn_top__DOT__fb_wr_bank, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_bank);
            vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_bank 
                = vlSelfRef.mnist_cnn_top__DOT__fb_wr_bank;
        }
        vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_bank_sel 
            = vlSelfRef.mnist_cnn_top__DOT__fb_wr_bank;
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
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_bank_sel) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_bank_sel))) {
            VL_COV_TOGGLE_CHG_ST_I(1, vlSymsp->__Vcoverage + 3062, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_bank_sel, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_bank_sel);
            vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_bank_sel 
                = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_bank_sel;
        }
    }
    if ((0x0000000000008044ULL & vlSelfRef.__VnbaTriggered[0U])) {
        vlSelfRef.mnist_cnn_top__DOT__weight_rom_addr_w 
            = ((IData)(vlSelfRef.mnist_cnn_top__DOT__in_fc)
                ? (IData)(vlSelfRef.mnist_cnn_top__DOT__fc_rom_addr_w)
                : (IData)(vlSelfRef.mnist_cnn_top__DOT__conv_rom_addr_w));
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__weight_rom_addr_w) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__weight_rom_addr_w))) {
            VL_COV_TOGGLE_CHG_ST_I(16, vlSymsp->__Vcoverage + 1040, vlSelfRef.mnist_cnn_top__DOT__weight_rom_addr_w, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__weight_rom_addr_w);
            vlSelfRef.mnist_cnn_top__DOT____Vtogcov__weight_rom_addr_w 
                = vlSelfRef.mnist_cnn_top__DOT__weight_rom_addr_w;
        }
        vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__addr 
            = vlSelfRef.mnist_cnn_top__DOT__weight_rom_addr_w;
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
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__data_out) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT____Vtogcov__data_out))) {
            VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 2878, vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__data_out, vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT____Vtogcov__data_out);
            vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT____Vtogcov__data_out 
                = vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__data_out;
        }
        vlSelfRef.mnist_cnn_top__DOT__weight_data_w 
            = vlSelfRef.mnist_cnn_top__DOT__u_weight_rom__DOT__data_out;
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
    }
    if ((4ULL & vlSelfRef.__VnbaTriggered[0U])) {
        vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__addr 
            = vlSelfRef.mnist_cnn_top__DOT__bias_rom_addr_w;
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__addr) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__addr))) {
            VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 2896, vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__addr, vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__addr);
            vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT____Vtogcov__addr 
                = vlSelfRef.mnist_cnn_top__DOT__u_bias_rom__DOT__addr;
        }
    }
    if ((0x0000000000000034ULL & vlSelfRef.__VnbaTriggered[0U])) {
        vlSelfRef.mnist_cnn_top__DOT__conv_act_in = 
            ((IData)(vlSelfRef.mnist_cnn_top__DOT__in_conv2)
              ? (IData)(vlSelfRef.mnist_cnn_top__DOT__act_rd_data_w)
              : (IData)(vlSelfRef.mnist_cnn_top__DOT__img_rd_data_w));
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__conv_act_in) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_act_in))) {
            VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1216, vlSelfRef.mnist_cnn_top__DOT__conv_act_in, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_act_in);
            vlSelfRef.mnist_cnn_top__DOT____Vtogcov__conv_act_in 
                = vlSelfRef.mnist_cnn_top__DOT__conv_act_in;
        }
        vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__act_in 
            = vlSelfRef.mnist_cnn_top__DOT__conv_act_in;
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__act_in) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__act_in))) {
            VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 3158, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__act_in, vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__act_in);
            vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT____Vtogcov__act_in 
                = vlSelfRef.mnist_cnn_top__DOT__u_conv__DOT__act_in;
        }
    }
    if ((0x0000000000008020ULL & vlSelfRef.__VnbaTriggered[0U])) {
        vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_mux 
            = ((0U == (3U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_cnt)))
                ? (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_0)
                : ((1U == (3U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_cnt)))
                    ? (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_1)
                    : ((2U == (3U & (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__mac_cnt)))
                        ? (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_2)
                        : (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_in_3))));
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_mux) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_mux))) {
            VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7824, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_mux, vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_mux);
            vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT____Vtogcov__act_mux 
                = vlSelfRef.mnist_cnn_top__DOT__u_fc__DOT__act_mux;
        }
    }
    if ((0x0000000000000021ULL & vlSelfRef.__VnbaTriggered[0U])) {
        vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_23 
            = (VL_GTS_III(8, (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_2), (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_3))
                ? (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_2)
                : (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__in_3));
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
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_out) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__max_out))) {
            VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 7112, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_out, vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__max_out);
            vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT____Vtogcov__max_out 
                = vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_out;
        }
        vlSelfRef.mnist_cnn_top__DOT__pool_max_out 
            = vlSelfRef.mnist_cnn_top__DOT__u_max_pool__DOT__max_out;
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_max_out) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_max_out))) {
            VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1152, vlSelfRef.mnist_cnn_top__DOT__pool_max_out, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_max_out);
            vlSelfRef.mnist_cnn_top__DOT____Vtogcov__pool_max_out 
                = vlSelfRef.mnist_cnn_top__DOT__pool_max_out;
        }
    }
    if ((0x0000000000000025ULL & vlSelfRef.__VnbaTriggered[0U])) {
        vlSelfRef.mnist_cnn_top__DOT__fb_wr_data = 
            ((IData)(vlSelfRef.mnist_cnn_top__DOT__pool_wr_en_r)
              ? (IData)(vlSelfRef.mnist_cnn_top__DOT__pool_max_out)
              : (IData)(vlSelfRef.mnist_cnn_top__DOT__act_wr_data_w));
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__fb_wr_data) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_data))) {
            VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 1198, vlSelfRef.mnist_cnn_top__DOT__fb_wr_data, vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_data);
            vlSelfRef.mnist_cnn_top__DOT____Vtogcov__fb_wr_data 
                = vlSelfRef.mnist_cnn_top__DOT__fb_wr_data;
        }
        vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_data 
            = vlSelfRef.mnist_cnn_top__DOT__fb_wr_data;
        if (((IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_data) 
             ^ (IData)(vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_data))) {
            VL_COV_TOGGLE_CHG_ST_I(8, vlSymsp->__Vcoverage + 3090, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_data, vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_data);
            vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT____Vtogcov__wr_data 
                = vlSelfRef.mnist_cnn_top__DOT__u_feat_buf__DOT__wr_data;
        }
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
            VL_FATAL_MT("/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 5, "", "DIDNOTCONVERGE: Input combinational region did not converge after '--converge-limit' of 10000 tries");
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
            VL_FATAL_MT("/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 5, "", "DIDNOTCONVERGE: NBA region did not converge after '--converge-limit' of 10000 tries");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        vlSelfRef.__VactIterCount = 0U;
        do {
            if (VL_UNLIKELY(((0x00002710U < vlSelfRef.__VactIterCount)))) {
#ifdef VL_DEBUG
                Vtop___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
                VL_FATAL_MT("/home/ak_4682/mnist_cnn_asic/sim_top/../rtl/top/mnist_cnn_top.v", 5, "", "DIDNOTCONVERGE: Active region did not converge after '--converge-limit' of 10000 tries");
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
}
#endif  // VL_DEBUG
