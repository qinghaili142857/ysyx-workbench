module pc (
    input wire clk,
    input wire rst,
    input wire [3:0] target,
    input wire pc_sel,
    output reg [7:0] pc_out
);

    always @(posedge clk or posedge rst) begin
        if (rst) pc_out <= 8'b0;
        else if (pc_sel) pc_out <= pc_out + {{4{target[3]}}, target};
        else pc_out <= pc_out + 1;
    end

endmodule
