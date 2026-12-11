module top_module(
    input [7:0] in,
    output reg [7:0] out
);

always @(*) begin
    for (int i = 0; i < 8; i++) begin
        out[8-i-1] = in[i];
    end
end

endmodule
