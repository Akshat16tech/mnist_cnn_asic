// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtop.h for the primary calling header

#include "Vtop__pch.h"

// Parameter definitions for Vtop___024root
constexpr CData/*3:0*/ Vtop___024root::mnist_cnn_top__DOT__u_fsm__DOT__ST_IDLE;
constexpr CData/*3:0*/ Vtop___024root::mnist_cnn_top__DOT__u_fsm__DOT__ST_LOAD;
constexpr CData/*3:0*/ Vtop___024root::mnist_cnn_top__DOT__u_fsm__DOT__ST_CONV1;
constexpr CData/*3:0*/ Vtop___024root::mnist_cnn_top__DOT__u_fsm__DOT__ST_POOL1;
constexpr CData/*3:0*/ Vtop___024root::mnist_cnn_top__DOT__u_fsm__DOT__ST_CONV2;
constexpr CData/*3:0*/ Vtop___024root::mnist_cnn_top__DOT__u_fsm__DOT__ST_POOL2;
constexpr CData/*3:0*/ Vtop___024root::mnist_cnn_top__DOT__u_fsm__DOT__ST_FC1;
constexpr CData/*3:0*/ Vtop___024root::mnist_cnn_top__DOT__u_fsm__DOT__ST_FC2;
constexpr CData/*3:0*/ Vtop___024root::mnist_cnn_top__DOT__u_fsm__DOT__ST_ARGMAX;
constexpr CData/*3:0*/ Vtop___024root::mnist_cnn_top__DOT__u_fsm__DOT__ST_DONE;
constexpr CData/*1:0*/ Vtop___024root::mnist_cnn_top__DOT__u_fsm__DOT__SUB_START;
constexpr CData/*1:0*/ Vtop___024root::mnist_cnn_top__DOT__u_fsm__DOT__SUB_WAIT;
constexpr CData/*1:0*/ Vtop___024root::mnist_cnn_top__DOT__u_fsm__DOT__SUB_NEXT;
constexpr CData/*1:0*/ Vtop___024root::mnist_cnn_top__DOT__u_fsm__DOT__SUB_WRITE4;
constexpr CData/*2:0*/ Vtop___024root::mnist_cnn_top__DOT__u_conv__DOT__IDLE;
constexpr CData/*2:0*/ Vtop___024root::mnist_cnn_top__DOT__u_conv__DOT__CLEAR;
constexpr CData/*2:0*/ Vtop___024root::mnist_cnn_top__DOT__u_conv__DOT__ADDR0;
constexpr CData/*2:0*/ Vtop___024root::mnist_cnn_top__DOT__u_conv__DOT__ADDR1;
constexpr CData/*2:0*/ Vtop___024root::mnist_cnn_top__DOT__u_conv__DOT__RUN;
constexpr CData/*2:0*/ Vtop___024root::mnist_cnn_top__DOT__u_conv__DOT__FLUSH;
constexpr CData/*2:0*/ Vtop___024root::mnist_cnn_top__DOT__u_conv__DOT__DONE_OUT;
constexpr CData/*2:0*/ Vtop___024root::mnist_cnn_top__DOT__u_fc__DOT__IDLE;
constexpr CData/*2:0*/ Vtop___024root::mnist_cnn_top__DOT__u_fc__DOT__PRELOAD;
constexpr CData/*2:0*/ Vtop___024root::mnist_cnn_top__DOT__u_fc__DOT__RUN;
constexpr CData/*2:0*/ Vtop___024root::mnist_cnn_top__DOT__u_fc__DOT__LASTMAC;
constexpr CData/*2:0*/ Vtop___024root::mnist_cnn_top__DOT__u_fc__DOT__FLUSH;
constexpr CData/*2:0*/ Vtop___024root::mnist_cnn_top__DOT__u_fc__DOT__DONE_S;
constexpr CData/*2:0*/ Vtop___024root::mnist_cnn_top__DOT__u_fc__DOT__CLEAR;
constexpr IData/*31:0*/ Vtop___024root::mnist_cnn_top__DOT__u_conv__DOT__NUM_IN_CH;
constexpr IData/*31:0*/ Vtop___024root::mnist_cnn_top__DOT__u_conv__DOT__KERNEL;
constexpr IData/*31:0*/ Vtop___024root::mnist_cnn_top__DOT__u_conv__DOT__TOTAL;
constexpr IData/*31:0*/ Vtop___024root::mnist_cnn_top__DOT__u_max_pool__DOT__DATA_WIDTH;


