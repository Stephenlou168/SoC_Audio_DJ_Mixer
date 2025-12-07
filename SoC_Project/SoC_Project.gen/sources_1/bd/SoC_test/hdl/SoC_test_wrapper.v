//Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
//Copyright 2022-2025 Advanced Micro Devices, Inc. All Rights Reserved.
//--------------------------------------------------------------------------------
//Tool Version: Vivado v.2025.1 (win64) Build 6140274 Thu May 22 00:12:29 MDT 2025
//Date        : Fri Dec  5 13:00:03 2025
//Host        : STEPHEN running 64-bit major release  (build 9200)
//Command     : generate_target SoC_test_wrapper.bd
//Design      : SoC_test_wrapper
//Purpose     : IP block netlist
//--------------------------------------------------------------------------------
`timescale 1 ps / 1 ps

module SoC_test_wrapper
   (BCLK_O,
    DDR_addr,
    DDR_ba,
    DDR_cas_n,
    DDR_ck_n,
    DDR_ck_p,
    DDR_cke,
    DDR_cs_n,
    DDR_dm,
    DDR_dq,
    DDR_dqs_n,
    DDR_dqs_p,
    DDR_odt,
    DDR_ras_n,
    DDR_reset_n,
    DDR_we_n,
    FIXED_IO_ddr_vrn,
    FIXED_IO_ddr_vrp,
    FIXED_IO_mio,
    FIXED_IO_ps_clk,
    FIXED_IO_ps_porb,
    FIXED_IO_ps_srstb,
    IIC_0_scl_io,
    IIC_0_sda_io,
    KYPD_tri_io,
    LED_tri_o,
    MCLK,
    MUTEN_O,
    PBCLK,
    PBDAT,
    RECCLK,
    RECDAT,
    SW_tri_i);
  output [0:0]BCLK_O;
  inout [14:0]DDR_addr;
  inout [2:0]DDR_ba;
  inout DDR_cas_n;
  inout DDR_ck_n;
  inout DDR_ck_p;
  inout DDR_cke;
  inout DDR_cs_n;
  inout [3:0]DDR_dm;
  inout [31:0]DDR_dq;
  inout [3:0]DDR_dqs_n;
  inout [3:0]DDR_dqs_p;
  inout DDR_odt;
  inout DDR_ras_n;
  inout DDR_reset_n;
  inout DDR_we_n;
  inout FIXED_IO_ddr_vrn;
  inout FIXED_IO_ddr_vrp;
  inout [53:0]FIXED_IO_mio;
  inout FIXED_IO_ps_clk;
  inout FIXED_IO_ps_porb;
  inout FIXED_IO_ps_srstb;
  inout IIC_0_scl_io;
  inout IIC_0_sda_io;
  inout [7:0]KYPD_tri_io;
  output [3:0]LED_tri_o;
  output MCLK;
  output MUTEN_O;
  output [0:0]PBCLK;
  output [0:0]PBDAT;
  output [0:0]RECCLK;
  input [0:0]RECDAT;
  input [3:0]SW_tri_i;

  wire [0:0]BCLK_O;
  wire [14:0]DDR_addr;
  wire [2:0]DDR_ba;
  wire DDR_cas_n;
  wire DDR_ck_n;
  wire DDR_ck_p;
  wire DDR_cke;
  wire DDR_cs_n;
  wire [3:0]DDR_dm;
  wire [31:0]DDR_dq;
  wire [3:0]DDR_dqs_n;
  wire [3:0]DDR_dqs_p;
  wire DDR_odt;
  wire DDR_ras_n;
  wire DDR_reset_n;
  wire DDR_we_n;
  wire FIXED_IO_ddr_vrn;
  wire FIXED_IO_ddr_vrp;
  wire [53:0]FIXED_IO_mio;
  wire FIXED_IO_ps_clk;
  wire FIXED_IO_ps_porb;
  wire FIXED_IO_ps_srstb;
  wire IIC_0_scl_i;
  wire IIC_0_scl_io;
  wire IIC_0_scl_o;
  wire IIC_0_scl_t;
  wire IIC_0_sda_i;
  wire IIC_0_sda_io;
  wire IIC_0_sda_o;
  wire IIC_0_sda_t;
  wire [0:0]KYPD_tri_i_0;
  wire [1:1]KYPD_tri_i_1;
  wire [2:2]KYPD_tri_i_2;
  wire [3:3]KYPD_tri_i_3;
  wire [4:4]KYPD_tri_i_4;
  wire [5:5]KYPD_tri_i_5;
  wire [6:6]KYPD_tri_i_6;
  wire [7:7]KYPD_tri_i_7;
  wire [0:0]KYPD_tri_io_0;
  wire [1:1]KYPD_tri_io_1;
  wire [2:2]KYPD_tri_io_2;
  wire [3:3]KYPD_tri_io_3;
  wire [4:4]KYPD_tri_io_4;
  wire [5:5]KYPD_tri_io_5;
  wire [6:6]KYPD_tri_io_6;
  wire [7:7]KYPD_tri_io_7;
  wire [0:0]KYPD_tri_o_0;
  wire [1:1]KYPD_tri_o_1;
  wire [2:2]KYPD_tri_o_2;
  wire [3:3]KYPD_tri_o_3;
  wire [4:4]KYPD_tri_o_4;
  wire [5:5]KYPD_tri_o_5;
  wire [6:6]KYPD_tri_o_6;
  wire [7:7]KYPD_tri_o_7;
  wire [0:0]KYPD_tri_t_0;
  wire [1:1]KYPD_tri_t_1;
  wire [2:2]KYPD_tri_t_2;
  wire [3:3]KYPD_tri_t_3;
  wire [4:4]KYPD_tri_t_4;
  wire [5:5]KYPD_tri_t_5;
  wire [6:6]KYPD_tri_t_6;
  wire [7:7]KYPD_tri_t_7;
  wire [3:0]LED_tri_o;
  wire MCLK;
  wire MUTEN_O;
  wire [0:0]PBCLK;
  wire [0:0]PBDAT;
  wire [0:0]RECCLK;
  wire [0:0]RECDAT;
  wire [3:0]SW_tri_i;

  IOBUF IIC_0_scl_iobuf
       (.I(IIC_0_scl_o),
        .IO(IIC_0_scl_io),
        .O(IIC_0_scl_i),
        .T(IIC_0_scl_t));
  IOBUF IIC_0_sda_iobuf
       (.I(IIC_0_sda_o),
        .IO(IIC_0_sda_io),
        .O(IIC_0_sda_i),
        .T(IIC_0_sda_t));
  IOBUF KYPD_tri_iobuf_0
       (.I(KYPD_tri_o_0),
        .IO(KYPD_tri_io[0]),
        .O(KYPD_tri_i_0),
        .T(KYPD_tri_t_0));
  IOBUF KYPD_tri_iobuf_1
       (.I(KYPD_tri_o_1),
        .IO(KYPD_tri_io[1]),
        .O(KYPD_tri_i_1),
        .T(KYPD_tri_t_1));
  IOBUF KYPD_tri_iobuf_2
       (.I(KYPD_tri_o_2),
        .IO(KYPD_tri_io[2]),
        .O(KYPD_tri_i_2),
        .T(KYPD_tri_t_2));
  IOBUF KYPD_tri_iobuf_3
       (.I(KYPD_tri_o_3),
        .IO(KYPD_tri_io[3]),
        .O(KYPD_tri_i_3),
        .T(KYPD_tri_t_3));
  IOBUF KYPD_tri_iobuf_4
       (.I(KYPD_tri_o_4),
        .IO(KYPD_tri_io[4]),
        .O(KYPD_tri_i_4),
        .T(KYPD_tri_t_4));
  IOBUF KYPD_tri_iobuf_5
       (.I(KYPD_tri_o_5),
        .IO(KYPD_tri_io[5]),
        .O(KYPD_tri_i_5),
        .T(KYPD_tri_t_5));
  IOBUF KYPD_tri_iobuf_6
       (.I(KYPD_tri_o_6),
        .IO(KYPD_tri_io[6]),
        .O(KYPD_tri_i_6),
        .T(KYPD_tri_t_6));
  IOBUF KYPD_tri_iobuf_7
       (.I(KYPD_tri_o_7),
        .IO(KYPD_tri_io[7]),
        .O(KYPD_tri_i_7),
        .T(KYPD_tri_t_7));
  SoC_test SoC_test_i
       (.BCLK_O(BCLK_O),
        .DDR_addr(DDR_addr),
        .DDR_ba(DDR_ba),
        .DDR_cas_n(DDR_cas_n),
        .DDR_ck_n(DDR_ck_n),
        .DDR_ck_p(DDR_ck_p),
        .DDR_cke(DDR_cke),
        .DDR_cs_n(DDR_cs_n),
        .DDR_dm(DDR_dm),
        .DDR_dq(DDR_dq),
        .DDR_dqs_n(DDR_dqs_n),
        .DDR_dqs_p(DDR_dqs_p),
        .DDR_odt(DDR_odt),
        .DDR_ras_n(DDR_ras_n),
        .DDR_reset_n(DDR_reset_n),
        .DDR_we_n(DDR_we_n),
        .FIXED_IO_ddr_vrn(FIXED_IO_ddr_vrn),
        .FIXED_IO_ddr_vrp(FIXED_IO_ddr_vrp),
        .FIXED_IO_mio(FIXED_IO_mio),
        .FIXED_IO_ps_clk(FIXED_IO_ps_clk),
        .FIXED_IO_ps_porb(FIXED_IO_ps_porb),
        .FIXED_IO_ps_srstb(FIXED_IO_ps_srstb),
        .IIC_0_scl_i(IIC_0_scl_i),
        .IIC_0_scl_o(IIC_0_scl_o),
        .IIC_0_scl_t(IIC_0_scl_t),
        .IIC_0_sda_i(IIC_0_sda_i),
        .IIC_0_sda_o(IIC_0_sda_o),
        .IIC_0_sda_t(IIC_0_sda_t),
        .KYPD_tri_i({KYPD_tri_i_7,KYPD_tri_i_6,KYPD_tri_i_5,KYPD_tri_i_4,KYPD_tri_i_3,KYPD_tri_i_2,KYPD_tri_i_1,KYPD_tri_i_0}),
        .KYPD_tri_o({KYPD_tri_o_7,KYPD_tri_o_6,KYPD_tri_o_5,KYPD_tri_o_4,KYPD_tri_o_3,KYPD_tri_o_2,KYPD_tri_o_1,KYPD_tri_o_0}),
        .KYPD_tri_t({KYPD_tri_t_7,KYPD_tri_t_6,KYPD_tri_t_5,KYPD_tri_t_4,KYPD_tri_t_3,KYPD_tri_t_2,KYPD_tri_t_1,KYPD_tri_t_0}),
        .LED_tri_o(LED_tri_o),
        .MCLK(MCLK),
        .MUTEN_O(MUTEN_O),
        .PBCLK(PBCLK),
        .PBDAT(PBDAT),
        .RECCLK(RECCLK),
        .RECDAT(RECDAT),
        .SW_tri_i(SW_tri_i));
endmodule
