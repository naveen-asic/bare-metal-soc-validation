`timescale 1ns/1ps

module tb_apb_dma;

reg clk = 0;
always #5 clk = ~clk;

reg reset_n = 0;
reg psel = 0, penable = 0, pwrite = 0;
reg [7:0] paddr = 0;
reg [31:0] pwdata = 0;

wire [31:0] prdata;
wire pready, irq, wr_en;
wire [7:0] rd_addr, wr_addr;
wire [31:0] rd_data, wr_data;

reg [31:0] source [0:255];
reg [31:0] destination [0:255];

integer i;
integer passed = 0;
integer failed = 0;

assign rd_data = source[rd_addr];

always @(posedge clk)
    if (wr_en)
        destination[wr_addr] <= wr_data;

apb_dma dut (
    .clk(clk),
    .reset_n(reset_n),
    .psel(psel),
    .penable(penable),
    .pwrite(pwrite),
    .paddr(paddr),
    .pwdata(pwdata),
    .prdata(prdata),
    .pready(pready),
    .irq(irq),
    .rd_addr(rd_addr),
    .rd_data(rd_data),
    .wr_addr(wr_addr),
    .wr_data(wr_data),
    .wr_en(wr_en)
);

task apb_write;
    input [7:0] addr;
    input [31:0] data;
    begin
        @(negedge clk);
        psel = 1;
        pwrite = 1;
        penable = 0;
        paddr = addr;
        pwdata = data;

        @(negedge clk);
        penable = 1;

        @(negedge clk);
        psel = 0;
        penable = 0;
        pwrite = 0;
    end
endtask

task apb_read;
    input [7:0] addr;
    output [31:0] data;
    begin
        @(negedge clk);
        psel = 1;
        pwrite = 0;
        penable = 0;
        paddr = addr;

        @(negedge clk);
        penable = 1;

        @(posedge clk);
        data = prdata;

        @(negedge clk);
        psel = 0;
        penable = 0;
    end
endtask

task check;
    input condition;
    input [255:0] name;
    begin
        if (condition === 1'b1) begin
            $display("%0s: PASS", name);
            passed = passed + 1;
        end else begin
            $display("%0s: FAIL", name);
            failed = failed + 1;
        end
    end
endtask

reg [31:0] status;
reg data_ok;

initial begin
    $dumpfile("logs/dma_wave.vcd");
    $dumpvars(0, tb_apb_dma);

    for (i = 0; i < 256; i = i+1) begin
        source[i] = 32'hA5A50000 + i;
        destination[i] = 0;
    end

    repeat (3) @(negedge clk);
    reset_n = 1;

    apb_read(8'h10, status);
    check(status == 0 && !irq, "RESET TEST");

    apb_write(8'h00, 10);
    apb_write(8'h04, 100);
    apb_write(8'h08, 16);

    apb_read(8'h00, status);
    check(status == 10, "REGISTER TEST");

    apb_write(8'h0C, 1);

    repeat (20) @(negedge clk);

    data_ok = 1;
    for (i = 0; i < 16; i = i+1)
        if (destination[100+i] !== source[10+i])
            data_ok = 0;

    check(data_ok, "DMA TRANSFER TEST");

    check(destination[99] == 0 &&
          destination[116] == 0,
          "TRANSFER BOUNDARY TEST");

    apb_read(8'h10, status);
    check(status == 2, "COMPLETION STATUS TEST");

    check(irq == 1, "DMA INTERRUPT TEST");

    apb_write(8'h14, 1);
    apb_read(8'h10, status);
    check(irq == 0 && status == 0,
          "INTERRUPT CLEAR TEST");

    apb_write(8'h08, 0);
    apb_write(8'h0C, 1);
    apb_read(8'h10, status);
    check(status == 4 && !irq && !wr_en,
          "ZERO LENGTH ERROR TEST");

    apb_write(8'h14, 1);
    apb_write(8'h00, 250);
    apb_write(8'h08, 16);
    apb_write(8'h0C, 1);
    apb_read(8'h10, status);
    check(status == 4 && !irq && !wr_en,
          "ADDRESS RANGE ERROR TEST");

    $display("------------------------");
    $display("Total Tests: %0d", passed+failed);
    $display("Passed: %0d", passed);
    $display("Failed: %0d", failed);

    if (failed != 0)
        $fatal(1, "DMA VALIDATION FAILED");

    $display("DMA VALIDATION: PASS");
    $finish;
end

initial begin
    #100000;
    $fatal(1, "SIMULATION TIMEOUT");
end

endmodule
