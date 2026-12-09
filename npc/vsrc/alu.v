module alu (sel, a, b, result, zero, overflow, carry);

    input [2:0] sel;
    input [3:0] a;
    input [3:0] b;
    output reg [3:0] result;
    output reg zero;
    output reg overflow;
    output reg carry;

    always @(*) begin

        result = 4'b0000;
        zero = 1'b0;
        overflow = 1'b0;
        carry = 1'b0;

        case (sel) 
            3'b000: begin
                    {carry, result} = {1'b0, a} + {1'b0, b};
                    overflow = (a[3] == b[3]) && (result[3] != a[3]);
            end
            3'b001: begin
                    {carry, result} = {1'b0, a} + {1'b0, ~b} + 5'b00001;
                    overflow = (a[3] != b[3]) && (result[3] != a[3]);
            end
            3'b010: result = ~a;
            3'b011: result = a & b;
            3'b100: result = a | b;
            3'b101: result = a ^ b;
            3'b110: result = ($signed(a) < $signed(b)) ? 4'b0001 : 4'b0000;
            3'b111: result = (a == b)? 4'b0001 : 4'b0000;
            default: result = 4'b0000;
        endcase
        zero = (result == 4'b0000);
    end

endmodule
