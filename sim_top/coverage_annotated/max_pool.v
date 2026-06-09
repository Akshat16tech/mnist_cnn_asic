//      // verilator_coverage annotation
        // ============================================================
        // max_pool.v — 2x2 max pooling, single-cycle combinational
        // No pipeline. Max of 4 INT8 values in one cycle.
        // Parametrized per manager spec.
        // ============================================================
        module max_pool #(
            parameter DATA_WIDTH = 8
        )(
%000000     input  wire signed [DATA_WIDTH-1:0] in_0,
%000000     input  wire signed [DATA_WIDTH-1:0] in_1,
%000000     input  wire signed [DATA_WIDTH-1:0] in_2,
%000000     input  wire signed [DATA_WIDTH-1:0] in_3,
%000000     output wire signed [DATA_WIDTH-1:0] max_out
        );
        
%000000 wire signed [DATA_WIDTH-1:0] max_01;
%000000 wire signed [DATA_WIDTH-1:0] max_23;
        
        assign max_01  = ($signed(in_0) > $signed(in_1)) ? in_0 : in_1;
        assign max_23  = ($signed(in_2) > $signed(in_3)) ? in_2 : in_3;
        assign max_out = ($signed(max_01) > $signed(max_23)) ? max_01 : max_23;
        
        endmodule
        
