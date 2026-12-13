// 4-bit counter that should stop at 9 and raise `done`.
module counter (
    input  wire       clk,
    input  wire       rst,     // synchronous, active high
    input  wire       en,
    output reg  [3:0] value,
    output wire       done
);
    assign done = (value == 4'd9);

    always @(posedge clk) begin
        if (rst)
            value <= 4'd0;
        else if (en)
            value <= value + 4'd1;
    end
endmodule
