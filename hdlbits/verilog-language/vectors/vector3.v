module top_module (
    input [4:0] a, b, c, d, e, f,
    output [7:0] w, x, y, z );

    wire [31:0] all;

    assign all = {a, b, c, d, e, f, 2'b11};
    assign {w, x, y, z} = {all[31:24], all[23:16], all[15:8], all[7:0]};

endmodule
