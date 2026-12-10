module rom (
    input wire [7:0] pc,
    output reg [7:0] inst
);

    reg [7:0] mem [0:255];

    initial begin
        $readmemh("vsrc/program.hex", mem);
    end

    assign inst = mem[pc];
    
endmodule
