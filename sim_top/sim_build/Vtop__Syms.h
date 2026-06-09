// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VTOP__SYMS_H_
#define VERILATED_VTOP__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vtop.h"

// INCLUDE MODULE CLASSES
#include "Vtop___024root.h"

// DPI TYPES for DPI Export callbacks (Internal use)

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES) Vtop__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vtop* const __Vm_modelp;
    VlDeleter __Vm_deleter;
    bool __Vm_didInit = false;

    // MODULE INSTANCE STATE
    Vtop___024root                 TOP;

    // COVERAGE
    uint32_t __Vcoverage[9750];

    // SCOPE NAMES
    VerilatedScope* __Vscopep_TOP;
    VerilatedScope* __Vscopep_mnist_cnn_top;
    VerilatedScope* __Vscopep_mnist_cnn_top__u_axi;
    VerilatedScope* __Vscopep_mnist_cnn_top__u_bias_rom;
    VerilatedScope* __Vscopep_mnist_cnn_top__u_conv;
    VerilatedScope* __Vscopep_mnist_cnn_top__u_conv__u_mac_array;
    VerilatedScope* __Vscopep_mnist_cnn_top__u_conv__u_mac_array__u0;
    VerilatedScope* __Vscopep_mnist_cnn_top__u_conv__u_mac_array__u1;
    VerilatedScope* __Vscopep_mnist_cnn_top__u_conv__u_mac_array__u2;
    VerilatedScope* __Vscopep_mnist_cnn_top__u_conv__u_mac_array__u3;
    VerilatedScope* __Vscopep_mnist_cnn_top__u_fc;
    VerilatedScope* __Vscopep_mnist_cnn_top__u_fc__u_mac_array;
    VerilatedScope* __Vscopep_mnist_cnn_top__u_fc__u_mac_array__u0;
    VerilatedScope* __Vscopep_mnist_cnn_top__u_fc__u_mac_array__u1;
    VerilatedScope* __Vscopep_mnist_cnn_top__u_fc__u_mac_array__u2;
    VerilatedScope* __Vscopep_mnist_cnn_top__u_fc__u_mac_array__u3;
    VerilatedScope* __Vscopep_mnist_cnn_top__u_feat_buf;
    VerilatedScope* __Vscopep_mnist_cnn_top__u_fsm;
    VerilatedScope* __Vscopep_mnist_cnn_top__u_img_buf;
    VerilatedScope* __Vscopep_mnist_cnn_top__u_max_pool;
    VerilatedScope* __Vscopep_mnist_cnn_top__u_weight_rom;

    // SCOPE HIERARCHY
    VerilatedHierarchy __Vhier;

    // CONSTRUCTORS
    Vtop__Syms(VerilatedContext* contextp, const char* namep, Vtop* modelp);
    ~Vtop__Syms();

    // METHODS
    const char* name() const { return TOP.vlNamep; }
};

#endif  // guard
