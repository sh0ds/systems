module top_module ( input clk, input d, output q );

    module my_dff ( input clk, input d, output q );
    endmodule

    wire w1, w2;

    my_dff inst1 (clk,d, w1);
    my_dff inst2 (clk,w1, w2);
    my_dff inst3 (clk,w2, q);

endmodule
