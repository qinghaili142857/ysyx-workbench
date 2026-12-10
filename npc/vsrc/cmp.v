module cmp (
    input wire [7:0] r0,
    input wire [7:0] rx,
    output reg neq
);
    assign neq = (r0 != rx) ? 1'b1 : 1'b0;

endmodule