void Vtop___024root___ctor_var_reset(Vtop___024root* vlSelf);

Vtop___024root::Vtop___024root(Vtop__Syms* symsp, const char* namep)
 {
    vlSymsp = symsp;
    vlNamep = strdup(namep);
    // Reset structure values
    Vtop___024root___ctor_var_reset(this);
}

void Vtop___024root___configure_coverage(Vtop___024root* vlSelf, bool first);

void Vtop___024root::__Vconfigure(bool first) {
    (void)first;  // Prevent unused variable warning
    Vtop___024root___configure_coverage(this, first);
}

Vtop___024root::~Vtop___024root() {
    VL_DO_DANGLING(std::free(const_cast<char*>(vlNamep)), vlNamep);
}

// Coverage
void Vtop___024root::__vlCoverInsert(uint32_t* countp, bool enable, const char* filenamep, int lineno, int column,
    const char* hierp, const char* pagep, const char* commentp, const char* linescovp,
    const char* fsmVarp, const char* fsmFromp, const char* fsmTop, const char* fsmTagp) {
    uint32_t* count32p = countp;
    static uint32_t fake_zero_count = 0;
    std::string fullhier = std::string{vlNamep} + hierp;
    if (!fullhier.empty() && fullhier[0] == '.') fullhier = fullhier.substr(1);
    if (!enable) count32p = &fake_zero_count;
    *count32p = 0;
    VL_COVER_INSERT(vlSymsp->_vm_contextp__->coveragep(), vlNamep, count32p,  "filename",filenamep,  "lineno",lineno,  "column",column,
        "hier",fullhier.c_str(),  "page",pagep,  "comment",commentp,  (linescovp[0] ? "linescov" : ""), linescovp,  (fsmVarp[0] ? "fsm_var" : ""), fsmVarp,  (fsmFromp[0] ? "fsm_from" : ""), fsmFromp,  (fsmTop[0] ? "fsm_to" : ""), fsmTop,  (fsmTagp[0] ? "fsm_tag" : ""), fsmTagp);
}

// Toggle Coverage
void Vtop___024root::__vlCoverToggleInsert(int begin, int end, bool ranged, uint32_t* countp, bool enable, const char* filenamep, int lineno, int column,
    const char* hierp, const char* pagep, const char* commentp) {
    int step = (end >= begin) ? 1 : -1;
    for (int i = begin; i != end + step; i += step) {
        for (int j = 0; j < 2; j++) {
            uint32_t* count32p = countp;
            static uint32_t fake_zero_count = 0;
            std::string fullhier = std::string{vlNamep} + hierp;
            if (!fullhier.empty() && fullhier[0] == '.') fullhier = fullhier.substr(1);
            std::string commentWithIndex = commentp;
            if (ranged) commentWithIndex += '[' + std::to_string(i) + ']';
            commentWithIndex += j ? ":0->1" : ":1->0";
            if (!enable) count32p = &fake_zero_count;
            *count32p = 0;
            VL_COVER_INSERT(vlSymsp->_vm_contextp__->coveragep(), vlNamep, count32p,  "filename",filenamep,  "lineno",lineno,  "column",column,
                "hier",fullhier.c_str(),  "page",pagep,  "comment",commentWithIndex.c_str(),  "", "");
            ++countp;
        }
    }
}
