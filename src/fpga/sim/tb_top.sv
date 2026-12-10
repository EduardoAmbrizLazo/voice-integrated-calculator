// Testbench for the display driver: sends the same packets the MCU sends, acts
// as the SSD1306 on the I2C bus, and prints the picture it received as ASCII
// art

`timescale 1ns/1ps
module tb_top;
    logic sck = 0, mosi = 0, cs_n = 1;
    tri1  scl, sda;                          // pull-ups
    logic ack_drive = 0;
    wire  led;
    assign sda = ack_drive ? 1'b0 : 1'bz;

    top dut (.spi_sck(sck), .spi_mosi(mosi), .spi_cs_n(cs_n), .oled_scl(scl), .oled_sda(sda), .led(led));
    defparam dut.u_ref.PWR_BITS = 8;         // skip the 175 ms power-up wait

    // ---------------- SPI master (312.5 kHz, mode 0) ----------------
    task automatic spi_byte(input logic [7:0] b);
        for (int i = 7; i >= 0; i--) begin
            mosi = b[i]; #1600 sck = 1; #1600 sck = 0;
        end
    endtask
    task automatic pkt_text(input logic [7:0] x, input logic [7:0] cfg, input string s);
        cs_n = 0; #1600;
        spi_byte(8'h02); spi_byte(x); spi_byte(cfg);
        foreach (s[i]) spi_byte(s[i]);
        #1600 cs_n = 1; #10000;
    endtask
    task automatic pkt1(input logic [7:0] op);
        cs_n = 0; #1600; spi_byte(op); #1600 cs_n = 1; #10000;
    endtask

    // ---------------- SSD1306 model: I2C slave that records data bytes ----------------
    logic [7:0] gram [0:1023];
    logic [7:0] sh;
    int         nbit, nbyte, ptr, frames = 0;
    logic       in_xfer = 0, is_data;

    always @(negedge sda) if (scl === 1'b1) begin in_xfer = 1; nbit = 0; nbyte = 0; end   // START
    always @(posedge sda) if (scl === 1'b1 && in_xfer) begin                              // STOP
        in_xfer = 0;
        if (is_data && ptr == 1024) frames++;
    end
    always @(posedge scl) if (in_xfer) begin
        if (nbit < 8) begin sh = {sh[6:0], sda}; nbit++; end
        else begin                                           // ACK slot just clocked
            nbit = 0;
            if (nbyte == 0)      assert (sh == 8'h78) else $error("bad I2C address %h", sh);
            else if (nbyte == 1) begin is_data = (sh == 8'h40); if (is_data) ptr = 0; end
            else if (is_data && ptr < 1024) gram[ptr++] = sh;
            nbyte++;
        end
    end
    always @(negedge scl) ack_drive <= in_xfer && (nbit == 8);   // pull SDA low for the ACK slot

    task automatic show;
        for (int y = 0; y < 64; y++) begin
            string line = "";
            for (int x = 0; x < 128; x++) line = {line, gram[(y / 8) * 128 + x][y % 8] ? "#" : "."};
            $display("%s", line);
        end
    endtask

    initial begin
        #200000;                              // reset + boot script
        pkt1(8'h01);
        pkt_text(8'd1,  8'h10, "CALCULATOR");         // page 0, scale 1
        pkt_text(8'd1,  8'h11, "7 * 6 =");            // page 1, scale 1
        pkt_text(8'd1,  8'h32, "  42   ");            // page 2, scale 3
        pkt_text(8'd1,  8'h17, "HEARD: EQUALS");      // page 7, scale 1
        wait (frames >= 1);
        frames = 0;
        wait (frames >= 2);                   // two complete frames after the last packet
        show();
        if (led) $display("FAIL: NACK flag set"); else $display("I2C acknowledged; %0d frames", frames);
        $finish;
    end
endmodule
