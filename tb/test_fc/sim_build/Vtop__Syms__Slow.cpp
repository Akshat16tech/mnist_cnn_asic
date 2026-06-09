// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table implementation internals

#include "Vtop__pch.h"

Vtop__Syms::Vtop__Syms(VerilatedContext* contextp, const char* namep, Vtop* modelp)
    : VerilatedSyms{contextp}
    // Setup internal state of the Syms class
    , __Vm_modelp{modelp}
    // Setup top module instance
    , TOP{this, namep}
{
    // Check resources
    Verilated::stackCheck(304);
    // Setup sub module instances
    // Configure time unit / time precision
    _vm_contextp__->timeunit(-9);
    _vm_contextp__->timeprecision(-12);
    // Setup each module's pointers to their submodules
    // Setup each module's pointer back to symbol table (for public functions)
    TOP.__Vconfigure(true);
    // Setup scopes
    __Vscopep_TOP = new VerilatedScope{this, "TOP", "TOP", "<null>", 0, VerilatedScope::SCOPE_OTHER};
    __Vscopep_fc_layer = new VerilatedScope{this, "fc_layer", "fc_layer", "fc_layer", -9, VerilatedScope::SCOPE_MODULE};
    __Vscopep_fc_layer__u_mac_array = new VerilatedScope{this, "fc_layer.u_mac_array", "u_mac_array", "mac_array", -9, VerilatedScope::SCOPE_MODULE};
    __Vscopep_fc_layer__u_mac_array__u0 = new VerilatedScope{this, "fc_layer.u_mac_array.u0", "u0", "mac_unit", -9, VerilatedScope::SCOPE_MODULE};
    __Vscopep_fc_layer__u_mac_array__u1 = new VerilatedScope{this, "fc_layer.u_mac_array.u1", "u1", "mac_unit", -9, VerilatedScope::SCOPE_MODULE};
    __Vscopep_fc_layer__u_mac_array__u2 = new VerilatedScope{this, "fc_layer.u_mac_array.u2", "u2", "mac_unit", -9, VerilatedScope::SCOPE_MODULE};
    __Vscopep_fc_layer__u_mac_array__u3 = new VerilatedScope{this, "fc_layer.u_mac_array.u3", "u3", "mac_unit", -9, VerilatedScope::SCOPE_MODULE};
    // Set up scope hierarchy
    __Vhier.add(0, __Vscopep_fc_layer);
    __Vhier.add(__Vscopep_fc_layer, __Vscopep_fc_layer__u_mac_array);
    __Vhier.add(__Vscopep_fc_layer__u_mac_array, __Vscopep_fc_layer__u_mac_array__u0);
    __Vhier.add(__Vscopep_fc_layer__u_mac_array, __Vscopep_fc_layer__u_mac_array__u1);
    __Vhier.add(__Vscopep_fc_layer__u_mac_array, __Vscopep_fc_layer__u_mac_array__u2);
    __Vhier.add(__Vscopep_fc_layer__u_mac_array, __Vscopep_fc_layer__u_mac_array__u3);
    // Setup export functions - final: 0
    // Setup export functions - final: 1
    // Setup public variables
    __Vscopep_TOP->varInsert("act_in_0", &(TOP.act_in_0), false, VLVT_UINT8, VLVD_IN|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_TOP->varInsert("act_in_1", &(TOP.act_in_1), false, VLVT_UINT8, VLVD_IN|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_TOP->varInsert("act_in_2", &(TOP.act_in_2), false, VLVT_UINT8, VLVD_IN|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_TOP->varInsert("act_in_3", &(TOP.act_in_3), false, VLVT_UINT8, VLVD_IN|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_TOP->varInsert("bias_in", &(TOP.bias_in), false, VLVT_UINT32, VLVD_IN|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_TOP->varInsert("clk", &(TOP.clk), false, VLVT_UINT8, VLVD_IN|VLVF_PUB_RW, 0, 0);
    __Vscopep_TOP->varInsert("done", &(TOP.done), false, VLVT_UINT8, VLVD_OUT|VLVF_PUB_RW, 0, 0);
    __Vscopep_TOP->varInsert("input_len", &(TOP.input_len), false, VLVT_UINT16, VLVD_IN|VLVF_PUB_RW, 0, 1 ,10,0);
    __Vscopep_TOP->varInsert("neuron_base_addr", &(TOP.neuron_base_addr), false, VLVT_UINT16, VLVD_IN|VLVF_PUB_RW, 0, 1 ,15,0);
    __Vscopep_TOP->varInsert("out_acc", &(TOP.out_acc), false, VLVT_UINT32, VLVD_OUT|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_TOP->varInsert("out_relu", &(TOP.out_relu), false, VLVT_UINT8, VLVD_OUT|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_TOP->varInsert("out_valid", &(TOP.out_valid), false, VLVT_UINT8, VLVD_OUT|VLVF_PUB_RW, 0, 0);
    __Vscopep_TOP->varInsert("requant_shift", &(TOP.requant_shift), false, VLVT_UINT8, VLVD_IN|VLVF_PUB_RW, 0, 1 ,1,0);
    __Vscopep_TOP->varInsert("rom_addr", &(TOP.rom_addr), false, VLVT_UINT16, VLVD_OUT|VLVF_PUB_RW, 0, 1 ,15,0);
    __Vscopep_TOP->varInsert("rom_data", &(TOP.rom_data), false, VLVT_UINT8, VLVD_IN|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_TOP->varInsert("rst", &(TOP.rst), false, VLVT_UINT8, VLVD_IN|VLVF_PUB_RW, 0, 0);
    __Vscopep_TOP->varInsert("start", &(TOP.start), false, VLVT_UINT8, VLVD_IN|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer->varInsert("CLEAR", const_cast<void*>(static_cast<const void*>(&(TOP.fc_layer__DOT__CLEAR))), true, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,2,0);
    __Vscopep_fc_layer->varInsert("DONE_S", const_cast<void*>(static_cast<const void*>(&(TOP.fc_layer__DOT__DONE_S))), true, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,2,0);
    __Vscopep_fc_layer->varInsert("FLUSH", const_cast<void*>(static_cast<const void*>(&(TOP.fc_layer__DOT__FLUSH))), true, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,2,0);
    __Vscopep_fc_layer->varInsert("IDLE", const_cast<void*>(static_cast<const void*>(&(TOP.fc_layer__DOT__IDLE))), true, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,2,0);
    __Vscopep_fc_layer->varInsert("LASTMAC", const_cast<void*>(static_cast<const void*>(&(TOP.fc_layer__DOT__LASTMAC))), true, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,2,0);
    __Vscopep_fc_layer->varInsert("PRELOAD", const_cast<void*>(static_cast<const void*>(&(TOP.fc_layer__DOT__PRELOAD))), true, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,2,0);
    __Vscopep_fc_layer->varInsert("RUN", const_cast<void*>(static_cast<const void*>(&(TOP.fc_layer__DOT__RUN))), true, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,2,0);
    __Vscopep_fc_layer->varInsert("a_r", &(TOP.fc_layer__DOT__a_r), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer->varInsert("act_in_0", &(TOP.fc_layer__DOT__act_in_0), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer->varInsert("act_in_1", &(TOP.fc_layer__DOT__act_in_1), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer->varInsert("act_in_2", &(TOP.fc_layer__DOT__act_in_2), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer->varInsert("act_in_3", &(TOP.fc_layer__DOT__act_in_3), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer->varInsert("act_mux", &(TOP.fc_layer__DOT__act_mux), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_CONTINUOUSLY|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer->varInsert("bias_in", &(TOP.fc_layer__DOT__bias_in), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer->varInsert("clear_cnt", &(TOP.fc_layer__DOT__clear_cnt), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,1,0);
    __Vscopep_fc_layer->varInsert("clk", &(TOP.fc_layer__DOT__clk), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer->varInsert("done", &(TOP.fc_layer__DOT__done), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer->varInsert("flush_cnt", &(TOP.fc_layer__DOT__flush_cnt), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,2,0);
    __Vscopep_fc_layer->varInsert("input_len", &(TOP.fc_layer__DOT__input_len), false, VLVT_UINT16, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,10,0);
    __Vscopep_fc_layer->varInsert("mac_acc_0", &(TOP.fc_layer__DOT__mac_acc_0), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer->varInsert("mac_acc_1", &(TOP.fc_layer__DOT__mac_acc_1), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer->varInsert("mac_acc_2", &(TOP.fc_layer__DOT__mac_acc_2), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer->varInsert("mac_acc_3", &(TOP.fc_layer__DOT__mac_acc_3), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer->varInsert("mac_clear", &(TOP.fc_layer__DOT__mac_clear), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer->varInsert("mac_cnt", &(TOP.fc_layer__DOT__mac_cnt), false, VLVT_UINT16, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,10,0);
    __Vscopep_fc_layer->varInsert("mac_en", &(TOP.fc_layer__DOT__mac_en), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer->varInsert("mac_valid", &(TOP.fc_layer__DOT__mac_valid), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer->varInsert("neuron_base_addr", &(TOP.fc_layer__DOT__neuron_base_addr), false, VLVT_UINT16, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,15,0);
    __Vscopep_fc_layer->varInsert("out_acc", &(TOP.fc_layer__DOT__out_acc), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer->varInsert("out_relu", &(TOP.fc_layer__DOT__out_relu), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer->varInsert("out_valid", &(TOP.fc_layer__DOT__out_valid), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer->varInsert("requant_relu__Vstatic__scaled", &(TOP.fc_layer__DOT__requant_relu__Vstatic__scaled), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer->varInsert("requant_shift", &(TOP.fc_layer__DOT__requant_shift), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,1,0);
    __Vscopep_fc_layer->varInsert("rom_addr", &(TOP.fc_layer__DOT__rom_addr), false, VLVT_UINT16, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,15,0);
    __Vscopep_fc_layer->varInsert("rom_data", &(TOP.fc_layer__DOT__rom_data), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer->varInsert("rst", &(TOP.fc_layer__DOT__rst), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer->varInsert("start", &(TOP.fc_layer__DOT__start), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer->varInsert("state", &(TOP.fc_layer__DOT__state), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 1 ,2,0);
    __Vscopep_fc_layer->varInsert("v0", &(TOP.fc_layer__DOT__v0), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer->varInsert("v1", &(TOP.fc_layer__DOT__v1), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer->varInsert("v2", &(TOP.fc_layer__DOT__v2), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer->varInsert("v3", &(TOP.fc_layer__DOT__v3), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer->varInsert("w_r", &(TOP.fc_layer__DOT__w_r), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array->varInsert("acc_0", &(TOP.fc_layer__DOT__u_mac_array__DOT__acc_0), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array->varInsert("acc_1", &(TOP.fc_layer__DOT__u_mac_array__DOT__acc_1), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array->varInsert("acc_2", &(TOP.fc_layer__DOT__u_mac_array__DOT__acc_2), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array->varInsert("acc_3", &(TOP.fc_layer__DOT__u_mac_array__DOT__acc_3), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array->varInsert("act_0", &(TOP.fc_layer__DOT__u_mac_array__DOT__act_0), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array->varInsert("act_1", &(TOP.fc_layer__DOT__u_mac_array__DOT__act_1), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array->varInsert("act_2", &(TOP.fc_layer__DOT__u_mac_array__DOT__act_2), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array->varInsert("act_3", &(TOP.fc_layer__DOT__u_mac_array__DOT__act_3), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array->varInsert("bias_0", &(TOP.fc_layer__DOT__u_mac_array__DOT__bias_0), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array->varInsert("bias_1", &(TOP.fc_layer__DOT__u_mac_array__DOT__bias_1), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array->varInsert("bias_2", &(TOP.fc_layer__DOT__u_mac_array__DOT__bias_2), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array->varInsert("bias_3", &(TOP.fc_layer__DOT__u_mac_array__DOT__bias_3), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array->varInsert("clear", &(TOP.fc_layer__DOT__u_mac_array__DOT__clear), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array->varInsert("clk", &(TOP.fc_layer__DOT__u_mac_array__DOT__clk), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array->varInsert("en", &(TOP.fc_layer__DOT__u_mac_array__DOT__en), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array->varInsert("rst", &(TOP.fc_layer__DOT__u_mac_array__DOT__rst), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array->varInsert("valid_0", &(TOP.fc_layer__DOT__u_mac_array__DOT__valid_0), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array->varInsert("valid_1", &(TOP.fc_layer__DOT__u_mac_array__DOT__valid_1), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array->varInsert("valid_2", &(TOP.fc_layer__DOT__u_mac_array__DOT__valid_2), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array->varInsert("valid_3", &(TOP.fc_layer__DOT__u_mac_array__DOT__valid_3), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array->varInsert("valid_in_0", &(TOP.fc_layer__DOT__u_mac_array__DOT__valid_in_0), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array->varInsert("valid_in_1", &(TOP.fc_layer__DOT__u_mac_array__DOT__valid_in_1), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array->varInsert("valid_in_2", &(TOP.fc_layer__DOT__u_mac_array__DOT__valid_in_2), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array->varInsert("valid_in_3", &(TOP.fc_layer__DOT__u_mac_array__DOT__valid_in_3), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array->varInsert("weight_0", &(TOP.fc_layer__DOT__u_mac_array__DOT__weight_0), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array->varInsert("weight_1", &(TOP.fc_layer__DOT__u_mac_array__DOT__weight_1), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array->varInsert("weight_2", &(TOP.fc_layer__DOT__u_mac_array__DOT__weight_2), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array->varInsert("weight_3", &(TOP.fc_layer__DOT__u_mac_array__DOT__weight_3), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array__u0->varInsert("accumulator", &(TOP.fc_layer__DOT__u_mac_array__DOT__u0__DOT__accumulator), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array__u0->varInsert("activation", &(TOP.fc_layer__DOT__u_mac_array__DOT__u0__DOT__activation), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array__u0->varInsert("bias", &(TOP.fc_layer__DOT__u_mac_array__DOT__u0__DOT__bias), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array__u0->varInsert("clear", &(TOP.fc_layer__DOT__u_mac_array__DOT__u0__DOT__clear), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u0->varInsert("clk", &(TOP.fc_layer__DOT__u_mac_array__DOT__u0__DOT__clk), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u0->varInsert("en", &(TOP.fc_layer__DOT__u_mac_array__DOT__u0__DOT__en), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u0->varInsert("rst", &(TOP.fc_layer__DOT__u_mac_array__DOT__u0__DOT__rst), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u0->varInsert("s1_act", &(TOP.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_act), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array__u0->varInsert("s1_bias", &(TOP.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_bias), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array__u0->varInsert("s1_clear", &(TOP.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_clear), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u0->varInsert("s1_valid", &(TOP.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_valid), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u0->varInsert("s1_weight", &(TOP.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s1_weight), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array__u0->varInsert("s2_bias", &(TOP.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_bias), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array__u0->varInsert("s2_clear", &(TOP.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_clear), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u0->varInsert("s2_product", &(TOP.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_product), false, VLVT_UINT16, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,15,0);
    __Vscopep_fc_layer__u_mac_array__u0->varInsert("s2_valid", &(TOP.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s2_valid), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u0->varInsert("s3_acc", &(TOP.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_acc), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array__u0->varInsert("s3_valid", &(TOP.fc_layer__DOT__u_mac_array__DOT__u0__DOT__s3_valid), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u0->varInsert("valid_in", &(TOP.fc_layer__DOT__u_mac_array__DOT__u0__DOT__valid_in), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u0->varInsert("valid_out", &(TOP.fc_layer__DOT__u_mac_array__DOT__u0__DOT__valid_out), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u0->varInsert("weight", &(TOP.fc_layer__DOT__u_mac_array__DOT__u0__DOT__weight), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array__u1->varInsert("accumulator", &(TOP.fc_layer__DOT__u_mac_array__DOT__u1__DOT__accumulator), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array__u1->varInsert("activation", &(TOP.fc_layer__DOT__u_mac_array__DOT__u1__DOT__activation), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array__u1->varInsert("bias", &(TOP.fc_layer__DOT__u_mac_array__DOT__u1__DOT__bias), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array__u1->varInsert("clear", &(TOP.fc_layer__DOT__u_mac_array__DOT__u1__DOT__clear), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u1->varInsert("clk", &(TOP.fc_layer__DOT__u_mac_array__DOT__u1__DOT__clk), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u1->varInsert("en", &(TOP.fc_layer__DOT__u_mac_array__DOT__u1__DOT__en), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u1->varInsert("rst", &(TOP.fc_layer__DOT__u_mac_array__DOT__u1__DOT__rst), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u1->varInsert("s1_act", &(TOP.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_act), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array__u1->varInsert("s1_bias", &(TOP.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_bias), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array__u1->varInsert("s1_clear", &(TOP.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_clear), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u1->varInsert("s1_valid", &(TOP.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_valid), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u1->varInsert("s1_weight", &(TOP.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s1_weight), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array__u1->varInsert("s2_bias", &(TOP.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_bias), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array__u1->varInsert("s2_clear", &(TOP.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_clear), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u1->varInsert("s2_product", &(TOP.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_product), false, VLVT_UINT16, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,15,0);
    __Vscopep_fc_layer__u_mac_array__u1->varInsert("s2_valid", &(TOP.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s2_valid), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u1->varInsert("s3_acc", &(TOP.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_acc), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array__u1->varInsert("s3_valid", &(TOP.fc_layer__DOT__u_mac_array__DOT__u1__DOT__s3_valid), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u1->varInsert("valid_in", &(TOP.fc_layer__DOT__u_mac_array__DOT__u1__DOT__valid_in), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u1->varInsert("valid_out", &(TOP.fc_layer__DOT__u_mac_array__DOT__u1__DOT__valid_out), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u1->varInsert("weight", &(TOP.fc_layer__DOT__u_mac_array__DOT__u1__DOT__weight), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array__u2->varInsert("accumulator", &(TOP.fc_layer__DOT__u_mac_array__DOT__u2__DOT__accumulator), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array__u2->varInsert("activation", &(TOP.fc_layer__DOT__u_mac_array__DOT__u2__DOT__activation), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array__u2->varInsert("bias", &(TOP.fc_layer__DOT__u_mac_array__DOT__u2__DOT__bias), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array__u2->varInsert("clear", &(TOP.fc_layer__DOT__u_mac_array__DOT__u2__DOT__clear), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u2->varInsert("clk", &(TOP.fc_layer__DOT__u_mac_array__DOT__u2__DOT__clk), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u2->varInsert("en", &(TOP.fc_layer__DOT__u_mac_array__DOT__u2__DOT__en), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u2->varInsert("rst", &(TOP.fc_layer__DOT__u_mac_array__DOT__u2__DOT__rst), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u2->varInsert("s1_act", &(TOP.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_act), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array__u2->varInsert("s1_bias", &(TOP.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_bias), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array__u2->varInsert("s1_clear", &(TOP.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_clear), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u2->varInsert("s1_valid", &(TOP.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_valid), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u2->varInsert("s1_weight", &(TOP.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s1_weight), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array__u2->varInsert("s2_bias", &(TOP.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_bias), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array__u2->varInsert("s2_clear", &(TOP.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_clear), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u2->varInsert("s2_product", &(TOP.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_product), false, VLVT_UINT16, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,15,0);
    __Vscopep_fc_layer__u_mac_array__u2->varInsert("s2_valid", &(TOP.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s2_valid), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u2->varInsert("s3_acc", &(TOP.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_acc), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array__u2->varInsert("s3_valid", &(TOP.fc_layer__DOT__u_mac_array__DOT__u2__DOT__s3_valid), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u2->varInsert("valid_in", &(TOP.fc_layer__DOT__u_mac_array__DOT__u2__DOT__valid_in), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u2->varInsert("valid_out", &(TOP.fc_layer__DOT__u_mac_array__DOT__u2__DOT__valid_out), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u2->varInsert("weight", &(TOP.fc_layer__DOT__u_mac_array__DOT__u2__DOT__weight), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array__u3->varInsert("accumulator", &(TOP.fc_layer__DOT__u_mac_array__DOT__u3__DOT__accumulator), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array__u3->varInsert("activation", &(TOP.fc_layer__DOT__u_mac_array__DOT__u3__DOT__activation), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array__u3->varInsert("bias", &(TOP.fc_layer__DOT__u_mac_array__DOT__u3__DOT__bias), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array__u3->varInsert("clear", &(TOP.fc_layer__DOT__u_mac_array__DOT__u3__DOT__clear), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u3->varInsert("clk", &(TOP.fc_layer__DOT__u_mac_array__DOT__u3__DOT__clk), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u3->varInsert("en", &(TOP.fc_layer__DOT__u_mac_array__DOT__u3__DOT__en), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u3->varInsert("rst", &(TOP.fc_layer__DOT__u_mac_array__DOT__u3__DOT__rst), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u3->varInsert("s1_act", &(TOP.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_act), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array__u3->varInsert("s1_bias", &(TOP.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_bias), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array__u3->varInsert("s1_clear", &(TOP.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_clear), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u3->varInsert("s1_valid", &(TOP.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_valid), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u3->varInsert("s1_weight", &(TOP.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s1_weight), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
    __Vscopep_fc_layer__u_mac_array__u3->varInsert("s2_bias", &(TOP.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_bias), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array__u3->varInsert("s2_clear", &(TOP.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_clear), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u3->varInsert("s2_product", &(TOP.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_product), false, VLVT_UINT16, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,15,0);
    __Vscopep_fc_layer__u_mac_array__u3->varInsert("s2_valid", &(TOP.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s2_valid), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u3->varInsert("s3_acc", &(TOP.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_acc), false, VLVT_UINT32, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,31,0);
    __Vscopep_fc_layer__u_mac_array__u3->varInsert("s3_valid", &(TOP.fc_layer__DOT__u_mac_array__DOT__u3__DOT__s3_valid), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u3->varInsert("valid_in", &(TOP.fc_layer__DOT__u_mac_array__DOT__u3__DOT__valid_in), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u3->varInsert("valid_out", &(TOP.fc_layer__DOT__u_mac_array__DOT__u3__DOT__valid_out), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW, 0, 0);
    __Vscopep_fc_layer__u_mac_array__u3->varInsert("weight", &(TOP.fc_layer__DOT__u_mac_array__DOT__u3__DOT__weight), false, VLVT_UINT8, VLVD_NODIR|VLVF_PUB_RW|VLVF_SIGNED, 0, 1 ,7,0);
}

Vtop__Syms::~Vtop__Syms() {
    // Tear down scope hierarchy
    __Vhier.remove(0, __Vscopep_fc_layer);
    __Vhier.remove(__Vscopep_fc_layer, __Vscopep_fc_layer__u_mac_array);
    __Vhier.remove(__Vscopep_fc_layer__u_mac_array, __Vscopep_fc_layer__u_mac_array__u0);
    __Vhier.remove(__Vscopep_fc_layer__u_mac_array, __Vscopep_fc_layer__u_mac_array__u1);
    __Vhier.remove(__Vscopep_fc_layer__u_mac_array, __Vscopep_fc_layer__u_mac_array__u2);
    __Vhier.remove(__Vscopep_fc_layer__u_mac_array, __Vscopep_fc_layer__u_mac_array__u3);
    // Clear keys from hierarchy map after values have been removed
    __Vhier.clear();
    // Tear down scopes
    VL_DO_CLEAR(delete __Vscopep_TOP, __Vscopep_TOP = nullptr);
    VL_DO_CLEAR(delete __Vscopep_fc_layer, __Vscopep_fc_layer = nullptr);
    VL_DO_CLEAR(delete __Vscopep_fc_layer__u_mac_array, __Vscopep_fc_layer__u_mac_array = nullptr);
    VL_DO_CLEAR(delete __Vscopep_fc_layer__u_mac_array__u0, __Vscopep_fc_layer__u_mac_array__u0 = nullptr);
    VL_DO_CLEAR(delete __Vscopep_fc_layer__u_mac_array__u1, __Vscopep_fc_layer__u_mac_array__u1 = nullptr);
    VL_DO_CLEAR(delete __Vscopep_fc_layer__u_mac_array__u2, __Vscopep_fc_layer__u_mac_array__u2 = nullptr);
    VL_DO_CLEAR(delete __Vscopep_fc_layer__u_mac_array__u3, __Vscopep_fc_layer__u_mac_array__u3 = nullptr);
    // Tear down sub module instances
}
