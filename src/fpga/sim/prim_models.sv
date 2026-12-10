// Simulation-only models of the two Lattice primitives used by top.sv.
`timescale 1ns/1ps
module HSOSC #(parameter CLKHF_DIV = 2'b00) (input CLKHFPU, input CLKHFEN, output logic CLKHF);
    initial CLKHF = 0;
    always #20.833 CLKHF = ~CLKHF;          // 24 MHz (CLKHF_DIV = 2'b01)
endmodule

module SP256K (
    input         CK, CS, WE, STDBY, SLEEP, PWROFF_N,
    input  [3:0]  MASKWE,
    input  [13:0] AD,
    input  [15:0] DI,
    output logic [15:0] DO
);
    logic [15:0] mem [0:16383];
    always @(posedge CK) if (CS) begin
        if (WE) mem[AD] <= DI;
        else    DO <= mem[AD];
    end
endmodule
