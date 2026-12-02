module apb_dma (
    input wire clk,
    input wire reset_n,
    input wire psel,
    input wire penable,
    input wire pwrite,
    input wire [7:0] paddr,
    input wire [31:0] pwdata,
    output reg [31:0] prdata,
    output wire pready,
    output reg irq,
    output wire [7:0] rd_addr,
    input wire [31:0] rd_data,
    output wire [7:0] wr_addr,
    output wire [31:0] wr_data,
    output wire wr_en
);

reg [31:0] src, dst, length;
reg [31:0] count;
reg busy, done, error;

assign pready = 1'b1;
assign rd_addr = src + count;
assign wr_addr = dst + count;
assign wr_data = rd_data;
assign wr_en = busy;

always @(*) begin
    case (paddr)
        8'h00: prdata = src;
        8'h04: prdata = dst;
        8'h08: prdata = length;
        8'h10: prdata = {29'b0,error,done,busy};
        default: prdata = 0;
    endcase
end

always @(posedge clk or negedge reset_n) begin
    if (!reset_n) begin
        src <= 0;
        dst <= 0;
        length <= 0;
        count <= 0;
        busy <= 0;
        done <= 0;
        error <= 0;
        irq <= 0;
    end else begin
        if (psel && penable && pwrite && !busy) begin
            case (paddr)
                8'h00: src <= pwdata;
                8'h04: dst <= pwdata;
                8'h08: length <= pwdata;
                8'h0C: begin
                    if (pwdata[0]) begin
                        count <= 0;
                        done <= 0;
                        irq <= 0;
                        if (length == 0 ||
                            src > 255 || dst > 255 ||
                            length > 256-src ||
                            length > 256-dst) begin
                            error <= 1;
                        end else begin
                            error <= 0;
                            busy <= 1;
                        end
                    end
                end
                8'h14: begin
                    irq <= 0;
                    done <= 0;
                    error <= 0;
                end
            endcase
        end

        if (busy) begin
            if (count == length-1) begin
                busy <= 0;
                done <= 1;
                irq <= 1;
            end else begin
                count <= count + 1;
            end
        end
    end
end
endmodule
