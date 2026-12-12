`timescale 1ns / 1ps

module CharFunc #(
    parameter PERIOD_W = 16,
    parameter DELAY_W  = 7,
    parameter ADDR_W   = 32
) (
   input clk,
   input rst,

   input running,
   input run,

   // Mem 0
   output [10-1:0] ext_dp_addr_0_port_0,
   output [1-1:0]  ext_dp_out_0_port_0,
   input  [1-1:0]  ext_dp_in_0_port_0,
   output          ext_dp_enable_0_port_0,
   output          ext_dp_write_0_port_0,
   output [10-1:0] ext_dp_addr_0_port_1,
   output [1-1:0]  ext_dp_out_0_port_1,
   input  [1-1:0]  ext_dp_in_0_port_1,
   output          ext_dp_enable_0_port_1,
   output          ext_dp_write_0_port_1,

   // Mem 1
   output [10-1:0] ext_dp_addr_1_port_0,
   output [1-1:0]  ext_dp_out_1_port_0,
   input  [1-1:0]  ext_dp_in_1_port_0,
   output          ext_dp_enable_1_port_0,
   output          ext_dp_write_1_port_0,
   output [10-1:0] ext_dp_addr_1_port_1,
   output [1-1:0]  ext_dp_out_1_port_1,
   input  [1-1:0]  ext_dp_in_1_port_1,
   output          ext_dp_enable_1_port_1,
   output          ext_dp_write_1_port_1,

   // Gen configs
   input [ADDR_W-1:0] iter,
   input [ADDR_W-1:0] shift,
   input [PERIOD_W - 1:0] per,
   input [ADDR_W-1:0] incr,
   input [ADDR_W-1:0] iter2,
   input [ADDR_W-1:0] shift2,
   input [PERIOD_W - 1:0] per2,
   input [ADDR_W-1:0] incr2,
   input [ADDR_W-1:0] iter3,
   input [ADDR_W-1:0] shift3,
   input [PERIOD_W - 1:0] per3,
   input [ADDR_W-1:0] incr3,
   input [PERIOD_W - 1:0] duty,
   input [ADDR_W-1:0] start,
   input [DELAY_W-1:0] delay_out0,

   input [10-1:0]     max_value,

   output reg done,

   (* versat_latency = 2 *) output reg [32-1:0] out0
);

   wire [ADDR_W-1:0] genOut;
   wire addr_valid;
   wire addressGenDone;
   AddressGen3 #(
      .ADDR_W  (ADDR_W),
      .DATA_W  (8),
      .DELAY_W (DELAY_W),
      .PERIOD_W(PERIOD_W)
   ) addrGen (
      .clk_i(clk),
      .rst_i(rst),

      .run_i(run),

      .ignore_first_i(1'b0),

      //configurations 
      .duty_i (duty),
      .start_i(start),

      .per_i (per),
      .incr_i(incr),

      .iter_i (iter),
      .shift_i(shift),

      .per2_i (per2),
      .incr2_i(incr2),

      .iter2_i (iter2),
      .shift2_i(shift2),

      .per3_i (per3),
      .incr3_i(incr3),

      .iter3_i (iter3),
      .shift3_i(shift3),

      .delay_i(delay_out0),

      .doneDatabus(),
      .doneAddress(),

      //outputs 
      .valid_o(),
      .insideDuty_o(addr_valid),
      .ready_i(running),
      .addr_o (genOut),
      .store_o(),

      .done_o(addressGenDone)
   );

   reg outputDone;
   reg [10-1:0] index_counter;
   reg [10-1:0] prev_counter;

   assign done = outputDone & addressGenDone;

   always @(posedge clk) begin
      if(run) begin
         current_mem_to_write <= !current_mem_to_write;
         index_counter <= 0;
         prev_counter <= 0;
         outputDone <= 0;
      end else if(running && !outputDone) begin
         index_counter <= index_counter + 1;
         prev_counter <= index_counter;

         if(index_counter + 1 >= max_value) begin
            outputDone <= 1;
         end
      end
   end

   reg current_mem_to_write;
   wire current_mem_to_read = !current_mem_to_write;

   always @(posedge clk) begin
      out0 <= {31'b0,(current_mem_to_read == 1'b0 ? ext_dp_in_0_port_0 : ext_dp_in_1_port_0)};
   end

   /*
      We need to add backpropagation to the output part of the code, which is the read part.
   */

   // Mem 0
   // Port 0 - Write, used to store characteristic function. Read - Used to output the previous result from a counter.
   assign ext_dp_addr_0_port_0    = (current_mem_to_write == 1'b0 ? genOut[9:0] : index_counter);
   assign ext_dp_out_0_port_0     = (current_mem_to_write == 1'b0 ? addr_valid  : 0);
   assign ext_dp_enable_0_port_0  = (current_mem_to_write == 1'b0 ? addr_valid  : 1'b1) && running;
   assign ext_dp_write_0_port_0   = (current_mem_to_write == 1'b0 ? 1'b1        : 1'b0);

   // Port 1 - Read - Used to clear the previous result
   assign ext_dp_addr_0_port_1    = (current_mem_to_write == 1'b0 ? 0    : prev_counter);
   assign ext_dp_out_0_port_1     = (current_mem_to_write == 1'b0 ? 1'b0 : 0);
   assign ext_dp_enable_0_port_1  = (current_mem_to_write == 1'b0 ? 1'b0 : 1'b1) && running;
   assign ext_dp_write_0_port_1   = (current_mem_to_write == 1'b0 ? 1'b0 : 1'b1);

   // Mem 1
   // Port 0 - Write, used to store characteristic function. Read - Used to output the previous result from a counter.
   assign ext_dp_addr_1_port_0    = (current_mem_to_write == 1'b1 ? genOut[9:0] : index_counter);
   assign ext_dp_out_1_port_0     = (current_mem_to_write == 1'b1 ? addr_valid  : 0);
   assign ext_dp_enable_1_port_0  = (current_mem_to_write == 1'b1 ? addr_valid  : 1'b1) && running;
   assign ext_dp_write_1_port_0   = (current_mem_to_write == 1'b1 ? 1'b1        : 1'b0);

   // Port 1 - Read - Used to clear the previous result
   assign ext_dp_addr_1_port_1    = (current_mem_to_write == 1'b1 ? 0    : prev_counter);
   assign ext_dp_out_1_port_1     = (current_mem_to_write == 1'b1 ? 1'b0 : 0);
   assign ext_dp_enable_1_port_1  = (current_mem_to_write == 1'b1 ? 1'b0 : 1'b1) && running;
   assign ext_dp_write_1_port_1   = (current_mem_to_write == 1'b1 ? 1'b0 : 1'b1);

endmodule 