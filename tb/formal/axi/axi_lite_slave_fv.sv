// Formal properties of axi_lite_slave (AXI4-Lite slave rules), checked with SymbiYosys.
// The master is constrained by assumptions: valid stays up with a stable payload until ready.
// Reset is free after the first cycle, so a reset in the middle of a transaction is included.
module axi_lite_slave_fv (
    input wire clk, input wire rst,
    input wire [3:0] s_awaddr, input wire s_awvalid,
    input wire [31:0] s_wdata, input wire s_wvalid, input wire s_bready,
    input wire [3:0] s_araddr, input wire s_arvalid, input wire s_rready,
    input wire status_done, input wire status_busy, input wire [3:0] result_class, input wire w_block
);
    wire s_awready, s_wready, s_bvalid, s_arready, s_rvalid;
    wire [1:0] s_bresp, s_rresp;
    wire [31:0] s_rdata, wword;
    wire ctrl_start, img_wr_en, wword_valid;
    wire [9:0] img_wr_addr;
    wire [7:0] img_wr_data;
    axi_lite_slave dut (
        .clk(clk),
        .rst(rst),
        .s_awaddr(s_awaddr),
        .s_awvalid(s_awvalid),
        .s_awready(s_awready),
        .s_wdata(s_wdata),
        .s_wvalid(s_wvalid),
        .s_wready(s_wready),
        .s_bresp(s_bresp),
        .s_bvalid(s_bvalid),
        .s_bready(s_bready),
        .s_araddr(s_araddr),
        .s_arvalid(s_arvalid),
        .s_arready(s_arready),
        .s_rdata(s_rdata),
        .s_rresp(s_rresp),
        .s_rvalid(s_rvalid),
        .s_rready(s_rready),
        .ctrl_start(ctrl_start),
        .status_done(status_done),
        .status_busy(status_busy),
        .result_class(result_class),
        .img_wr_en(img_wr_en),
        .img_wr_addr(img_wr_addr),
        .img_wr_data(img_wr_data),
        .w_block(w_block),
        .wword_valid(wword_valid),
        .wword(wword)
    );

    // copies of the slave's two hold flags, connected to dut.aw_hold and dut.w_hold by the sby script
    wire f_aw_hold, f_w_hold;

    reg f_past = 1'b0;
    always @(posedge clk) f_past <= 1'b1;
    initial assume (rst);

    // master rules
    always @(posedge clk) if (f_past && ~$past(rst) && ~rst) begin
        if ($past(s_awvalid && ~s_awready)) assume (s_awvalid && s_awaddr == $past(s_awaddr));
        if ($past(s_wvalid  && ~s_wready))  assume (s_wvalid  && s_wdata  == $past(s_wdata));
        if ($past(s_arvalid && ~s_arready)) assume (s_arvalid && s_araddr == $past(s_araddr));
    end

    // transaction book-keeping
    reg [2:0] f_awp, f_wp;   // accepted AW / W not yet answered by B
    reg [1:0] f_rp;          // accepted AR not yet answered by R
    reg [3:0] f_ra, f_rc;
    reg       f_busy;
    wire aw_hs = s_awvalid && s_awready, w_hs = s_wvalid && s_wready, b_hs = s_bvalid && s_bready;
    wire ar_hs = s_arvalid && s_arready, r_hs = s_rvalid && s_rready;
    always @(posedge clk) begin
        if (rst) begin f_awp <= 0; f_wp <= 0; f_rp <= 0; end
        else begin
            f_awp <= f_awp + aw_hs - b_hs;
            f_wp  <= f_wp  + w_hs  - b_hs;
            f_rp  <= f_rp  + ar_hs - r_hs;
        end
        if (ar_hs) begin f_ra <= s_araddr; f_rc <= result_class; f_busy <= status_busy; end
    end

    // slave rules
    always @(posedge clk) if (f_past && ~$past(rst) && ~rst) begin
        if ($past(s_bvalid && ~s_bready)) assert (s_bvalid && s_bresp == $past(s_bresp));
        if ($past(s_rvalid && ~s_rready)) assert (s_rvalid && s_rdata == $past(s_rdata) && s_rresp == $past(s_rresp));
    end
    always @(posedge clk) if (f_past && $past(rst)) assert (~s_bvalid && ~s_rvalid && ~s_awready && ~s_wready && ~s_arready);
    always @(*) if (f_past && ~rst) begin
        assert (s_bresp == 2'b00 && s_rresp == 2'b00);
        if (s_bvalid) assert (f_awp > 0 && f_wp > 0);   // no B without an accepted AW and W
        assert (f_awp <= 2 && f_wp <= 2);                 // at most one write answered and one held
        if (s_rvalid) assert (f_rp == 1);                 // no R without an accepted AR
        assert (f_rp <= 1);                               // one read at a time
        assert (~(s_arready && s_rvalid));                // no new read while R is pending
        // invariants that tie the book-keeping to the slave state (needed for induction)
        assert (f_awp == f_aw_hold + s_bvalid && f_wp == f_w_hold + s_bvalid);
        assert (f_rp == s_rvalid);
        assert (~(s_awready && f_aw_hold) && ~(s_wready && f_w_hold));
        if (s_rvalid) case (f_ra)
            4'h8:    assert (s_rdata == {28'h0, f_rc});
            4'h4:    assert (s_rdata[31:2] == 30'h0 && s_rdata[1] == f_busy);
            default: assert (s_rdata == 32'h0);
        endcase
    end

    // reachability
    always @(posedge clk) if (f_past && ~rst) begin
        cover (b_hs);
        cover (r_hs && f_ra == 4'h8);
        cover (b_hs && aw_hs);            // a new AW accepted while a B is taken
        cover (f_awp == 2);
    end
endmodule
