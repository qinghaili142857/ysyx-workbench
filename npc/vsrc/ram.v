module ram (
    input wire clk,
    input wire rst,
    input wire enable,
    input wire [1:0] wen,
    input wire [7:0] wdata,
    input wire [1:0] ren0,
    input wire [1:0] ren1,
    output wire [7:0] rdata0,
    output wire [7:0] rdata1
);

    reg [7:0] mem [0:3];

    always @(posedge clk or posedge rst) begin
        if (rst) begin
            mem[0] <= 8'b0;
            mem[1] <= 8'b0;
            mem[2] <= 8'b0;
            mem[3] <= 8'b0;
        end
        else if (enable) begin
            mem[wen] <= wdata;
        end
    end

    assign rdata0 = mem[ren0];
    assign rdata1 = mem[ren1];

endmodule
