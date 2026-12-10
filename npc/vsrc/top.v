module top (
    input wire clk,
    input wire rst,

    output wire seg1a, seg1b, seg1c, seg1d,
    output wire seg1e, seg1f, seg1g, dec1p,

    output wire seg0a, seg0b, seg0c, seg0d,
    output wire seg0e, seg0f, seg0g, dec0p
);

    wire [3:0] target;
    wire pc_sel;
    wire [7:0] pc_out;
    wire [7:0] inst;

    wire enable;
    wire [1:0] wen;
    wire [7:0] wdata;
    wire [1:0] ren0, ren1;
    wire [7:0] rdata0, rdata1;

    wire neq;

    wire [1:0] opcode;
    wire [1:0] rd;
    wire [1:0] rs1_s;
    wire [1:0] rs2_imm;
    wire [3:0] offset;
    wire [2:0] idx;

    wire add, li, bneq, io, i_o;

    reg [7:0] io_out_data;

    wire [3:0] higher, lower;
    wire [6:0] seg_high, seg_low;

    pc pc_addr (
        .clk(clk),
        .rst(rst),
        .target(target),
        .pc_sel(pc_sel),
        .pc_out(pc_out)
    );

    rom rom_inst (
        .pc(pc_out),
        .inst(inst)
    );

    ram ram_inst (
        .clk(clk),
        .rst(rst),
        .enable(enable),
        .wen(wen),
        .wdata(wdata),
        .ren0(ren0),
        .ren1(ren1),
        .rdata0(rdata0),
        .rdata1(rdata1)
    );

    cmp cmp_inst (
        .r0(rdata0),
        .rx(rdata1),
        .neq(neq)
    );

    assign opcode  = inst[7:6];
    assign rd      = inst[5:4];
    assign rs1_s   = inst[3:2];
    assign rs2_imm = inst[1:0];
    assign offset  = inst[5:2];

    assign idx = inst[2:0];
    assign i_o = inst[3];

    assign add  = (opcode == 2'b00);
    assign io   = (opcode == 2'b01);
    assign li   = (opcode == 2'b10);
    assign bneq = (opcode == 2'b11);

    assign enable = add || li;
    assign wen = enable ? rd : 2'b00;

    assign ren0 = add ? rs1_s :
                  (io && i_o && idx == 3'b000) ? rd :
                  2'b00;

    assign ren1 = (add || bneq) ? rs2_imm : 2'b00;

    assign wdata = add ? (rdata0 + rdata1) :
                   li  ? ({6'b0, rs2_imm} << {rs1_s, 1'b0}) :
                   8'b0;

    assign target = bneq ? offset : 4'b0000;
    assign pc_sel = bneq && neq;

    always @(posedge clk or posedge rst) begin
        if (rst)
            io_out_data <= 8'b0;
        else if (io && i_o && idx == 3'b000)
            io_out_data <= rdata0;
    end

    assign higher = io_out_data[7:4];
    assign lower  = io_out_data[3:0];

    seg7 high_seg7 (
        .hex(higher),
        .seg(seg_high)
    );

    seg7 low_seg7 (
        .hex(lower),
        .seg(seg_low)
    );

    assign {seg1a, seg1b, seg1c, seg1d,
            seg1e, seg1f, seg1g} = seg_high;

    assign {seg0a, seg0b, seg0c, seg0d,
            seg0e, seg0f, seg0g} = seg_low;

    assign dec1p = 1'b1;
    assign dec0p = 1'b1;

endmodule
