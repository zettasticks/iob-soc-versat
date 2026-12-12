`timescale 1ns / 1ps

module StrobeGen(
   input                   clk,
   input                   rst,

   input                   running,
   input                   run,

   output [31:0]           out0
);

assign out0 = 0;

endmodule 