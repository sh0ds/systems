module top_module ( input a, input b, output out );

    module mod_a ( input in1, input in2, output mout );
    // Module body
    endmodule

    mod_a inst1 ( a, b, out );

endmodule
