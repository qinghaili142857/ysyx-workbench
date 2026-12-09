module shift (
    input clk,
    input [7:0] init,
    output reg [7:0] result
);

    initial result = 8'b0;

    always @(posedge clk) begin
        if (result == 8'b0)
            result <= init;
        else
            result <= {
                result[4] ^ result[3] ^ result[2] ^ result[0],
                result[7:1]
            };
    end

endmodule
