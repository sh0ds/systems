module top_module (
    input a,
    input b,
    input c,
    input d,
    output out1,
    output out2
);

    module mod_a ( output mo1, output mo2, input mi1, input mi2, input mi3, input mi4 );
    endmodule

    mod_a inst1 (out1, out2, a, b, c, d);

endmodule
