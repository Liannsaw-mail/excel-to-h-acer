/**************************************************************************/
/*                                                                        */
/*  Copyright (C) 2000-2020, Phison Electronics Corp., Inc.               */
/*  All rights reserved                                                   */
/*                                                                        */
/*  The content of this document is confidential and shall be applied     */
/*  subject to the terms and conditions of the license agreement and      */
/*  other applicable laws. Any unauthorized access, use or disclosure     */
/*  of this document is strictly prohibited and may be punishable         */
/*  under laws.                                                           */
/*                                                                        */
/*  info_blk.h                                                            */
/*                                                                        */
/**************************************************************************/
#ifndef _INFO_BLK_H_
#define _INFO_BLK_H_


/*==================================================
Related modules declaration
==================================================*/
#include "comm_lib/misc/info_blk_def.h"


#pragma pack(1)
typedef struct INFO_BLOCK_COMMON_CONFIG0            INFO_BLOCK_COMMON_CONFIG0, *INFO_BLOCK_COMMON_CONFIG0_PTR;
struct INFO_BLOCK_COMMON_CONFIG0
{
    U8 name[6];   // 0,1,0x50,0x00,0x00,0xFF,0xFF,InfoBlock Title Byte
                     // 1,1,0x68,0x00,0x00,0xFF,0xFF
                     // 2,1,0x49,0x00,0x00,0xFF,0xFF
                     // 3,1,0x73,0x00,0x00,0xFF,0xFF
                     // 4,1,0x4F,0x00,0x00,0xFF,0xFF
                     // 5,1,0x6E,0x00,0x00,0xFF,0xFF
    U8 snumber[20];   // 6,20,0x00,0x00,0x00,0xFF,0xFF,Identify - Serail Number
    U8 version[8];   // 26,8,0x00,0x00,0x00,0xFF,0xFF,Identify - Firmware version
    U8 mnumber[40];   // 34,1,0x50,0x00,0x00,0xFF,0xFF,Identify - Model Number NVME Byte 24..63 ATA Word 27..46 0 : Invalid, does not need apply to FW, used FW default value
                     // 35,1,0x48,0x00,0x00,0xFF,0xFF
                     // 36,1,0x49,0x00,0x00,0xFF,0xFF
                     // 37,1,0x53,0x00,0x00,0xFF,0xFF
                     // 38,1,0x4F,0x00,0x00,0xFF,0xFF
                     // 39,1,0x4E,0x00,0x00,0xFF,0xFF
                     // 40,1,0x20,0x00,0x00,0xFF,0xFF
                     // 41,1,0x53,0x00,0x00,0xFF,0xFF
                     // 42,1,0x53,0x00,0x00,0xFF,0xFF
                     // 43,1,0x44,0x00,0x00,0xFF,0xFF
                     // 44,1,0x20,0x00,0x00,0xFF,0xFF
                     // 45,1,0x45,0x00,0x00,0xFF,0xFF
                     // 46,1,0x32,0x00,0x00,0xFF,0xFF
                     // 47,1,0x38,0x00,0x00,0xFF,0xFF
                     // 48,26,0x00,0x00,0x00,0xFF,0xFF
    union
    {
        U8 all;
        struct
        {
            U8 if_1_nvme_else_sata: 1;
            U8 rsv: 7;
        };
    } Interface;   // 74,1,0x01,0x00,0x00,0xFF,0xFF,Bit 0 : if 1 = NVME else SATA Bit 1..7 : RSV
    U8 Reserved;   // 75,1,0x00,0x00,0x00,0xFF,0xFF
    U64 lbasize;   // 76,8,0x00,0x00,0x00,0xFF,0xFF,Identify - Device Capacity
    U8 formfactor;   // 84,1,0x00,0x00,0x00,0xFF,0xFF,1h : 5.25 inch 2h : 3.5 inch 3h : 2.5 inch 4h : 1.8 inch 5h : Less than 1.8 inch 6h : mSATA 7h : M.2 8h : MicroSSD 9h : Cfast Ah : Add-in Card
    U8 Reserved_1[19];   // 85,19,0x00,0x00,0x00,0xFF,0xFF
    U32 d1_max_pecycle;   // 104,4,0x00007530,0x00,0x00,0xFF,0xFF,D3 Max Program/Erase Cycle
    U32 d3_max_pecycle;   // 108,4,0x00,0x00,0x00,0xFF,0xFF,D1 Max Program/Erase Cycle
    U8 Reserved_2[20];   // 112,20,0x00,0x00,0x00,0xFF,0xFF
    union
    {
        U8 all;
        struct
        {
            U8 en_abort_wr_after_wp: 1;
            U8 en_dummy_wr_after_wp: 1;
            U8 en_used_gpio_to_cfg_wp: 1;
            U8 rsv: 5;
        };
    } wp_config;   // 132,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : en_abort_wr_after_wp Bit 1 : en_dummy_wr_after_wp Bit 2 : en_used_gpio_to_cfg_wp Bit 3..7 : RSV
    U8 assert_handle;   // 133,1,0x00,0x00,0x00,0xFF,0xFF,Assert Handle
    U8 Reserved_3[20];   // 134,20,0x00,0x00,0x00,0xFF,0xFF
    U8 cid;   // 154,1,0x16,0x00,0x00,0xFF,0xFF,Customer ID
    U8 sub_cid;   // 155,1,0x20,0x00,0x00,0xFF,0xFF,Customer SUB ID
    U8 Reserved_4[21];   // 156,21,0x00,0x00,0x00,0xFF,0xFF
    union
    {
        U8 all;
        struct
        {
            U8 tcg_opal_2: 1;
            U8 tcg_pyrite_1: 1;
            U8 tcg_pyrite_2: 1;
            U8 tcg_ruby: 1;
            U8 tcg_kpio: 1;
            U8 tcg_cnl: 1;
            U8 rsv: 2;
        };
    } tcg_ssc;   // 177,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : tcg_opal_2 Bit 1 : tcg_pyrite_1 Bit 2 : tcg_pyrite_2 Bit 3 : tcg_ruby Bit 4 : tcg_kpio Bit 5 : tcg_cnl Bit 6..7 : RSV
    U16 tcg_mbr_size;   // 178,2,0x0080,0x00,0x00,0xFF,0xFF,SIZE of MBR
    U8 tcg_msid[32];   // 180,32,0x00,0x00,0x00,0xFF,0xFF,TCG MSID
    SEC_CFG sec;   // 212,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : ieee1667 Bit 1 : user_data_encrypted Bit 2 : RSV Bit 3 : tcg_fw_dl_port Bit 4..6 : RSV2 Bit 7 : fips_enable
    union
    {
        U8 all;
        struct
        {
            U8 en_cmd_log: 1;
            U8 save_cmd_log: 1;
            U8 rsv: 1;
            U8 unlock_jtag: 1;
            U8 rsv_1: 4;
        };
    } fw_feat_setting0_cfg;   // 213,1,0x01,0x00,0x00,0xFF,0xFF,Bit 0 : en_cmd_log Bit 1 : save_cmd_log Bit 2 : RSV Bit 3: unlock_jtag Bit 4..7 : RSV
    U8 Reserved_5[38];   // 214,38,0x00,0x00,0x00,0xFF,0xFF
    U16 info_ver;   // 252,2,0x0015,0x00,0x00,0xFF,0xFF,InfoBlock Version
    U16 info_format_rev;   // 254,2,0x00,0x00,0x00,0xFF,0xFF,InfoBlock Format revision
    U8 Throttling_Setting;   // 256,1,0x00,0x00,0x00,0xFF,0xFF,Unify info block item. E28 not used
    U8 TMT1[2];   // 257,2,0x00,0x00,0x00,0xFF,0xFF
    U8 TMT2[2];   // 259,2,0x00,0x00,0x00,0xFF,0xFF
    U8 Over[2];   // 261,2,0x00,0x00,0x00,0xFF,0xFF
    U8 Under[2];   // 263,2,0x00,0x00,0x00,0xFF,0xFF
    U8 WCTEMP[2];   // 265,2,0x00,0x00,0x00,0xFF,0xFF
    U8 CCTEMP[2];   // 267,2,0x00,0x00,0x00,0xFF,0xFF
    U8 Protect[2];   // 269,2,0x00,0x00,0x00,0xFF,0xFF
    U8 Abort[2];   // 271,2,0x00,0x00,0x00,0xFF,0xFF
    U8 Shut_down[2];   // 273,2,0x00,0x00,0x00,0xFF,0xFF
    U8 MXTMT[2];   // 275,2,0x00,0x00,0x00,0xFF,0xFF
    U8 MNTMT[2];   // 277,2,0x00,0x00,0x00,0xFF,0xFF
    U8 CTRL_TMT1[2];   // 279,2,0x00,0x00,0x00,0xFF,0xFF
    U8 CTRL_TMT2[2];   // 281,2,0x00,0x00,0x00,0xFF,0xFF
    U8 CTRL_Protect[2];   // 283,2,0x00,0x00,0x00,0xFF,0xFF
    U8 CTRL_Abort[2];   // 285,2,0x00,0x00,0x00,0xFF,0xFF
    U8 CTRL_Shutdown[2];   // 287,2,0x00,0x00,0x00,0xFF,0xFF
    U8 Hysteresis;   // 289,1,0x00,0x00,0x00,0xFF,0xFF
    U8 Time_to_trigger_thermal_sensor;   // 290,1,0x00,0x00,0x00,0xFF,0xFF
    U8 External_TS_to_Flash_Offset;   // 291,1,0x00,0x00,0x00,0xFF,0xFF
    U8 Flash_TjToTc;   // 292,1,0x00,0x00,0x00,0xFF,0xFF
    U8 CTRL_Tj_to_Tc;   // 293,1,0x00,0x00,0x00,0xFF,0xFF
    U8 TMT_Formula_lower;   // 294,1,0x00,0x00,0x00,0xFF,0xFF
    U8 TMT_Formula_higher;   // 295,1,0x00,0x00,0x00,0xFF,0xFF
    U8 TMT_Formula_Constant;   // 296,1,0x00,0x00,0x00,0xFF,0xFF
    U8 TT_Reserved[87];   // 297,87,0x00,0x00,0x00,0xFF,0xFF
    U8 MP_Reserved[128];   // 384,128,0x00,0x00,0x00,0xFF,0xFF,MP Data
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_COMMON_CONFIG0) % 512 == 0U, INFO_BLOCK_COMMON_CONFIG0_wrong_size);
typedef struct INFO_BLOCK_COMMON_CONFIG1            INFO_BLOCK_COMMON_CONFIG1, *INFO_BLOCK_COMMON_CONFIG1_PTR;
struct INFO_BLOCK_COMMON_CONFIG1
{
    U8 kernel_debug_mode;   // 512,1,0x00,0x00,0x00,0xFF,0xFF,kernel debug mode
    union
    {
        U8 all;
        struct
        {
            U8 buffer_lc_size: 4;
            U8 buffer_num: 2;
            U8 buffer_type: 1;
            U8 rsv: 1;
        };
    } Cmd_Log_Buffer_Setting;   // 513,1,0x21,0x00,0x00,0xFF,0xFF,Bit 0..3 : Buffer LC Size Bit 4..5 : Buffer Num Bit 6 : Buffer Type Bit 7 : RSV
    union
    {
        U8 all;
        struct
        {
            U8 buffer_lc_size: 4;
            U8 buffer_num: 2;
            U8 rsv: 2;
        };
    } Drv_Log_Buffer_Setting;   // 514,1,0x33,0x00,0x00,0xFF,0xFF,Bit 0..3 : Buffer LC Size Bit 4..5 : Buffer Num Bit 6..7 : RSV
    U8 INTEGRATION_DRV_LOG;   // 515,1,0x00,0x00,0x00,0xFF,0xFF,Integration test drive log
    U8 Reserved[28];   // 516,28,0x00,0x00,0x00,0xFF,0xFF
    U16 cpu_long_period;   // 544,2,0x00,0x00,0x00,0xFF,0xFF
    U16 cpu_mid_period;   // 546,2,0x00,0x00,0x00,0xFF,0xFF
    U16 cpu_short_period;   // 548,2,0x00,0x00,0x00,0xFF,0xFF
    U16 flh_long_period;   // 550,2,0x00,0x00,0x00,0xFF,0xFF
    U16 flh_short_period;   // 552,2,0x00,0x00,0x00,0xFF,0xFF
    U8 Reserved_1[2];   // 554,2,0x00,0x00,0x00,0xFF,0xFF
    U8 hyst_cold;   // 556,1,0x02,0x02,0xFF,0xFF,0xFF
    U8 hyst_hot;   // 557,1,0x02,0x02,0xFF,0xFF,0xFF
    U8 Reserved_2[2];   // 558,2,0x00,0x00,0x00,0xFF,0xFF
    U16 thres_cold_abort;   // 560,2,0x00E9,0x00E9,0x00,0xFF,0xFF
    U16 thres_cold_abort_exit;   // 562,2,0xFFFF,0xFFFF,0x00,0xFF,0xFF
    U16 thres_tmt1;   // 564,2,0x0165,0x0165,0x00,0xFF,0xFF
    U16 thres_tmt1_exit;   // 566,2,0x0162,0x0162,0x00,0xFF,0xFF
    U16 thres_tmt2;   // 568,2,0x0167,0x0167,0x00,0xFF,0xFF
    U16 thres_tmt2_exit;   // 570,2,0x0162,0x0162,0x00,0xFF,0xFF
    U16 thres_protect;   // 572,2,0x0169,0x0169,0x00,0xFF,0xFF
    U16 thres_protect_exit;   // 574,2,0x0162,0x0162,0x00,0xFF,0xFF
    U16 thres_abort;   // 576,2,0xFFFF,0xFFFF,0x00,0xFF,0xFF
    U16 thres_abort_exit;   // 578,2,0x0162,0x0162,0x00,0xFF,0xFF
    U16 thres_fatal;   // 580,2,0x016C,0x016C,0x00,0xFF,0xFF
    U16 thres_eg_fatal;   // 582,2,0x016D,0x016D,0x00,0xFF,0xFF
    U8 Reserved_3[20];   // 584,20,0x00,0x00,0x00,0xFF,0xFF
    U16 thres_flh_cold_abort;   // 604,2,0x00E9,0x00E9,0x00,0xFF,0xFF
    U16 thres_flh_cold_abort_exit;   // 606,2,0xFFFF,0xFFFF,0x00,0xFF,0xFF
    U8 Reserved_4[8];   // 608,8,0x00,0x00,0x00,0xFF,0xFF
    U16 thres_flh_protect;   // 616,2,0x0169,0x0169,0x00,0xFF,0xFF
    U16 thres_flh_protect_exit;   // 618,2,0x0162,0x0162,0x00,0xFF,0xFF
    U16 thres_flh_abort;   // 620,2,0xFFFF,0xFFFF,0x00,0xFF,0xFF
    U16 thres_flh_abort_exit;   // 622,2,0x0162,0x0162,0x00,0xFF,0xFF
    U16 thres_flh_fatal;   // 624,2,0x016B,0x016B,0x00,0xFF,0xFF
    U16 thres_flh_eg_fatal;   // 626,2,0x016D,0x016D,0x00,0xFF,0xFF
    U8 Reserved_5[20];   // 628,20,0x00,0x00,0x00,0xFF,0xFF
    U16 thres_cpu_cold_abort;   // 648,2,0x00E9,0x00E9,0x00,0xFF,0xFF
    U16 thres_cpu_cold_abort_exit;   // 650,2,0x00ED,0x00ED,0x00,0xFF,0xFF
    U16 thres_cpu_tmt1;   // 652,2,0x017F,0x017F,0x00,0xFF,0xFF
    U16 thres_cpu_tmt1_exit;   // 654,2,0x0176,0x0176,0x00,0xFF,0xFF
    U16 thres_cpu_tmt2;   // 656,2,0x0184,0x0184,0x00,0xFF,0xFF
    U16 thres_cpu_tmt2_exit;   // 658,2,0x0176,0x0176,0x00,0xFF,0xFF
    U16 thres_cpu_protect;   // 660,2,0x0187,0x0187,0x00,0xFF,0xFF
    U16 thres_cpu_protect_exit;   // 662,2,0x0176,0x0176,0x00,0xFF,0xFF
    U16 thres_cpu_abort;   // 664,2,0x0189,0x0189,0x00,0xFF,0xFF
    U16 thres_cpu_abort_exit;   // 666,2,0x0176,0x0176,0x00,0xFF,0xFF
    U16 thres_cpu_fatal;   // 668,2,0x018B,0x018B,0x00,0xFF,0xFF
    U16 thres_cpu_eg_fatal;   // 670,2,0x018D,0x018D,0x00,0xFF,0xFF
    U8 Reserved_6[20];   // 672,20,0x00,0x00,0x00,0xFF,0xFF
    U8 disable_cop0_wfi;   // 692,1,0x00,0x00,0x00,0xFF,0xFF
    U8 disable_rng;   // 693,1,0x00,0x00,0x00,0xFF,0xFF
    U8 disable_lock_io;   // 694,1,0x00,0x00,0x00,0xFF,0xFF
    U8 disable_fphy_shutdown;   // 695,1,0x00,0x00,0x00,0xFF,0xFF
    U8 pwm_rsv_setting_0;   // 696,1,0x00,0x00,0x00,0xFF,0xFF
    U8 pwm_rsv_setting_1;   // 697,1,0x00,0x00,0x00,0xFF,0xFF
    U8 pwm_rsv_setting_2;   // 698,1,0x00,0x00,0x00,0xFF,0xFF
    U16 cpu_src_clk;   // 699,2,0x00,0x00,0x00,0xFF,0xFF
    U16 sys_src_clk;   // 701,2,0x00,0x00,0x00,0xFF,0xFF
    U16 default_cpu_clk;   // 703,2,0x00,0x00,0x00,0xFF,0xFF
    U16 default_sys_clk;   // 705,2,0x00,0x00,0x00,0xFF,0xFF
    U8 cpu_clk_div;   // 707,1,0x10,0x10,0x00,0xFF,0xFF
    U8 sys_clk_div;   // 708,1,0x10,0x10,0x00,0xFF,0xFF
    U8 sec_clk_div;   // 709,1,0x10,0x10,0x00,0xFF,0xFF
    U8 cop0_clk_div;   // 710,1,0x10,0x10,0x00,0xFF,0xFF
    U8 pke_clk_div;   // 711,1,0x10,0x10,0x00,0xFF,0xFF
    U8 pip_clk_div;   // 712,1,0x10,0x10,0x00,0xFF,0xFF
    U8 pcie_gen;   // 713,1,0x05,0x00,0x00,0xFF,0xFF
    U8 apu_rw_lock;   // 714,1,0x00,0x00,0x00,0xFF,0xFF
    U8 mtq_delay;   // 715,1,0x00,0x00,0x00,0xFF,0xFF
    U8 force_tt_state;   // 716,1,0x00,0x00,0x00,0xFF,0xFF
    U8 enter_lpm;   // 717,1,0x00,0x00,0x00,0xFF,0xFF
    U8 ps_pwm_en;   
    U8 hp_temp_warning_en;
    U8 Reserved_7[175];   // 718,177,0x00,0x00,0x00,0xFF,0xFF
    U16 sensor1_over_threshold;   // 895,2,0xFFFF,0xFFFF,0x00,0xFF,0xFF,Over Temperature Threshold (in degrees Kelvin)
    U16 sensor1_under_threshold;   // 897,2,0x00,0x00,0x00,0xFF,0xFF,Under Temperature Threshold (in degrees Kelvin)
    U16 sensor2_over_threshold;   // 899,2,0xFFFF,0xFFFF,0x00,0xFF,0xFF,Over Temperature Threshold (in degrees Kelvin)
    U16 sensor2_under_threshold;   // 901,2,0x00,0x00,0x00,0xFF,0xFF,Under Temperature Threshold (in degrees Kelvin)
    U16 sensor3_over_threshold;   // 903,2,0x00,0x00,0x00,0xFF,0xFF,Over Temperature Threshold (in degrees Kelvin)
    U16 sensor3_under_threshold;   // 905,2,0x00,0x00,0x00,0xFF,0xFF,Under Temperature Threshold (in degrees Kelvin)
    U8 Reserved_8[5];   // 907,5,0x00,0x00,0x00,0xFF,0xFF
    U16 pwm_period_ms;
// 912,2,0x00FA,0x00FA,0x00,0xFF,0xFF
// 914,2,0x00FA,0x00FA,0x00,0xFF,0xFF
// 916,2,0x01C2,0x01C2,0x00,0xFF,0xFF
// 918,2,0x01C2,0x01C2,0x00,0xFF,0xFF
    U8 Reserved_9[6];
    U16 pwm_tmt0_high_period_ms;   // 920,2,0x00FA,0x00FA,0x00,0xFF,0xFF
    U16 pwm_tmt1_high_period_ms;   // 922,2,0x00FA,0x00FA,0x00,0xFF,0xFF
    U16 pwm_tmt2_high_period_ms;   // 924,2,0x0096,0x0096,0x00,0xFF,0xFF
    U16 pwm_protect_high_period_ms;   // 926,2,0x0032,0x0032,0x00,0xFF,0xFF
    U16 update_temp_period_ms;   // 928,2,0x03E8,0x03E8,0x00,0xFF,0xFF
    U8 Reserved_10[6];   // 930,22,0x00,0x00,0x00,0xFF,0xFF
    U16 pwm_ps0_high_period_ms;
    U16 pwm_ps1_high_period_ms;
    U16 pwm_ps2_high_period_ms;
    U8 Reserved_11[10];
    U8 Throttling_Freq[2];   // 952,2,0x0005,0x00,0x00,0xFF,0xFF,Throttling Frequency (unit : s)
    U8 TMT_Stable[2];   // 954,2,0x0161,0x00,0x00,0xFF,0xFF,Thermal Management Temperature stable (in degrees Kelvin)
    U8 TMT_Delta[2];   // 956,2,0x00,0x00,0x00,0xFF,0xFF,Temperature offset from thermal sensor to flash temperature
    U8 Throttling_Seting;   // 958,1,0x01,0x01,0x00,0xFF,0xFF,Throttling_Seting
    U8 Reserved_12;   // 959,1,0x00,0x00,0x00,0xFF,0xFF
    U8 Reserved_13[2];   // 960,2,0x00,0x00,0x00,0xFF,0xFF
    U16 under_threshold;   // 962,2,0x00,0x00,0x00,0xFF,0xFF,Under Temperature Threshold (in degrees Kelvin)
    U8 lpm1_en;   // 964,1,0x01,0x00,0x00,0xFF,0xFF,Enable LPM 1.0
    U8 lpm3_en;   // 965,1,0x01,0x00,0x00,0xFF,0xFF,Enable LPM 3.0
    U8 lpm5_en;   // 966,1,0x01,0x00,0x00,0xFF,0xFF,Enable LPM 5.2
    U8 Reserved_14;   // 967,1,0x00,0x00,0x00,0xFF,0xFF
    U8 PFAIL_TEST_TIME[2];   // 968,2,0x00,0x00,0x00,0xFF,0xFF,Pfail test time
    U8 PFAIL_CAPACITOR_VALUE[2];   // 970,2,0x00,0x00,0x00,0xFF,0xFF,power cap capacitor value
    U8 PANIC_DUMP_TIME[2];   // 972,2,0x00,0x001E,0x00,0xFF,0xFF,Timer for panic dump in second scale. Set 0xFFFF to disable panic dump
    U8 lpm_trig_cop1_lpm_mode_en;
    U8 Reserved_15;   // 974,2,0x00,0x00,0x00,0xFF,0xFF
    U8 LP_STARTTime[2];   // 976,2,0x003C,0x00,0x00,0xFF,0xFF,Timer for start low power mode after power on time (s).
    U8 LPM_WakeUpTime[2];   // 978,2,0x00,0x0708,0x00,0xFF,0xFF,Timer for wakeup from low power mode (s).
    U8 Reserved_16[2];   // 980,2,0x00,0x00,0x00,0xFF,0xFF
    U8 pmic_bulk1_ovp_chk_en;   // 982,1,0x00,0x00,0x00,0xFF,0xFF,Switch to control whether to check pmic bulk1 ovp or not
    U8 modern_standby_en;   // 983,1,0x00,0x01,0x00,0xFF,0xFF,Switch to control whether to enter lpm after shutdown or not
    U8 ps0_to_lpm;   // 984,1,0x00,0x00,0x00,0xFF,0xFF,power state 0 correspond LPM
    U8 ps1_to_lpm;   // 985,1,0x00,0x00,0x00,0xFF,0xFF,power state 1 correspond LPM
    U8 ps2_to_lpm;   // 986,1,0x00,0x00,0x00,0xFF,0xFF,power state 2 correspond LPM
    U8 ps3_to_lpm;   // 987,1,0x00,0x00,0x00,0xFF,0xFF,power state 3 correspond LPM
    U8 ps4_to_lpm;   // 988,1,0x00,0x00,0x00,0xFF,0xFF,power state 4 correspond LPM
    U8 ps5_to_lpm;   // 989,1,0x00,0x00,0x00,0xFF,0xFF,power state 5 correspond LPM
    U8 ps6_to_lpm;   // 990,1,0x00,0x00,0x00,0xFF,0xFF,power state 6 correspond LPM
    U8 ps7_to_lpm;   // 991,1,0x00,0x00,0x00,0xFF,0xFF,power state 7 correspond LPM
    U8 PD0_WUTime[2];   // 992,2,0x0000,0x00,0x00,0xFF,0xFF,Timer for PD1 Wake Up time (ms).
    U8 PD1_WUTime[2];   // 994,2,0x2A30,0x00,0x00,0xFF,0xFF,Timer for PD1 Wake Up time (ms).
    U8 PD2_WUTime[2];   // 996,2,0x2A30,0x00,0x00,0xFF,0xFF,Timer for PD2 Wake Up time (ms).
    U8 PD3_WUTime[2];   // 998,2,0x2A30,0x00,0x00,0xFF,0xFF,Timer for PD3 Wake Up time (s).
    U8 PD5_WUTime[2];   // 1000,2,0x2A30,0x00,0x00,0xFF,0xFF,Timer for PD5Wake Up time (s).
    U8 PD5_1_WUTime[2];   // 1002,2,0x2A30,0x00,0x00,0xFF,0xFF,Timer for PD5_1 Wake Up time (s).
    U8 PD5_2_WUTime[2];   // 1004,2,0x2A30,0x00,0x00,0xFF,0xFF,Timer for PD5_2 Wake Up time (s).
    U8 Reserved_17[2];   // 1006,2,0x00,0x00,0x00,0xFF,0xFF
    U8 PD0_ENTime[2];   // 1008,2,0x03E8,0x00,0x00,0xFF,0xFF,Timer to enter PD0 state (ms).
    U8 PD1_ENTime[2];   // 1010,2,0x0064,0x00,0x00,0xFF,0xFF,Timer to enter PD1 state (ms).
    U8 PD2_ENTime[2];   // 1012,2,0x0064,0x00,0x00,0xFF,0xFF,Timer to enter PD2 state (ms).
    U8 PD3_ENTime[2];   // 1014,2,0x0064,0x00,0x00,0xFF,0xFF,Timer to enter PD3 state (ms).
    U8 PD5_ENTime[2];   // 1016,2,0x0064,0x00,0x00,0xFF,0xFF,Timer to enter PD5 state (ms).
    U8 PD5_1_ENTime[2];   // 1018,2,0x0064,0x00,0x00,0xFF,0xFF,Timer to enter PD5_1 state (ms).
    U8 PD5_2_ENTime[2];   // 1020,2,0x0064,0x00,0x00,0xFF,0xFF,Timer to enter PD5_2 state (ms).
    U8 Reserved_18[2];   // 1022,2,0x00,0x00,0x00,0xFF,0xFF
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_COMMON_CONFIG1) % 512 == 0U, INFO_BLOCK_COMMON_CONFIG1_wrong_size);
typedef struct INFO_BLOCK_NVME_CONFIG0            INFO_BLOCK_NVME_CONFIG0, *INFO_BLOCK_NVME_CONFIG0_PTR;
struct INFO_BLOCK_NVME_CONFIG0
{
    NVME_IDFY_OACS oacs;   // 1024,2,0x0017,0x00,0x00,0xFF,0xFF,Bit 0 : supports Security Send and Security Receive Bit 1 : supports Format NVM Bit 2 : supports Firmware Commit and Firmware Image Download Bit 3 : supports Namespace Management and Namespace Attachment Bit 4 : supports Device Self-test command Bit 5 : supports Directives Bit 6 : supports NVMe-MI Send and NVMe-MI Receive Bit 7 : supports Virtualization Management Bit 8 : supports Doorbell Buffer Config command Bit 9 : supports Get LBA Status capability Bit 10 : supports Command and Feature Lockdown Bit 11..15 : RSV
    NVME_IDFY_OACS oacs_vf;   // 1026,2,0x0000,0x00,0x00,0xFF,0xFF,Bit 0 : supports Security Send and Security Receive Bit 1 : supports Format NVM Bit 2 : supports Firmware Commit and Firmware Image Download Bit 3 : supports Namespace Management and Namespace Attachment Bit 4 : supports Device Self-test command Bit 5 : supports Directives Bit 6 : supports NVMe-MI Send and NVMe-MI Receive Bit 7 : supports Virtualization Management Bit 8 : supports Doorbell Buffer Config command Bit 9 : supports Get LBA Status capability Bit 10 : supports Command and Feature Lockdown Bit 11..15 : RSV
    NVME_RESCAP rescap;   // 1028,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : supports Persist Through Power Loss capability Bit 1 : supports Write Exclusive reservation type Bit 2 : supports Exclusive Access reservation type Bit 3 : supports Write Exclusive – Registrants Only reservation type Bit 4 : supports Exclusive Access – Registrants Only reservation type Bit 5 : supports Write Exclusive – All Registrants reservation type Bit 6 : supports Exclusive Access – All Registrants reservation type Bit 7 : supports Ignore Existing Key
    NVME_IDFY_FRMW frmw;   // 1029,1,0x14,0x00,0x00,0xFF,0xFF,Bit 0 : the first firmware slot (slot 1) is read only Bit 1..3 : the number of firmware slots that the controller supports Bit 4 : supports firmware activation without a reset Bit 5 : supports Multiple Update Detection Bit 6..7 : RSV
    NVME_IDFY_LPA lpa;   // 1030,1,0x3E,0x00,0x00,0xFF,0xFF,Bit 0 : supports SMART log page on a per namespace basis Bit 1 : supports Commands Supported and Effects log page Bit 2 : supports extended data for Get Log Page Bit 3 : supports Telemetry feature Bit 4 : supports Persistent Event log Bit 5 : supports CEL scope Bit 6 : supports Telemetry data area 4 Bit 7 : RSV
    NVME_IDFY_LPA lpa_vf;   // 1031,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : supports SMART log page on a per namespace basis Bit 1 : supports Commands Supported and Effects log page Bit 2 : supports extended data for Get Log Page Bit 3 : supports Telemetry feature Bit 4 : supports Persistent Event log Bit 5 : supports CEL scope Bit 6 : supports Telemetry data area 4 Bit 7 : RSV
    NVME_IDFY_OAES oaes;   // 1032,2,0x0200,0x00,0x00,0xFF,0xFF,Bit 0..7 : RSV Bit 8 : supports sending Namespace Attribute Notices Bit 9 : supports sending Firmware Activation Notices Bit 10 : RSV Bit 11 : supports sending Asymmetric Namespace Access Change Notices Bit 12 : supports sending Predictable Latency Event Aggregate Log Change Notices Bit 13 : supports sending LBA Status Information Notices Bit 14 : supports sending Endurance Group Event Aggregate Log Page Change Notices Bit 15 : support Normal NVM Subsystem Shutdown event
    NVME_IDFY_CTRATT ctratt;   // 1034,2,0x0002,0x00,0x00,0xFF,0xFF,Bit 0 : supports a 128-bit Host Identifier Bit 1 : supports Non-Operational Power State Permissive Mode Bit 2 : supports NVM Sets Bit 3 : supports Read Recovery Levels Bit 4 : supports Endurance Groups Bit 5 : supports Predictable Latency Mode Bit 6 : supports Traffic Based Keep Alive Bit 7 : supports Namespace Granularity Bit 8 : supports SQ Associations Bit 9 : supports UUID List Bit 10: Multi Domain Subsystem Bit 11: Fixed Capacity Management Bit 12: Variable Capacity Management Bit 13: Delete Endurance Group Bit 14: Delete NVM Set Bit 15: Extended LBA Fomats Supported
    NVME_IDFY_SANICAP sanicap;   // 1036,4,0x60000002,0x00,0x00,0xFF,0xFF,Bit 0 : supports the Crypto Erase sanitize Bit 1 : supports the Block Erase sanitize Bit 2 : supports the Overwrite sanitize Bit 3..28 : RSV Bit 29 : supports No-Deallocate Inhibited Bit 30..31 : supports No-Deallocate Modifies Media After Sanitize
    NVME_IDFY_SANICAP sanicap_vf;   // 1040,4,0x00000000,0x00,0x00,0xFF,0xFF,Bit 0 : supports the Crypto Erase sanitize Bit 1 : supports the Block Erase sanitize Bit 2 : supports the Overwrite sanitize Bit 3..28 : RSV Bit 29 : supports No-Deallocate Inhibited Bit 30..31 : supports No-Deallocate Modifies Media After Sanitize
    NVME_IDFY_RPMBS rpmbs;   // 1044,4,0x00000000,0x00,0x00,0xFF,0xFF,Bit 0..2 : Number of RPMB Units Bit 3..5 : Authentication Method Bit 6..15 : RSV Bit 16..23 : Total Size Bit 24..31 : Access Size
    NVME_IDFY_ONCS oncs;   // 1048,2,0x00D7,0x00,0x00,0xFF,0xFF,Bit 0 : supports Compare Bit 1 : supports Write Uncorrectable Bit 2 : supports Dataset Management Bit 3 : supports Write Zeroes Bit 4 : supports Save field in the Set Features cmd and Select field in the Get Features cmd Bit 5 : supports reservations Bit 6 : supports Timestamp feature Bit 7 : supports Verify command Bit 8..15 : RSV
    NVME_IDFY_ONCS oncs_vf;   // 1050,2,0x0000,0x00,0x00,0xFF,0xFF,Bit 0 : supports Compare Bit 1 : supports Write Uncorrectable Bit 2 : supports Dataset Management Bit 3 : supports Write Zeroes Bit 4 : supports Save field in the Set Features cmd and Select field in the Get Features cmd Bit 5 : supports reservations Bit 6 : supports Timestamp feature Bit 7 : supports Verify command Bit 8..15 : RSV
    NVME_IDFY_FNA fna;   // 1052,1,0x04,0x00,0x00,0xFF,0xFF,Bit 0 : format operation unit is all NS Bit 1 : erase operation unit is all NS Bit 2 : cryptographic erase is supported Bit 3 : support NSID 0xFFFFFFFF in Format NVM command Bit 4..7 : RSV
    NVME_IDFY_VWC vwc;   // 1053,1,0x06,0x00,0x00,0xFF,0xFF,Bit 0 : indicates that a volatile write cache is present Bit 1..2 : indicate Flush command behavior Bit 3..7 : RSV
    NVME_IDFY_VWC vwc_vf;   // 1054,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : indicates that a volatile write cache is present Bit 1..2 : indicate Flush command behavior Bit 3..7 : RSV
    NVME_IDFY_CMIC cmic;   // 1055,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : supports MultiPort Bit 1 : supports MultiController Bit 2 : is Virtual Function (0 is PF, 1 is VF) Bit 3 : supports Asymmetric NS Access Reporting Bit 4..7 : RSV
    NVME_IDFY_CMIC cmic_vf;   // 1056,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : supports MultiPort Bit 1 : supports MultiController Bit 2 : is Virtual Function (0 is PF, 1 is VF) Bit 3 : supports Asymmetric NS Access Reporting Bit 4..7 : RSV
    NVME_IDFY_NWPC nwpc;   // 1057,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : supports No Write Protect and Write Protect namespace Bit 1 : supports Write Protect Until Power Cycle state Bit 2 : supports Permanent Write Protect state Bit 3..7 : RSV
    NVME_IDFY_PLSI plsi;   // 1058,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : supports Power Loss Signaling with Emergency Power Fail (PLSEPF) Bit 1 : supports Power Loss Signaling with Forced Quiescence (PLSFQ) Bit 2..7 : RSV
    NVME_NSSC nssc;   // 1059,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : shared stream Bit 1..7 : RSV
    NVME_NSFEAT nsfeat;   // 1060,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : THINP, support thin provisioning Bit 1 : NSABP, use NAWUN, NAWUPF, NACWU instead of AWUN, AWUPF, ACWU Bit 2 : DAE, supports the Deallocated or Unwritten Logical Block error for this namespace Bit 3 : UIDREUSE, non-zero NGUID and non-zero EUI64 fields for this namespace are never reused Bit 4 : OPTPERF, supports NPWG, NPWA, NPDG, NPDA, and NOWS Bit 5..7 : RSV
    NVME_DLFEAT dlfeat;   // 1061,1,0x01,0x00,0x00,0xFF,0xFF,Bit 0..2 : the values read from a deallocated logical block and its metadata Bit 3 : supports the Deallocate bit in the Write Zeros command for this NS Bit 4 : indicates that the Guard field for deallocated logical blocks that contain protection information is set to the CRC for the value read from the deallocated logical block and its metadata Bit 5..7 : RSV
    NVME_MC mc;   // 1062,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : support metadata transferred as part of a extended data LBA Bit 1 : support metadata transferred as part of a separate buffer Bit 2..7 : RSV
    NVME_DPC dpc;   // 1063,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : Protection Information Type 1 Supported Bit 1 : Protection Information Type 2 Supported Bit 2 : Protection Information Type 3 Supported Bit 3 : Protection Information Type 4 Supported Bit 4 : Protection Information Type 5 Supported Bit 5..7 : RSV
    NVME_IDFY_CTRATT ctratt_vf;   // 1064,2,0x0002,0x00,0x00,0xFF,0xFF,Bit 0 : supports a 128-bit Host Identifier Bit 1 : supports Non-Operational Power State Permissive Mode Bit 2 : supports NVM Sets Bit 3 : supports Read Recovery Levels Bit 4 : supports Endurance Groups Bit 5 : supports Predictable Latency Mode Bit 6 : supports Traffic Based Keep Alive Bit 7 : supports Namespace Granularity Bit 8 : supports SQ Associations Bit 9 : supports UUID List Bit 10: Multi Domain Subsystem Bit 11: Fixed Capacity Management Bit 12: Variable Capacity Management Bit 13: Delete Endurance Group Bit 14: Delete NVM Set Bit 15: Extended LBA Fomats Supported
    NVME_IDFY_FRMW frmw_vf;   // 1066,1,0x00,0x00,0x00,0xFF,0xFF
    NVME_IDFY_FNA fna_vf;   // 1067,1,0x04,0x00,0x00,0xFF,0xFF,Bit 0 : format operation unit is all NS Bit 1 : erase operation unit is all NS Bit 2 : cryptographic erase is supported Bit 3 : support NSID 0xFFFFFFFF in Format NVM command Bit 4..7 : RSV
    NVME_IDFY_PLSI plsi_vf;   // 1068,1,0x00,0x00,0xFF,0xFF,0xFF
    NVME_IDFY_SGLS sgls;   // 1069,4,0x00,0x00,0xFF,0xFF,0xFF
    U8 Reserved[7];   // 1073,7,0x00,0x00,0x00,0xFF,0xFF
    NVME_IDFY_MISC_SUP misc_idfy_sup;   // 1080,1,0x01,0x00,0x00,0xFF,0xFF,Bit 0 : supports host controlled thermal management Bit 1..3 : RSV Bit 4 : supports host controlled thermal management in VF Bit 5..7 : RSV
    NVME_IDFY_MISC1 misc1;   // 1081,1,0x01,0x00,0x00,0xFF,0xFF,Bit 0 : supports only one device self-test operation in progress at a time Bit 1 : supports autonomous power state transition Bit 2 : RSV Bit 3 : supports autonomous power state transition vf Bit 4 : supports VQ Resources Bit 5 : supports VI Resources Bit 6..7 : RSV
    NVME_IDFY_NS_MISC1 ns_misc1;   // 1082,1,0x03,0x00,0x00,0xFF,0xFF,Bit 0 : supports 512B logical block Bit 1 : supports 4KB logical block Bit 2 : supports the Format Progress Indicator
    U8 Reserved_1[5];   // 1083,5,0x00,0x00,0x00,0xFF,0xFF
    NVME_IO_CMD_SET_SUP io_cmd_set_sup;   // 1088,1,0x01,0x00,0x00,0xFF,0xFF,Bit 0 : support NVM Command Set Bit 1 : support Key Value Command Set Bit 2 : support Zoned NS Command Set Bit 3..7 : RSV
    NVME_LID_SUP_IOS lid_sup_ios;   // 1089,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0: Supported Log Pages(LID 0x00) supports index offset Bit 1: Error Info(LID 0x01) suports index offset Bit 2..4 RSV Bit 5: FID Supported and Effects Log(LID 0x12) supports index offset Bit 6: NVMe MI Commands Supported and Effects Log(LID 0x13) supports index offset Bit 7: RSV
    NVME_NSFEAT_INDEP nsfeat_indep;   // 1090,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..2 : RSV Bit 3 : ref. NVMe_NSFEAT bit 3 Bit 4 : RMEDIA, NS stores data on rotational media Bit 5..7 : RSV
    U8 Reserved_2[13];   // 1091,13,0x00,0x00,0x00,0xFF,0xFF
    NVME_CMD_ATTR_TO_ASYNC cmd_attr_to_async;   // 1104,2,0x00E0,0x00,0x00,0xFF,0xFF,Bit 0 : adm 02 get log page to async Bit 1 : adm 06 identify to async Bit 2 : adm 0A get feature to async Bit 3 : adm 0C asynchronous event request to async Bit 4 : adm 11 firmware image download to async Bit 5 : io 01 write to async Bit 6 : io 02 read to async Bit 7 : io 0C verify to async Bit 8..15 : RSV
    union
    {
        U8 all;
        struct
        {
            U8 support_ata_security_feature: 1;
            U8 pcie_statistics: 1;
            U8 set_ltr_value: 1;
            U8 phy_err_assert: 1;
            U8 chamber_test: 1;
            U8 debug_temp: 1;
            U8 lpm_latency_meas: 1;
            U8 enable_aspm_l1_outside_of_lpm_period: 1;
        };
    } NVME_VENDOR_FEATURE;   // 1106,1,0x81,0x00,0x00,0xFF,0xFF,Bit 0 : support ata security feature Bit 1 : pcie statistics Bit 2 : set LTR value Bit 3 : phy err assert Bit 4 : chamber test Bit 5 : debug temp Bit 6 : lpm latency meas Bit 7 : enable ASPM L1 outside of LPM period
    NVME_IDFY_CNS_OPT identify_cns_opt;   // 1107,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : support Allocated Namespace ID list Bit 1 : support Identify Namespace data structure for the specified allocated NSID Bit 2 : support Controller List of controllers attached to the specified NSID Bit 3 : support Controller List of controllers that exist in the NVM subsystem Bit 4 : support I/O CMD Set specific Allocated Namespace ID list Bit 5 : support I/O CMD Set specific Identify Namespace data structure Bit 6 : support I/O Command Set Data(CNS 1Ch) Bit 7 : RSV
    NVME_FEAT feat_sup;   // 1108,4,0x00C14FBE,0x00,0x00,0xFF,0xFF,Bit 0 : RSV Bit 1 : (M) Arbitration Bit 2 : (M) Power Management Bit 3 : (O) LBA Range Type Bit 4 : (M) Temperature Threshold Bit 5 : (M) Error Recovery Bit 6 : (O) Volatile Write Cache Bit 7 : (M) Number of Queues Bit 8 : (M) Interrupt Coalescing Bit 9 : (M) Interrupt Vector Configuration Bit 10 : (M) Write Atomicity Normal Bit 11 : (M) Async Event Configuration Bit 12 : (O) Autonomous Power State Transition Bit 13 : (O) Host Memory Buffer Bit 14 : (O) Timestamp Bit 15 : (O) Keep Alive Timer Bit 16 : (O) Host Controlled Thermal Management Bit 17 : (O) Non-Operational Power State Config Bit 18 : (O) Read Recovery Level Config Bit 19 : (O) Predictable Latency Mode Config Bit 20 : (O) Predictable Latency Mode Window Bit 21 : (O) LBA Status Information Report Interval Bit 22 : (O) Host Behavior Support Bit 23 : (O) Sanitize Config Bit 24 : (O) Endurance Group Event Configuration Bit 25 : (O) I/O Command Set Profile Bit 26 : RSV Bit 27 : (O) Power Loss Signaling Config Bit 28..31 : RSV
    NVME_FEAT feat_sup_vf;   // 1112,4,0x00000000,0x00,0x00,0xFF,0xFF,Bit 0 : RSV Bit 1 : (M) Arbitration Bit 2 : (M) Power Management Bit 3 : (O) LBA Range Type Bit 4 : (M) Temperature Threshold Bit 5 : (M) Error Recovery Bit 6 : (O) Volatile Write Cache Bit 7 : (M) Number of Queues Bit 8 : (M) Interrupt Coalescing Bit 9 : (M) Interrupt Vector Configuration Bit 10 : (M) Write Atomicity Normal Bit 11 : (M) Async Event Configuration Bit 12 : (O) Autonomous Power State Transition Bit 13 : (O) Host Memory Buffer Bit 14 : (O) Timestamp Bit 15 : (O) Keep Alive Timer Bit 16 : (O) Host Controlled Thermal Management Bit 17 : (O) Non-Operational Power State Config Bit 18 : (O) Read Recovery Level Config Bit 19 : (O) Predictable Latency Mode Config Bit 20 : (O) Predictable Latency Mode Window Bit 21 : (O) LBA Status Information Report Interval Bit 22 : (O) Host Behavior Support Bit 23 : (O) Sanitize Config Bit 24 : (O) Endurance Group Event Configuration Bit 25 : (O) I/O Command Set Profile Bit 26 : RSV Bit 27 : (O) Power Loss Signaling Config Bit 28..31 : RSV
    NVME_FEAT feat_chg;   // 1116,4,0x00C35FFE,0x00,0x00,0xFF,0xFF,the bit define is the same as IPL_NVMe_Feature_sup
    NVME_FEAT feat_save;   // 1120,4,0x00811808,0x00,0x00,0xFF,0xFF,the bit define is the same as IPL_NVMe_Feature_sup
    NVME_MI_FEAT mi_feat_sup;   // 1124,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..4 : RSV Bit 5 : (O) Enhanced Controller Metadata Bit 6 : (O) Controller Metadata Bit 7 : (O) Namespace Metadata
    NVME_MI_FEAT mi_feat_sup_vf;   // 1125,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..4 : RSV Bit 5 : (O) Enhanced Controller Metadata Bit 6 : (O) Controller Metadata Bit 7 : (O) Namespace Metadata
    NVME_MI_FEAT mi_feat_chg;   // 1126,1,0x00,0x00,0x00,0xFF,0xFF,the bit define is the same as NVME_MI_Feature_sup
    NVME_MI_FEAT mi_feat_save;   // 1127,1,0x00,0x00,0x00,0xFF,0xFF,the bit define is the same as NVME_MI_Feature_sup
    NVME_SPECIFIC_FEAT specific_feat_sup;   // 1128,4,0x00000013,0x00,0x00,0xFF,0xFF,Bit 0 : (O) Software Progress Marker Bit 1 : (O) Host Identifier Bit 2 : (O) Reservation Notification Mask Bit 3 : (O) Reservation Persistance Bit 4 : (O) Namespace Write Protection Config Bit 5 : (O) OCP Error Inject(FID 0xC0) Bit 6 : (O) FDTI min (FID 0xE4) Bit 7 : (O) Clear PCIe Correctable Error Counters(FID 0xC3) Bit 8 : (O) IEEE 1667 Enable(FID 0xC4) Bit 9 : (O) Maximum Gen(Micron)(FID 0xE6) Bit 10 : (O) All Port Config(Micron)(FID 0xCD) Bit 11 : (O) VF Config(Micron)(FID 0xCE) Bit 12 : (O) SLC reflow(FID 0xC6) Bit 13 : (O) PLN(MICRON)(FID 0xD0), SCP(DELL)(FID 0xD8), PLP(LENOVO)(FID 0xF0) Bit 14 : (O) PCIe Eye Capture (Micron)(FID 0xD4) Bit 15 : (O) DITT(LENOVO)(FID 0xD4) Bit 16 : (O) SMBUS(LENOVO)(FID 0xD5) Bit 17 : (O) PCIe Loopback Self Test (Micron) (FID 0xE3) Bit 18 : (O) Add Capacity Identifier (FID 0xE2) Bit 19 : (O) Host Metadata(DELL)(FID 0xDA) Bit 20 : (O) Safety Mechanism Check(FID 0xCF) Bit 21..30 : RSV Bit 31 : (O) PSTL(FID 0xFF)
    NVME_SPECIFIC_FEAT specific_feat_sup_vf;   // 1132,4,0x00000000,0x00,0x00,0xFF,0xFF,Bit 0 : (O) Software Progress Marker Bit 1 : (O) Host Identifier Bit 2 : (O) Reservation Notification Mask Bit 3 : (O) Reservation Persistance Bit 4 : (O) Namespace Write Protection Config Bit 5 : (O) OCP Error Inject(FID 0xC0) Bit 6 : (O) FDTI min (FID 0xC8) Bit 7 : (O) Clear PCIe Correctable Error Counters(FID 0xC3) Bit 8 : (O) IEEE 1667 Enable(FID 0xC4) Bit 9 : (O) Maximum Gen(Micron)(FID 0xE6) Bit 10 : (O) All Port Config(Micron)(FID 0xCD) Bit 11 : (O) VF Config(Micron)(FID 0xCE) Bit 12 : (O) SLC reflow(FID 0xC6) Bit 13 : (O) PLN(MICRON)(FID 0xD0), SCP(DELL)(FID 0xD8), PLP(LENOVO)(FID 0xF0) Bit 14 : (O) PCIe Eye Capture (Micron)(FID 0xD4) Bit 15 : (O) DITT(LENOVO)(FID 0xD4) Bit 16 : (O) SMBUS(LENOVO)(FID 0xD5) Bit 17 : (O) PCIe Loopback Self Test (Micron) (FID 0xE3) Bit 18 : (O) Add Capacity Identifier (FID 0xE2) Bit 19 : (O) Host Metadata(DELL)(FID 0xDA) Bit 20 : (O) Safety Mechanism Check(FID 0xCF) Bit 21..30 : RSV Bit 31 : (O) PSTL(FID 0xFF)
    NVME_SPECIFIC_FEAT specific_feat_chg;   // 1136,4,0x00000013,0x00,0x00,0xFF,0xFF,the bit define is the same as IPL_NVMe_Specific_Feature_sup
    NVME_SPECIFIC_FEAT specific_feat_save;   // 1140,4,0x00000001,0x00,0x00,0xFF,0xFF,the bit define is the same as IPL_NVMe_Specific_Feature_sup
    NVME_PEL_FID_SUP_BMP pel_fid_sup_bmp;   // 1144,4,0x0000CBF9,0x00,0x00,0xFF,0xFF,Bit 0 : Arbitration Supported Bit 1 : Power Management Supported Bit 2 : LBA Range Type Supported Bit 3 : Temperature Threshold Supported Bit 4 : Error Recovery Supported Bit 5 : Volatile Write Cache Supported Bit 6 : Number of Queues Supported Bit 7 : Interrupt Coalescing Supported Bit 8 : Interrupt Vector Configuration Supported Bit 9 : Write Atomicity Normal Supported Bit 10 : Async Event Configuration Supported Bit 11 : Autonomous Power State Transition Supported Bit 12 : Host Memory Buffer Supported Bit 13 : Keep Alive Timer Supported Bit 14 : Host Controlled Thermal Management Supported Bit 15 : Non-Operational Power State Config Supported Bit 16 : Read Recovery Level Config Supported Bit 17 : Predictable Latency Mode Config Supported Bit 18 : LBA Status Information Report Interval Supported Bit 19 : Host Behavior Support Supported Bit 20 : Sanitize Config Supported Bit 21 : Endurance Group Event Configuration Supported Bit 22 : Software Progress Marker Supported Bit 23 : Host Identifier Supported Bit 24 : Reservation Notification Mask Supported Bit 25 : Reservation Persistance Supported Bit 26 : Namespace Write Protection Config Supported Bit 27 : Endurance Controller Metadata Supported Bit 28 : Controller Metadata Supported Bit 29 : Namespace Metadata Supported Bit 30 : I/O Command Set Profile Bit 31 : RSV
    NVME_PEL_SUP_BMP pel_sup_events_bmp;   // 1148,4,0x00003FBE,0x00,0x00,0xFF,0xFF,Bit 0 : RSV Bit 1 : SMART / Health Log Snapshot Event Supported Bit 2 : Firmware Commit Event Supported Bit 3 : Timestamp Change Event Supported Bit 4 : Power-on or Reset Event Supported Bit 5 : NVM Subsystem Hardware Error Event Supported Bit 6 : Change Namespace Event Supported Bit 7 : Format NVM Start Event Supported Bit 8 : Format NVM Completion Event Supported Bit 9 : Sanitize Start Event Supported Bit 10 : Sanitize Completion Event Supported Bit 11 : Set Feature Event Supported Bit 12 : Telemetry Log Create Event Supported Bit 13 : Thermal Excursion Event Supported Bit 14..29 : RSV Bit 30 : Vendor Specific Event Supported Bit 31 : TCG Defined
    U16 aec;   // 1152,2,0x020F,0x00,0x00,0xFF,0xFF,Bit 0..7 : SMART/Health Critical Warning Bit 8 : Namespace Attribute Notices Bit 9 : Firmware Activation Notices Bit 10 : Telemetry Log Notices Bit 11 : Asymmetric Namespace Access Chg Notices Bit 12 : Predictable Latency Event Aggregate Log Chg Notices Bit 13 : LBA Status Information Notices Bit 14 : Endurance Group Event Aggregate Log Change Notices Bit 15 : Normal NVM Subsystem Shutdown Bit 16..31 : RSV
    NVME_MCTP_IF_SUP mctp_if_sup;   // 1154,1,0x02,0x00,0x00,0xFF,0xFF,Bit 0 : supports MCTP from PCIe VDM Bit 1 : supports MCTP from SMBus Bit 2..7 : RSV
    NVME_INT_COA_DIS int_coa_dis_cfg;   // 1155,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : disable auto interrupt coalescing Bit 1 : disable interrupt coalescing workaround Bit 2..7 : RSV
    NVME_DSM_ATTR dsm_attr;   // 1156,1,0x07,0x00,0x00,0xFF,0xFF,Bit 0 : support Integral Dataset for Read (IDR) Bit 1 : support Integral Dataset for Write (IDW) Bit 2 : support Deallocate Bit 3..7 : RSV
    NVME_MISC_COMM_OPT misc_comm_opt;   // 1157,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : check nsid even the cmd or feature not use NSID field Bit 1 : error info save all Bit 2 : support Linux ver. 18 multi-ns Bit 3 : Ignore FW commit CA3 image stored error Bit 4 : check fw commit overlap Bit 5 : check command cid all 0xF Bit 6 : pln_en Bit 7 : invalid_cntid_check
    NVME_NIDT nidt;   // 1158,1,0x03,0x00,0x00,0xFF,0xFF,Namespace Identifier Type (NIDT) Bit 0 : support EUI64 Bit 1 : support NGUID Bit 2 : support UUID Bit 3..7 : RSV
    NVME_PEL_VUC_FID_SUP_BMP pel_vuc_fid_sup_bmp;   // 1159,4,0x00000000,0x00,0x00,0xFF,0xFF,Bit 0 : PLN support (Micron) (FID D0h) Bit 1 : Device Initiated Thermal Throttling support(FID D4h) Bit 2 : SMBus Support (Lenovo) (FID D5h) Bit 3 : System Crash Protection Support (FID D8h) Bit 4 : Host Metadata Support (Dell) (FID DAh) Bit 5 : Power Loss Protection Support (FID F0h) Bit 6 : Power State Transitions Log (FID FFh) Bit 7 : OCP Error Inject (FID 0xC0) Bit 8: Clear PCIe Correctable Error Counters(FID 0xC3) Bit 9: SLC reflow(FID 0xC6) Bit 10: All Port Config (Micron)(FID 0xCD) Bit 11: VF Config (Micron)(FID 0xCE) Bit 12: Safety Mechanism Check (FID 0xCF) Bit 13: PCIe Eye Capture (Micron)(FID 0xD4) Bit 14: Add Capacity Identifier (FID 0xE2) Bit 15: PCIe Loopback Self Test (Micron)(FID 0xE3) Bit 16: Maximum Gen (Micron)(FID 0xE6) Bit 17..31 : RSV
    NVME_MISC_COMM_OPT2 misc_comm_opt2;   // 1163,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : protocol_test_mode Bit 1..7 : RSV
    NVME_PRSTNT_HW_ERR_SUP_BMP pel_hw_err_sup_bmp;   // 1164,1,0x27,0x00,0x00,0xFF,0xFF,Bit 0 : Support PCIe Correctable Error (Event Code 01h) Bit 1 : Support PCIe Uncorrectable Non Fatal Error (Event Code 02h) Bit 2 : Support PCIe Uncorrectable Fatal Error (Event Code 03h) Bit 3 : Support PCIe Link Status Change (Event Code 04h) Bit 4 : Support PCIe Link Not Active (Event Code 05h) Bit 5 : Support Media and Data Integrity Status (Event Code 0Ah) Bit 6..7 : RSV
    U8 rmp;   // 1165,1,0x00,0x00,0x00,0xFF,0xFF
    NVME_LTM_SUP_CAP ltm_sup_cap;   // 1166,1,0x00,0x00,0x00,0xFF,0xFF
    NVME_PEL_FID_SUP_BMP2 pel_fid_sup_bmp2;
    U8 Reserved_3[3];   // 1167,7,0x00,0x00,0x00,0xFF,0xFF
    NVME_VENDOR_LOG_SUP vendor_log_sup;   // 1174,4,0x00000000,0x00,0x00,0xFF,0xFF,Bit 0 : support of OCP Err Recovery log (LID E9h) Bit 1 : support of Micron Workload log (LID C5h) Bit 2 : support of Micron Critical Event log (LID E4h) Bit 3 : support of SMART Extended Info log (LID E1h) Bit 4 : support of MAG Workload log (LID E8h) Bit 5 : support of MAG Unified NAND Event log (LID EAh) Bit 6 : support of Micron Power Transistion log (LID FFh) Bit 7 : support of Micron PLN log (LID 0xEFh) Bit 8 : support of Vendor-Customized SMART info for Dell (LID CAh) Bit 9 : support of Lenovo EG Info log (LID 09h) Bit 10 : support of Lenovo FNV Status log (LID DEh) Bit 11 : support of Lenovo Drive Identification Page log (LID DFh) Bit 12 : support of Lenovo Power Loss Protection log (LID F0h) Bit 13 : support of HPI Security Event log (LID C7h) Bit 14 : support of Micron FW Event log (LID E3h) Bit 15 : support of Micron Panic Dump log (LID E6h) Bit 16..31 : RSV
    NVME_VENDOR_CMD_SUP_CAP vendor_cmd_sup_cap;   // 1178,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : (Lenovo) supports FNV command Bit 1..7 : RSV
    NVME_SUP_CAP_MISC1 sup_cap_misc1;   // 1179,1,0x82,0x00,0x00,0xFF,0xFF,Bit 0 : VID/SSVID settings from infoblock Bit 1 : default is 4KB logical block Bit 2 : command log enable Bit 3 : supports independent flexible resource pool mode Bit 4 : choose error LBA to report Bit 5 : GPIO write protect trigger mode Bit 6 : FW Format Progress Indicator Enable Bit 7 : supports Boot Partition Log
    NVME_SUP_CAP_MISC2 sup_cap_misc2;   // 1180,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : Force set ready control Bit 1 : CMGR HPTR mask enable Bit 2 : RSV Bit 3 : Save Persistent Event log before clearing timestamp when reset Bit 4 : Don't set CSTS.PP when ISP Jump Bit 5..7 : RSV
    U8 Reserved_4[3];   // 1181,3,0x00,0x00,0x00,0xFF,0xFF
    U16 noiob;   // 1184,2,0x0000,0x00,0x00,0xFF,0xFF,Namespace Optimal IO Boundary
    U8 mnan;   // 1186,1,0x00,0x00,0x00,0xFF,0xFF,Maximum Number of Allowed Namespaces
    U8 mdts;   // 1187,1,0x07,0x00,0x00,0xFF,0xFF,Maximum Data Transfer Size
    U32 ieee_oui;   // 1188,4,0x006479A7,0x00,0x00,0xFF,0xFF,Identify CTRL Byte 73..75 (IEEE OUI Identifier)
    U8 subnqn[120];   // 1192,1,0x32,0x00,0x00,0xFF,0xFF,NVM Subsystem NVMe Qualified Name
                     // 1193,1,0x30,0x00,0x00,0xFF,0xFF
                     // 1194,1,0x31,0x00,0x00,0xFF,0xFF
                     // 1195,1,0x36,0x00,0x00,0xFF,0xFF
                     // 1196,1,0x2D,0x00,0x00,0xFF,0xFF
                     // 1197,1,0x30,0x00,0x00,0xFF,0xFF
                     // 1198,1,0x38,0x00,0x00,0xFF,0xFF
                     // 1199,1,0x2E,0x00,0x00,0xFF,0xFF
                     // 1200,1,0x63,0x00,0x00,0xFF,0xFF
                     // 1201,1,0x6F,0x00,0x00,0xFF,0xFF
                     // 1202,1,0x6D,0x00,0x00,0xFF,0xFF
                     // 1203,1,0x2E,0x00,0x00,0xFF,0xFF
                     // 1204,1,0x6D,0x00,0x00,0xFF,0xFF
                     // 1205,1,0x69,0x00,0x00,0xFF,0xFF
                     // 1206,1,0x63,0x00,0x00,0xFF,0xFF
                     // 1207,1,0x72,0x00,0x00,0xFF,0xFF
                     // 1208,1,0x6F,0x00,0x00,0xFF,0xFF
                     // 1209,1,0x6E,0x00,0x00,0xFF,0xFF
                     // 1210,1,0x3A,0x00,0x00,0xFF,0xFF
                     // 1211,1,0x6E,0x00,0x00,0xFF,0xFF
                     // 1212,1,0x76,0x00,0x00,0xFF,0xFF
                     // 1213,1,0x6D,0x00,0x00,0xFF,0xFF
                     // 1214,1,0x65,0x00,0x00,0xFF,0xFF
                     // 1215,1,0x3A,0x00,0x00,0xFF,0xFF
                     // 1216,1,0x6E,0x00,0x00,0xFF,0xFF
                     // 1217,1,0x76,0x00,0x00,0xFF,0xFF
                     // 1218,1,0x6D,0x00,0x00,0xFF,0xFF
                     // 1219,1,0x2D,0x00,0x00,0xFF,0xFF
                     // 1220,1,0x73,0x00,0x00,0xFF,0xFF
                     // 1221,1,0x75,0x00,0x00,0xFF,0xFF
                     // 1222,1,0x62,0x00,0x00,0xFF,0xFF
                     // 1223,1,0x73,0x00,0x00,0xFF,0xFF
                     // 1224,1,0x79,0x00,0x00,0xFF,0xFF
                     // 1225,1,0x73,0x00,0x00,0xFF,0xFF
                     // 1226,1,0x74,0x00,0x00,0xFF,0xFF
                     // 1227,1,0x65,0x00,0x00,0xFF,0xFF
                     // 1228,1,0x6D,0x00,0x00,0xFF,0xFF
                     // 1229,1,0x2D,0x00,0x00,0xFF,0xFF
                     // 1230,1,0x73,0x00,0x00,0xFF,0xFF
                     // 1231,1,0x6E,0x00,0x00,0xFF,0xFF
                     // 1232,1,0x2D,0x00,0x00,0xFF,0xFF
                     // 1233,79,0x00,0x00,0x00,0xFF,0xFF
    U32 rtd3r;   // 1312,4,0x000186A0,0x00,0x00,0xFF,0xFF,RTD3 Resume Latency
    U32 rtd3e;   // 1316,4,0x003D0900,0x00,0x00,0xFF,0xFF,RTD3 Entry Latency
    U16 rrls;   // 1320,2,0x0000,0x00,0x00,0xFF,0xFF,Read Recovery Levels Supported
    U16 crdt1;   // 1322,2,0x0000,0x00,0x00,0xFF,0xFF,Command Retry Delay Time 1
    U16 crdt2;   // 1324,2,0x0000,0x00,0x00,0xFF,0xFF,Command Retry Delay Time 2
    U16 crdt3;   // 1326,2,0x0000,0x00,0x00,0xFF,0xFF,Command Retry Delay Time 3
    U8 acl;   // 1328,1,0x03,0x00,0x00,0xFF,0xFF,Abort Command Limit
    U8 aerl;   // 1329,1,0x07,0x00,0x00,0xFF,0xFF,Asynchronous Event Request Limit
    U8 elpe;   // 1330,1,0xFF,0x00,0x00,0xFF,0xFF,Error Log Page Entries
    U8 npss;   // 1331,1,0x02,0x00,0x00,0xFF,0xFF,Number of Power States Support
    U8 Reserved_5[4];   // 1332,4,0x00,0x00,0x00,0xFF,0xFF
    U16 mtfa;   // 1336,2,0x0032,0x00,0x00,0xFF,0xFF,Maximum Time for Firmware Activation
    U16 edstt;   // 1338,2,0x000A,0x00,0x00,0xFF,0xFF,Extended Device Self-test Time
    U32 hmpre;   // 1340,4,0x00000000,0x00,0x00,0xFF,0xFF,Host Memory Buffer Preferred Size
    U32 hmmin;   // 1344,4,0x00000000,0x00,0x00,0xFF,0xFF,Host Memory Buffer Minimum Size
    U16 kas;   // 1348,2,0x0000,0x00,0x00,0xFF,0xFF,Keep Alive Support
    U16 mntmt;   // 1350,2,0x0111,0x0111,0xFFFF,0xFF,0xFF,Minimum Thermal Management Temperature
    U8 Reserved_6[2];   // 1352,2,0x00,0x00,0x00,0xFF,0xFF
    U16 hmmaxd;   // 1354,2,0x0000,0x00,0x00,0xFF,0xFF,Host Memory Maximum Descriptors Entries
    U32 hmminds;   // 1356,4,0x00000000,0x00,0x00,0xFF,0xFF,Host Memory Buffer Minimum Descriptor Entry Size
    U8 nsetidmax;   // 1360,1,0x00,0x00,0x00,0xFF,0xFF,NVM Set Identifier Maximum
    U8 endgidmax;   // 1361,1,0x00,0x00,0x00,0xFF,0xFF,Endurance Group Identifier Maximum
    U8 nn;   // 1362,1,0x01,0x00,0x00,0xFF,0xFF,Number of Namespaces
    U8 fwug;   // 1363,1,0x04,0x00,0x00,0xFF,0xFF,Firmware Update Granularity
    U16 pels;   // 1364,2,0x0063,0x00,0x00,0xFF,0xFF,Persistent Event Log Size
    U16 maxcmd;   // 1366,2,0x0000,0x00,0x00,0xFF,0xFF,Maximum Outstanding Commands
    U16 awun;   // 1368,2,0x0000,0x00,0x00,0xFF,0xFF,Atomic Write Unit Normal
    U16 awupf;   // 1370,2,0x0000,0x00,0x00,0xFF,0xFF,Atomic Write Unit Power Fail
    U32 sws;   // 1372,4,0x00,0x00,0x00,0xFF,0xFF,Stream Write Size (SWS)
    U16 sgs;   // 1376,2,0x00,0x00,0x00,0xFF,0xFF,Stream Granularity Size (SGS)
    NVME_VENDOR_LOG_SUP vendor_log_sup_vf;   // 1378,4,0x00,0x00,0x00,0xFF,0xFF
    U8 Reserved_7[26];   // 1382,26,0x00,0x00,0x00,0xFF,0xFF
    U8 vqprt_num[PCIE_PORT_MAX_NUM];   // 1408,1,0xA5,0x00,0x00,0xFF,0xFF,Total number of VQ Private Resources for the primary controller[0]
    U8 reserved[3];   // 1409,1,0x00,0x00,0x00,0xFF,0xFF,Total number of VQ Private Resources for the primary controller[1]
                     // 1410,1,0x00,0x00,0x00,0xFF,0xFF,Total number of VQ Private Resources for the primary controller[2]
                     // 1411,1,0x00,0x00,0x00,0xFF,0xFF,Total number of VQ Private Resources for the primary controller[3]
    NVME_APST_INFO ps_apst_info[5];   // 1412,4,0x00000000,0x00,0x00,0xFF,0xFF,Bit 0..23 :itpt Bit 24..28 :itps
                                    // 1416,4,0x00000000,0x00,0x00,0xFF,0xFF,Bit 0..23 :itpt Bit 24..28 :itps
                                    // 1420,4,0x00000000,0x00,0x00,0xFF,0xFF,Bit 0..23 :itpt Bit 24..28 :itps
                                    // 1424,4,0x00000000,0x00,0x00,0xFF,0xFF,Bit 0..23 :itpt Bit 24..28 :itps
                                    // 1428,4,0x00000000,0x00,0x00,0xFF,0xFF,Bit 0..23 :itpt Bit 24..28 :itps
    U8 Reserved_8[8];   // 1432,8,0x00,0x00,0x00,0xFF,0xFF
    U8 vsl;   // 1440,1,0x09,0x00,0x00,0xFF,0xFF,Verify Size Limit
    U8 wzsl;   // 1441,1,0x00,0x00,0x00,0xFF,0xFF,Write Zeroes Size Limit
    U8 wusl;   // 1442,1,0x00,0x00,0x00,0xFF,0xFF,Write Uncorrectable Size Limit
    U8 dmrl;   // 1443,1,0x00,0x00,0x00,0xFF,0xFF,Dataset Management Ranges Limit
    U32 dmrsl;   // 1444,4,0x00000000,0x00,0x00,0xFF,0xFF,Dataset Management Range Size Limit
    U64 dmsl;   // 1448,8,0x0000000000000000,0x00,0x00,0xFF,0xFF,Dataset Management Size Limit
    U32 maxdna;   // 1456,4,0x00,0x00,0x00,0xFF,0xFF,Maximum Domain Namespace Attachments
    U32 maxcna;   // 1460,4,0x00,0x00,0x00,0xFF,0xFF,Maximum I/O Controller Namespace Attachments
    NVME_VENDOR_FEAT vendor_feat_sup;   // 1464,8,0x00,0x00,0x00,0xFF,0xFF
    NVME_VENDOR_FEAT vendor_feat_chg;   // 1472,8,0x00,0x00,0x00,0xFF,0xFF
    NVME_VENDOR_FEAT vendor_feat_save;   // 1480,8,0x00,0x00,0x00,0xFF,0xFF
    NVME_VENDOR_FEAT vendor_feat_sup_vf;   // 1488,8,0x00,0x00,0x00,0xFF,0xFF
    NVME_IDFY_BPCAP bpcap;
    U8 Reserved_9[6];   // 1496,7,0x00,0x00,0x00,0xFF,0xFF
    U8 smbus_protocol_delay;   // 1503,1,0x14,0x00,0x00,0xFF,0xFF,value for SMBus send packet delay interval
    U32 int_coa_hi_qd;   // 1504,4,0x00000000,0x00,0x00,0xFF,0xFF,value for interrupt coalescing timer 0:use fw default
    U8 rtype_max;   // 1508,1,0x00,0x00,0x00,0xFF,0xFF,Max support value of Reservation Type
    U8 lpm_pwr_on_delay;   // 1509,1,0x11,0x00,0x00,0xFF,0xFF,Do not enable LPM in this period after power on
    U8 hmb_latency;   // 1510,1,0x14,0x00,0x00,0xFF,0xFF,hmb latency
    U8 flush_mode;   // 1511,1,0x01,0x00,0x00,0xFF,0xFF,flush mode : 0 = CE 1 = WL
    U32 bp_rsv_lca_size;   // 1512,4,0x00008000,0x00,0x00,0xFF,0xFF,rsv lca size for boot partition
    U32 pel_rsv_lca_size;   // 1516,4,0x0000CC30,0x00,0x00,0xFF,0xFF,rsv lca size for persistent event log
    U16 rpmb_rsv_lca_size;   // 1520,2,0x4002,0x00,0x00,0xFF,0xFF,rsv lca size for RPMB
    U16 aes_rsv_lca_size;   // 1522,2,0x05F1,0x00,0x00,0xFF,0xFF,rsv lca size for AES
    U16 adm_cpl_delay;   // 1524,2,0x01F4,0x00,0x00,0xFF,0xFF,Completion Delay(ms) for ADM command
    U16 nvm_cpl_delay;   // 1526,2,0x01F4,0x00,0x00,0xFF,0xFF,Completion Delay(ms) for NVM command
    U16 fe_init_done_delay;   // 1528,2,0x0000,0x00,0x00,0xFF,0xFF,value to control time from CC.EN = 1 to fe init done; can be used to verify controller ready timeout behavior
    U8 dst_tolerance;   // 1530,1,0x02,0x00,0x00,0xFF,0xFF,control dst time tolerance (Ex. Short dst tolerance 2s, will finsih in 118s)
    U8 Reserved_10[4];   // 1531,4,0x00,0x00,0x00,0xFF,0xFF
    FUA_EN_FORCE_STRUCT fua;   // 1535,1,0x00,0x00,0x00,0xFF,0xFF,bit 0..1 : Write command FUA setting bit 2..3 : RSV bit 4..5 : Read command FUA setting bit 6..7 : Verify command FUA setting
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_NVME_CONFIG0) % 512 == 0U, INFO_BLOCK_NVME_CONFIG0_wrong_size);
typedef struct INFO_BLOCK_NVME_CONFIG1            INFO_BLOCK_NVME_CONFIG1, *INFO_BLOCK_NVME_CONFIG1_PTR;
struct INFO_BLOCK_NVME_CONFIG1
{
    NVME_PS_DES ps_des[NVME_MAX_PS_NUM];   // 1536,2,0x028A,0x00,0x00,0xFF,0xFF
                                            // 1538,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1539,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : for MXPS (0 is 0.01W, 1 is 0.0001W) Bit 1 : for NOPS (0 is OP, 1 is Non-OP) Bit 2..7 : RSV
                                            // 1540,4,0x0000,0x00,0x00,0xFF,0xFF
                                            // 1544,4,0x0000,0x00,0x00,0xFF,0xFF
                                            // 1548,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..4 : for RRT Bit 5..7 : RSV
                                            // 1549,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..4 : for RRL Bit 5..7 : RSV
                                            // 1550,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..4 : for RWT Bit 5..7 : RSV
                                            // 1551,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..4 : for RWL Bit 5..7 : RSV
                                            // 1552,2,0x0000,0x00,0x00,0xFF,0xFF
                                            // 1554,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..5 : RSV Bit 6..7 : IPS
                                            // 1555,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1556,2,0x0000,0x00,0x00,0xFF,0xFF
                                            // 1558,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..2 : for APW Bit 3..5 : RSV Bit 6..7 : for APS
                                            // 1559,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1560,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1561,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1562,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..3 : for EPFRTS Bit 4..7 : for FQVTS
                                            // 1563,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..3 : for EPFVTS Bit 4..7 : for RSV
                                            // 1564,4,0x00,0x00,0x00,0xFF,0xFF
                                            // 1568,2,0xD7D2,0x00,0x00,0xFF,0xFF
                                            // 1570,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1571,1,0x01,0x00,0x00,0xFF,0xFF,Bit 0 : for MXPS (0 is 0.01W, 1 is 0.0001W) Bit 1 : for NOPS (0 is OP, 1 is Non-OP) Bit 2..7 : RSV
                                            // 1572,4,0x0000,0x00,0x00,0xFF,0xFF
                                            // 1576,4,0x0000,0x00,0x00,0xFF,0xFF
                                            // 1580,1,0x01,0x00,0x00,0xFF,0xFF,Bit 0..4 : for RRT Bit 5..7 : RSV
                                            // 1581,1,0x01,0x00,0x00,0xFF,0xFF,Bit 0..4 : for RRL Bit 5..7 : RSV
                                            // 1582,1,0x01,0x00,0x00,0xFF,0xFF,Bit 0..4 : for RWT Bit 5..7 : RSV
                                            // 1583,1,0x01,0x00,0x00,0xFF,0xFF,Bit 0..4 : for RWL Bit 5..7 : RSV
                                            // 1584,2,0x0000,0x00,0x00,0xFF,0xFF
                                            // 1586,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..5 : RSV Bit 6..7 : IPS
                                            // 1587,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1588,2,0x0000,0x00,0x00,0xFF,0xFF
                                            // 1590,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..2 : for APW Bit 3..5 : RSV Bit 6..7 : for APS
                                            // 1591,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1592,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1593,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1594,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..3 : for EPFRTS Bit 4..7 : for FQVTS
                                            // 1595,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..3 : for EPFVTS Bit 4..7 : for RSV
                                            // 1596,4,0x00,0x00,0x00,0xFF,0xFF
                                            // 1600,2,0xB0C2,0x00,0x00,0xFF,0xFF
                                            // 1602,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1603,1,0x01,0x00,0x00,0xFF,0xFF,Bit 0 : for MXPS (0 is 0.01W, 1 is 0.0001W) Bit 1 : for NOPS (0 is OP, 1 is Non-OP) Bit 2..7 : RSV
                                            // 1604,4,0x0000,0x00,0x00,0xFF,0xFF
                                            // 1608,4,0x0000,0x00,0x00,0xFF,0xFF
                                            // 1612,1,0x02,0x00,0x00,0xFF,0xFF,Bit 0..4 : for RRT Bit 5..7 : RSV
                                            // 1613,1,0x02,0x00,0x00,0xFF,0xFF,Bit 0..4 : for RRL Bit 5..7 : RSV
                                            // 1614,1,0x02,0x00,0x00,0xFF,0xFF,Bit 0..4 : for RWT Bit 5..7 : RSV
                                            // 1615,1,0x02,0x00,0x00,0xFF,0xFF,Bit 0..4 : for RWL Bit 5..7 : RSV
                                            // 1616,2,0x0000,0x00,0x00,0xFF,0xFF
                                            // 1618,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..5 : RSV Bit 6..7 : IPS
                                            // 1619,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1620,2,0x0000,0x00,0x00,0xFF,0xFF
                                            // 1622,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..2 : for APW Bit 3..5 : RSV Bit 6..7 : for APS
                                            // 1623,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1624,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1625,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1626,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..3 : for EPFRTS Bit 4..7 : for FQVTS
                                            // 1627,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..3 : for EPFVTS Bit 4..7 : for RSV
                                            // 1628,4,0x00,0x00,0x00,0xFF,0xFF
                                            // 1632,2,0x012C,0x00,0x00,0xFF,0xFF
                                            // 1634,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1635,1,0x03,0x00,0x00,0xFF,0xFF,Bit 0 : for MXPS (0 is 0.01W, 1 is 0.0001W) Bit 1 : for NOPS (0 is OP, 1 is Non-OP) Bit 2..7 : RSV
                                            // 1636,4,0x00001388,0x00,0x00,0xFF,0xFF
                                            // 1640,4,0x00002710,0x00,0x00,0xFF,0xFF
                                            // 1644,1,0x03,0x00,0x00,0xFF,0xFF,Bit 0..4 : for RRT Bit 5..7 : RSV
                                            // 1645,1,0x03,0x00,0x00,0xFF,0xFF,Bit 0..4 : for RRL Bit 5..7 : RSV
                                            // 1646,1,0x03,0x00,0x00,0xFF,0xFF,Bit 0..4 : for RWT Bit 5..7 : RSV
                                            // 1647,1,0x03,0x00,0x00,0xFF,0xFF,Bit 0..4 : for RWL Bit 5..7 : RSV
                                            // 1648,2,0x00,0x00,0x00,0xFF,0xFF
                                            // 1650,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..5 : RSV Bit 6..7 : IPS
                                            // 1651,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1652,2,0x0000,0x00,0x00,0xFF,0xFF
                                            // 1654,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..2 : for APW Bit 3..5 : RSV Bit 6..7 : for APS
                                            // 1655,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1656,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1657,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1658,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..3 : for EPFRTS Bit 4..7 : for FQVTS
                                            // 1659,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..3 : for EPFVTS Bit 4..7 : for RSV
                                            // 1660,4,0x00,0x00,0x00,0xFF,0xFF
                                            // 1664,2,0x0032,0x00,0x00,0xFF,0xFF
                                            // 1666,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1667,1,0x03,0x00,0x00,0xFF,0xFF,Bit 0 : for MXPS (0 is 0.01W, 1 is 0.0001W) Bit 1 : for NOPS (0 is OP, 1 is Non-OP) Bit 2..7 : RSV
                                            // 1668,4,0x00002710,0x00,0x00,0xFF,0xFF
                                            // 1672,4,0x00007530,0x00,0x00,0xFF,0xFF
                                            // 1676,1,0x04,0x00,0x00,0xFF,0xFF,Bit 0..4 : for RRT Bit 5..7 : RSV
                                            // 1677,1,0x04,0x00,0x00,0xFF,0xFF,Bit 0..4 : for RRL Bit 5..7 : RSV
                                            // 1678,1,0x04,0x00,0x00,0xFF,0xFF,Bit 0..4 : for RWT Bit 5..7 : RSV
                                            // 1679,1,0x04,0x00,0x00,0xFF,0xFF,Bit 0..4 : for RWL Bit 5..7 : RSV
                                            // 1680,2,0x00,0x00,0x00,0xFF,0xFF
                                            // 1682,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..5 : RSV Bit 6..7 : IPS
                                            // 1683,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1684,2,0x0000,0x00,0x00,0xFF,0xFF
                                            // 1686,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..2 : for APW Bit 3..5 : RSV Bit 6..7 : for APS
                                            // 1687,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1688,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1689,1,0x00,0x00,0x00,0xFF,0xFF
                                            // 1690,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..3 : for EPFRTS Bit 4..7 : for FQVTS
                                            // 1691,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..3 : for EPFVTS Bit 4..7 : for RSV
                                            // 1692,4,0x00,0x00,0x00,0xFF,0xFF
                                            // 1696,32,0x00,0x00,0x00,0xFF,0xFF,Power State 5 Descriptor
                                            // 1728,32,0x00,0x00,0x00,0xFF,0xFF,Power State 6 Descriptor
                                            // 1760,32,0x00,0x00,0x00,0xFF,0xFF,Power State 7 Descriptor
    U8 short_dst_state[16];   // 1792,1,0x01,0x00,0x00,0xFF,0xFF,Index[0] of array is the current state, value is the next state
                            // 1793,1,0x02,0x00,0x00,0xFF,0xFF,Index[1] of array is the current state, value is the next state
                            // 1794,1,0x07,0x00,0x00,0xFF,0xFF,Index[2] of array is the current state, value is the next state
                            // 1795,1,0x00,0x00,0x00,0xFF,0xFF,Index[3] of array is the current state, value is the next state
                            // 1796,1,0x00,0x00,0x00,0xFF,0xFF,Index[4] of array is the current state, value is the next state
                            // 1797,1,0x00,0x00,0x00,0xFF,0xFF,Index[5] of array is the current state, value is the next state
                            // 1798,1,0x00,0x00,0x00,0xFF,0xFF,Index[6] of array is the current state, value is the next state
                            // 1799,1,0x08,0x00,0x00,0xFF,0xFF,Index[7] of array is the current state, value is the next state
                            // 1800,1,0x09,0x00,0x00,0xFF,0xFF,Index[8] of array is the current state, value is the next state
                            // 1801,1,0xFF,0x00,0x00,0xFF,0xFF,Index[9] of array is the current state, value is the next state
                             // 1802,1,0x00,0x00,0x00,0xFF,0xFF,Index[10] of array is the current state, value is the next state
                             // 1803,1,0x00,0x00,0x00,0xFF,0xFF,Index[11] of array is the current state, value is the next state
                             // 1804,1,0x00,0x00,0x00,0xFF,0xFF,Index[12] of array is the current state, value is the next state
                             // 1805,1,0x00,0x00,0x00,0xFF,0xFF,Index[13] of array is the current state, value is the next state
                             // 1806,1,0x00,0x00,0x00,0xFF,0xFF,Index[14] of array is the current state, value is the next state
                             // 1807,1,0x00,0x00,0x00,0xFF,0xFF,Index[15] of array is the current state, value is the next state                                    
    U8 ext_dst_state[16];   // 1808,1,0x01,0x00,0x00,0xFF,0xFF,Index[0] of array is the current state, value is the next state
                            // 1809,1,0x02,0x00,0x00,0xFF,0xFF,Index[1] of array is the current state, value is the next state
                            // 1810,1,0x07,0x00,0x00,0xFF,0xFF,Index[2] of array is the current state, value is the next state
                            // 1811,1,0x00,0x00,0x00,0xFF,0xFF,Index[3] of array is the current state, value is the next state
                            // 1812,1,0x00,0x00,0x00,0xFF,0xFF,Index[4] of array is the current state, value is the next state
                            // 1813,1,0x00,0x00,0x00,0xFF,0xFF,Index[5] of array is the current state, value is the next state
                            // 1814,1,0x00,0x00,0x00,0xFF,0xFF,Index[6] of array is the current state, value is the next state
                            // 1815,1,0x08,0x00,0x00,0xFF,0xFF,Index[7] of array is the current state, value is the next state
                            // 1816,1,0x09,0x00,0x00,0xFF,0xFF,Index[8] of array is the current state, value is the next state
                            // 1817,1,0xFF,0x00,0x00,0xFF,0xFF,Index[9] of array is the current state, value is the next state
                            // 1818,1,0x00,0x00,0x00,0xFF,0xFF,Index[10] of array is the current state, value is the next state
                            // 1819,1,0x00,0x00,0x00,0xFF,0xFF,Index[11] of array is the current state, value is the next state
                            // 1820,1,0x00,0x00,0x00,0xFF,0xFF,Index[12] of array is the current state, value is the next state
                            // 1821,1,0x00,0x00,0x00,0xFF,0xFF,Index[13] of array is the current state, value is the next state
                            // 1822,1,0x00,0x00,0x00,0xFF,0xFF,Index[14] of array is the current state, value is the next state
                            // 1823,1,0x00,0x00,0x00,0xFF,0xFF,Index[15] of array is the current state, value is the next state                                     
    U8 Reserved[16];   // 1824,16,0x00,0x00,0x00,0xFF,0xFF                
    U16 enter_lpm_ltr_value;   // 1840,2,0x000F,0x00,0x00,0xFF,0xFF,LTR Value for Enter LPM (only 10 bits is valid)
    U16 leave_lpm_ltr_value;   // 1842,2,0x0046,0x00,0x00,0xFF,0xFF,LTR Value for Leave LPM (only 10 bits is valid)
    U16 ltr_act2_value;   // 1844,2,0x00FA,0x00,0x00,0xFF,0xFF,LTR Value for Enter Act 2 mode
    U16 ltr_semi_idle_value;   // 1846,2,0x028A,0x00,0x00,0xFF,0xFF,LTR Value for Enter Semi Idle mode
    U8 enter_lpm_ltr_scale;   // 1848,1,0x04,0x00,0x00,0xFF,0xFF,LTR Scale for Enter LPM (only 3 bits is valid)
    U8 leave_lpm_ltr_scale;  // 1849,1,0x02,0x00,0x00,0xFF,0xFF,LTR Scale for Leave LPM (only 3 bits is valid)
    U8 ltr_act2_scale;   // 1850,1,0x02,0x00,0x00,0xFF,0xFF,LTR Scale for Enter Act 2 mode
    U8 ltr_semi_idle_scale;   // 1851,1,0x02,0x00,0x00,0xFF,0xFF,LTR Scale for Enter Semi Idle mode
    U32 ltr_act2_thres;   // 1852,4,0x00000032,0x00,0x00,0xFF,0xFF
    U32 ltr_semi_idle_thres;   // 1856,4,0x000000C8,0x00,0x00,0xFF,0xFF
    U32 ps4_enter_lpm_5_2_limit;   // 1860,4,0x00,0x00,0x00,0xFF,0xFF,PS4 enter time (power on reset)
    U16 ps_to_lpm_time_thres[NVME_MAX_PS_NUM];   // 1864,16,0x00000000000000000000000A000A000A,0x00,0x00,0xFF,0xFF,i = 0 ~ 7
    U8 chk_rcvry_cnt_interval;   // 1880,1,0x3C,0x00,0x00,0xFF,0xFF,Interval for checking PCIe Recovery Count
    U8 chk_rcvry_cnt_thres;   // 1881,1,0x32,0x00,0x00,0xFF,0xFF,Threshold of checking PCIe Recovery Count
    U8 aspm_l1_delay;   // 1882,1,0x00,0x00,0x00,0xFF,0xFF,Delay time before entering ASPM L1(E12: 5 bits, E16 & 5901: 8bits)
    U8 bootup_rdy_time;   // 1883,1,0x11,0x00,0x00,0xFF,0xFF
    U8 lpm_regret_time;   // 1884,1,0x64,0x00,0x00,0xFF,0xFF
    U8 LPM_HMB_EN_DELAY[2];   // 1885,2,0x0096,0x00,0x00,0xFF,0xFF,HMB delay time after wakeup from LPM 5.2            
    U8 Reserved_1[33];   // 1887,33,0x00,0x00,0x00,0xFF,0xFF                
    NVME_CAP_SUP cap_sup;   // 1920,2,0x0809,0x00,0x00,0xFF,0xFF,Bit 0 : Contiguous Queues Required(CQR) Bit 1 : Arbitration Mechanism Supported(AMS) - Support WRR Bit 2 : Arbitration Mechanism Supported(AMS) - Support Vendor Specific Bit 3 : NVM Subsystem Reset Supported(NSSRS) for PF Bit 4 : NVM Subsystem Reset Supported(NSSRS) for VF Bit 5 : Boot Partition Support(BPS) for PF Bit 6 : Boot Partition Support(BPS) for VF Bit 7 : Persistent Memory Region Supported(PMRS) Bit 8 : Controller Memory Buffer Supported(CMBS) Bit 9 : NVM Subsystem Shutdown Supported(NSSS) for PF Bit 10 : NVM Subsystem Shutdown Supported(NSSS) for VF Bit 11 : Controller Ready with Media Support(CRWMS) Bit 12 : Controller Ready Independent of Media Support(CRIMS) for PF Bit 13 : Controller Ready Independent of Media Support(CRIMS) for VF Bit 14 .. 15 : RSV
    U16 cap_mqes;   // 1922,2,0x3FFF,0x00,0x00,0xFF,0xFF,Maximum Queue Entries Supported
    U8 cap_to;   // 1924,1,0x14,0x00,0x00,0xFF,0xFF,Timeout
    NVME_CAP_CSS cap_css;   // 1925,1,0x01,0x00,0x00,0xFF,0xFF,Bit 0 : Command Set Supported(CSS) - Support NVM Command Set(CAP.CSS[0]) Bit 1 .. 5 : RSV Bit 6 : Command Set Supported(CSS) - Support one or more I/O Command Set or support CSI field(CAP.CSS[6]) Bit 7 : Command Set Supported(CSS) - Support Admin Command Set Only(CAP.CSS[7])
    NVME_CAP_MPS cap_mps;   // 1926,1,0x10,0x00,0x00,0xFF,0xFF,Bit 0..3 : Memory Page Size Minimum (MPSMIN) Bit 4..7 : Memory Page Size Maximum (MPSMAX)
    NVME_CAP_MISC cap_misc;   // 1927,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..3 : Doorbell Stride Bit 4..5 : Controller Power Scope Bit 6..7 : RSV
    NVME_VS vs;   // 1928,4,0x00020000,0x00,0x00,0xFF,0xFF,Bit 0..7 : Minor Version Number(MNR) Bit 8..15 : RSV Bit 16..31 : Major Version Number(MJR)
    NVME_CRTO crto;   // 1932,4,0x00000014,0x00,0x00,0xFF,0xFF,Bit 0..15 : Controller Ready with Media Timeout(CRWMT) Bit 16..32 : Controller Ready Independent of Media Timeout(CRIMT)
    NVME_CTM_CTRL ctm_ctrl;   // 1936,4,0x00011170,0x00,0x00,0xFF,0xFF,Command timeout setting in CMGR Bit 0..30 : Command Timeout Threshold Bit 31 : RSV
    U16 ai_vuc_timeout_ms_thr;   // 1940,2,0x0BB8,0x00,0x00,0xFF,0xFF
    U8 ai_vuc_timeout_sct;   // 1942,1,0x00,0x00,0x00,0xFF,0xFF
    U8 ai_vuc_timeout_sc;  // 1943,1,0x06,0x00,0x00,0xFF,0xFF 
    U8 ai_vuc_fail_sct;   // 1944,1,0x00,0x00,0x00,0xFF,0xFF
    U8 ai_vuc_fail_sc;   // 1945,1,0x06,0x00,0x00,0xFF,0xFF
    U8 ai_vuc_not_ready_sct;   // 1946,1,0x00,0x00,0x00,0xFF,0xFF
    U8 ai_vuc_not_ready_sc;   // 1947,1,0x06,0x00,0x00,0xFF,0xFF
    U8 ai_vuc_disable_sct;   // 1948,1,0x00,0x00,0x00,0xFF,0xFF
    U8 ai_vuc_disable_sc;   // 1949,1,0x06,0x00,0x00,0xFF,0xFF
    U8 Reserved_2[2];   // 1950,2,0x00,0x00,0x00,0xFF,0xFF    
    NVME_MI_INFO mi_info;   // 1952,4,0x00800000,0x00,0x00,0xFF,0xFF,Bit 0 : RSV Bit 1 : (M) Arbitration Bit 2 : (M) Power Management Bit 3 : (O) LBA Range Type Bit 4 : (M) Temperature Threshold Bit 5 : (M) Error Recovery Bit 6 : (O) Volatile Write Cache Bit 7 : (M) Number of Queues Bit 8 : (M) Interrupt Coalescing Bit 9 : (M) Interrupt Vector Configuration Bit 10 : (M) Write Atomicity Normal Bit 11 : (M) Async Event Configuration Bit 12 : (O) Autonomous Power State Transition Bit 13 : (O) Host Memory Buffer Bit 14 : (O) Timestamp Bit 15 : (O) Keep Alive Timer Bit 16 : (O) Host Controlled Thermal Management Bit 17 : (O) Non-Operational Power State Config Bit 18 : (O) Read Recovery Level Config Bit 19 : (O) Predictable Latency Mode Config Bit 20 : (O) Predictable Latency Mode Window Bit 21 : (O) LBA Status Information Report Interval Bit 22 : (O) Host Behavior Support Bit 23 : (O) Sanitize Config Bit 24 : (O) Endurance Group Event Configuration Bit 25 : (O) I/O Command Set Profile Bit 26..31 : RSV
                            // 1956,4,0x00000000,0x00,0x00,0xFF,0xFF,the bit define is the same as IPL_NVMe_Specific_Feature_sup
                            // 1960,4,0x0000,0x00,0x00,0xFF,0xFF,Bit 0 : Device Self-test Bit 1 : Firmware Activate/Commit Bit 2 : Firmware Image Download Bit 3 : Format NVM Bit 4 : Namespace Management Bit 5 : Namespace Attachment Bit 6 : Sanitize Bit 7 : Security Send Bit 8 : Security Receive Bit 9 : Set Features Bit 10 : Virtualization Management Bit 11 : Capacity Management Bit 12 : Get lba status Bit 13 : Lockdown Bit 14 : VUC No Data Bit 15 : VUC Data In Bit 16 : VUC Data Out Bir 17..31 : RSV
                            // 1964,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..4 : RSV Bit 5 : (O) Enhanced Controller Metadata Bit 6 : (O) Controller Metadata Bit 7 : (O) Namespace Metadata
                            // 1965,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : PCIe Configuration Read Bit 1 : PCIe Configuration Write Bit 2 : PCIe Memory Read Bit 3 : PCIe Memory Write Bit 4..7 : RSV
                            // 1966,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : VPD Write Bit 1 : Reset Bit 2 : Shutdown Bit 3 : Management Endpoint Buffer read Bit 4 : Management Endpoint Buffer write Bit 5..7 : RSV
                            // 1967,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : Read NVMe-MI Data Structure Bit 1 : Configuration Set Bit 2 : Configuration Get Bit 3 : VPD Write Bit 4 : Reset Bit 5 : Shutdown Bit 6..7 : RSV
                            // 1968,4,0x00010000,0x00,0x00,0xFF,0xFF,Bit 0 : Changed namespace list Bit 1 : Cmd sup and effects Bit 2 : Device self-test Bit 3 : Telemery host-initiated Bit 4 : Telemetry Ctrl-initiated Bit 5 : Endurance group info Bit 6 : Predictable latency per NVM set Bit 7 : Predectable latenct event aggregate Bit 8 : Asymmetric namespace access Bit 9 : Persisten event Bit 10 : LBA status info Bit 11 : Endurance group event aggregate Bit 12 : Media unit status Bit 13 : Supported capacity configuration list Bit 14 : NVMe-MI cmds sup and effects Bit 15 : Cmd and feature lockdown Bit 16 : Boot partition Bit 17 : Rotational Media info Bit 18 : Discovery Bit 19 : Reservation notification Bit 20 : Sanitize Status Bit 21 : Changed Zone list Bit 22..31 : RSV
                            // 1972,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : Micron_vdr_log_sup Bit 1 : Seagate_vdr_log_sup Bit 2 : Dell_vdr_log_sup Bit 3 : Lenovo_vdr_log_sup Bit 4 : HPI_vdr_log_sup Bit 5..7 : RSV
                            // 1973,1,0x01,0x00,0x00,0xFF,0xFF,Bit 0 : CIAPS Bit 1..7 : RSV
                            // 1974,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : Get log page Bit 1..7 : RSV
                            // 1975,1,0x01,0x00,0x00,0xFF,0xFF,Bit 0 : NVMe Storage Device (NVMESD) Bit 1 : NVMe Enclosure (NVMEE) Bit 2..7 : RSV
                            // 1976,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..6 : VPD Write Cycles Remaining (VWCR) Bit 7 : VPD Write Cycles Remaining Valid (VWCRV)
                            // 1977,1,0x01,0x00,0x00,0xFF,0xFF,Bit 0 : SMBus/I2C Port Management Endpoint (SMBUSME) Bit 1 : PCIe Port Management Endpoint (PCIEME) Bit 2..7 : RSV
                            // 1978,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : opt_eid0_not_tp0 Bit 1..7 : RSV
                            // 1979,21,0x00,0x00,0x00,0xFF,0xFF
                            // 2000,4,0x00,0x00,0x00,0xFF,0xFF,Management Endpoint Buffer Size
                            // 2004,44,0x00,0x00,0x00,0xFF,0xFF
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_NVME_CONFIG1) % 512 == 0U, INFO_BLOCK_NVME_CONFIG1_wrong_size);
typedef struct INFO_BLOCK_HOST_CONFIG            INFO_BLOCK_HOST_CONFIG, *INFO_BLOCK_HOST_CONFIG_PTR;
struct INFO_BLOCK_HOST_CONFIG
{
    U16 record_req_time_threshold;   // 2048,2,0x0002,0x00,0x00,0xFF,0xFF,threshild of recording foreign req execte time in ms
    U16 record_stm_time_threshold;   // 2050,2,0x000A,0x00,0x00,0xFF,0xFF,threshold of recording stm execute time in ms
    U8 hmb_conf;   // 2052,1,0x00,0x00,0x00,0xFF,0xFF,independent control cop1 hmb mode bit 0 : cop1 HMB bit 1 : AOM on HMB
    U8 auto_int_coalesce;   // 2053,1,0x01,0x00,0x00,0xFF,0xFF
    U8 Reserved[506];   // 2054,506,0x00,0x00,0x00,0xFF,0xFF
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_HOST_CONFIG) % 512 == 0U, INFO_BLOCK_HOST_CONFIG_wrong_size);
typedef struct info_block_Sector_5_RDT_Configure            INFO_BLOCK_SECTOR_5_RDT_CONFIGURE, *INFO_BLOCK_SECTOR_5_RDT_CONFIGURE_PTR;
struct info_block_Sector_5_RDT_Configure
{
    U8 Header[3];   // 2560,1,0x52,0x00,0x00,0xFF,0xFF,ASCII
                     // 2561,1,0x44,0x00,0x00,0xFF,0xFF,ASCII
                     // 2562,1,0x54,0x00,0x00,0xFF,0xFF,ASCII
    U8 read_write_delays;   // 2563,1,0x00,0x00,0x00,0xFF,0xFF
    U8 Host_link_waiting_time_sec[4];   // 2564,4,0x0000000F,0x00,0x00,0xFF,0xFF
    U8 Stop_by_DBT_1enable0disable;   // 2568,1,0x00,0x00,0x00,0xFF,0xFF
    U8 Flash_test_enable_Bit0TLC_Bit1SLC;   // 2569,1,0x03,0x00,0x00,0xFF,0xFF
    U8 SRAM_test_enable;   // 2570,1,0x01,0x00,0x00,0xFF,0xFF
    U8 DRAM_test_enable;   // 2571,1,0x01,0x00,0x00,0xFF,0xFF
    U8 Flash_SLC_test_loop[2];   // 2572,2,0x0002,0x00,0x00,0xFF,0xFF
    U8 Flash_SLC_test_cycle[2];   // 2574,2,0x0001,0x00,0x00,0xFF,0xFF
    U8 Flash_TLC_test_loop[2];   // 2576,2,0x0002,0x00,0x00,0xFF,0xFF
    U8 Flash_TLC_test_cycle[2];   // 2578,2,0x0001,0x00,0x00,0xFF,0xFF
    U8 SRAM_test_loop[2];   // 2580,2,0x0001,0x00,0x00,0xFF,0xFF
    U8 SRAM_test_cycle[2];   // 2582,2,0x0001,0x00,0x00,0xFF,0xFF
    U8 DRAM_test_loop[2];   // 2584,2,0x00,0x00,0x00,0xFF,0xFF
    U8 DRAM_test_cycle[2];   // 2586,2,0x00,0x00,0x00,0xFF,0xFF
    U8 Flash_dummy_loop;   // 2588,1,0x03,0x00,0x00,0xFF,0xFF,amber for kingston micron
    U8 SLC_dummy_loop;   // 2589,1,0x00,0x00,0x00,0xFF,0xFF,amber for kingston micron
    U8 erasepage_count_zero_thrd;   // 2590,1,0x00,0x00,0x00,0xFF,0xFF
    U8 flash_scan_window_ecc_bit;   // 2591,1,0x00,0x00,0x00,0xFF,0xFF
    U8 RDT_fast_mode;   // 2592,1,0x00,0x00,0x00,0xFF,0xFF
    U8 mst_debug;   // 2593,1,0x00,0x00,0x00,0xFF,0xFF
    U8 reserved_34[2];   // 2594,2,0x00,0x00,0x00,0xFF,0xFF
    union
    {
        U8 all;
        struct
        {
            U8 data_inversion: 1;
            U8 independent_epr_task: 1;
            U8 tlc_initial_flow_epr_for_all_cycle_for_kic: 1;
            U8 slc_initial_flow_epr_for_all_cycle_for_kic: 1;
        };
    } Special_nand_test_option;   // 2596,1,0x00,0x00,0x00,0xFF,0xFF,bit0: data inversion bit1: independent_epr_task (erase all blocks -> program all blocks -> read all blocks) bit 2 : tlc initial flow (E/P/R) for all cycle (for KIC) bit 3 : slc initial flow (E/P/R) for all cycle (for KIC)
    U8 Set_flash_interface;   // 2597,1,0x00,0x00,0x00,0xFF,0xFF,0x6: ONFI_NVDDR2_WITHOUT_TOGGLE2 0x5 : ONFI_NVDDR2 0x4 : ONFI_NVDDR 0x3 : TOGGLE2 0x2 : TOGGLE1 0x1 : LEGACY 0x0 : Use Fastest interface flash can achieve.
    U8 Set_flash_clock;   // 2598,1,0x00,0x00,0x00,0xFF,0xFF,0xFF : 266MHz(toggle-533) 0x7 : 200MHz(toggle-400) 0x6 : 166MHz(toggle-333) 0x5 : 100MHz(toggle-200) 0x4 : 83MHz (toggle-166) 0x3 : 50MHz 0x2 : 40MHz 0x1 : 10MHz 0x0 : Use Fastest clock flash can achieve.
    U8 RDT_Time_Temperature_Interval;   // 2599,1,0x00,0x00,0x00,0xFF,0xFF
    U8 SLC_TestTime_unit_minute[2];   // 2600,2,0xFFFF,0x00,0x00,0xFF,0xFF
    U8 SLC_CycleTimeOutunit_minute[2];   // 2602,2,0xFFFF,0x00,0x00,0xFF,0xFF
    U8 SLC_ECC_threshold[2];   // 2604,2,0xFFFF,0x00,0x00,0xFF,0xFF
    U8 SLC_NAND_MaxTotalBadBlockCountPerPlane;   // 2606,1,0x00,0x00,0x00,0xFF,0xFF
    U8 SLC_NandTestCycCount;   // 2607,1,0x00,0x00,0x00,0xFF,0xFF
    U8 SLC_Test_enable_16ce;   // 2608,1,0x00,0x00,0x00,0xFF,0xFF
    union
    {
        U8 all;
        struct
        {
            U8 nand_erase_fail_retry_times: 3;
            U8 nand_program_fail_retry_times: 3;
            U8 mlc_en_nand_force_16_ce: 1;
            U8 rsv: 1;
        };
    } Fail_Retry_Times;   // 2609,1,0x00,0x00,0x00,0xFF,0xFF,bit0..2 : nand erase fail retry times bit3..5 : nand program fail retry times bit6 : mlc en nand force 16 ce bit7: Rsv
    union
    {
        U8 all;
        struct
        {
            U8 _1_enable_nand_retry_read_0_disable: 1;
            U8 _1_enable_over_120_error_bit_trigger_gbb_mark: 1;
            U8 _1_enable_over_120_error_bit_trigger_scr: 1;
        };
    } Read_Error_option;   // 2610,1,0x01,0x00,0x00,0xFF,0xFF,bit0 : 1: enable NAND retry read, / 0 disable bit1 : 1: enable Over 120 error bit trigger GBB mark bit2 : 1: enable Over 120 error bit trigger SCR
    U8 RDT_AIPR_enable;   // 2611,1,0x00,0x00,0x00,0xFF,0xFF
    U8 NandTestTime_unit_minute[2];   // 2612,2,0xFFFF,0x00,0x00,0xFF,0xFF
    U8 NandCycleTimeOutunit_minute[2];   // 2614,2,0xFFFF,0x00,0x00,0xFF,0xFF
    U8 TLC_ECC_threshold[2];   // 2616,2,0xFFFF,0x00,0x00,0xFF,0xFF
    U8 NAND_MaxTotalBadBlockCountPerPlane;   // 2618,1,0x00,0x00,0x00,0xFF,0xFF
    U8 TLC_NandTestCycCount;   // 2619,1,0x00,0x00,0x00,0xFF,0xFF
    U8 NandTest_enable_16ce;   // 2620,1,0x00,0x00,0x00,0xFF,0xFF
    union
    {
        U8 all;
        struct
        {
            U8 nand_erase_fail_retry_times: 3;
            U8 nand_program_fail_retry_times: 3;
            U8 mlc_en_nand_force_16_ce: 1;
            U8 rsv: 1;
        };
    } Fail_Retry_Times_1;   // 2621,1,0x00,0x00,0x00,0xFF,0xFF,bit0..2 : nand erase fail retry times bit3..5 : nand program fail retry times bit6 : mlc en nand force 16 ce bit7: Rsv
    union
    {
        U8 all;
        struct
        {
            U8 _1_enable_nand_retry_read_0_disable: 1;
            U8 _1_enable_over_120_error_bit_trigger_gbb_mark: 1;
            U8 _1_enable_over_120_error_bit_trigger_scr_abort: 1;
            U8 _1_enable_retry_read_ok_trigger_gbb_mark: 1;
            U8 _1_enable_retry_read_ok_trigger_scr_abort: 1;
            U8 _1_enable_retry_read_ng_trigger_gbb_mark: 1;
            U8 _1_enable_retry_read_ng_trigger_scr_abort: 1;
            U8 _1_enable_stoptestuecc: 1;
        };
    } Read_Error_option_1;   // 2622,1,0x01,0x00,0x00,0xFF,0xFF,bit0 : 1: enable NAND retry read, 0 disable bit1 : 1: enable Over 120 error bit trigger GBB mark bit2 : 1: enable Over 120 error bit trigger SCR abort bit3 : 1: enable retry read OK trigger GBB mark bit4 : 1: enable retry read OK trigger SCR abort bit5 : 1: enable retry read NG trigger GBB mark bit6 : 1: enable retry read NG trigger SCR abort bit7 : 1: enable StopTestUECC
    U8 Micron_Flash_TLC_Dummy_Loop;   // 2623,1,0x00,0x00,0x00,0xFF,0xFF
    U8 Micron_Flash_SLC_Dummy_Loop;   // 2624,1,0x00,0x00,0x00,0xFF,0xFF
    U8 Micron_BEC_Histogram_Limit_Lower;   // 2625,1,0x00,0x00,0x00,0xFF,0xFF
    U8 Micron_BEC_Histogram_Limit_Upper;   // 2626,1,0x00,0x00,0x00,0xFF,0xFF
    U8 Micron_Info_Ecc_Corrected_Bit_Count;   // 2627,1,0x00,0x00,0x00,0xFF,0xFF
    U8 Micron_BEC_Histogram_Enable;   // 2628,1,0x00,0x00,0x00,0xFF,0xFF
    U8 Flash_test_delay_time[2];   // 2629,2,0x00,0x00,0x00,0xFF,0xFF
    U8 TLC_Retention_Read_ECC_Threshold;   // 2631,1,0x00,0x00,0x00,0xFF,0xFF
    U8 read_write_delayms[2];   // 2632,2,0x00,0x00,0x00,0xFF,0xFF
    U8 TP_test_enable;   // 2634,1,0x00,0x00,0x00,0xFF,0xFF
    U8 Reserved;   // 2635,1,0x00,0x00,0x00,0xFF,0xFF
    U8 XLC_Full_Die_Loop[2];   // 2636,2,0x00,0x00,0x00,0xFF,0xFF
    U8 XLC_Full_Die_Dummy_Loop;   // 2638,1,0x00,0x00,0x00,0xFF,0xFF
    U8 XLC_Full_Die_Loop_ECC_Threshold[2];   // 2639,2,0x00,0x00,0x00,0xFF,0xFF
    U8 XLC_Full_Die_Read_Verify_Interval;   // 2641,1,0x00,0x00,0x00,0xFF,0xFF
    U8 XLC_Retention_ECC_Threshold[2];   // 2642,2,0x00,0x00,0x00,0xFF,0xFF
    U8 XLC_Retention_Time[2];   // 2644,2,0x00,0x00,0x00,0xFF,0xFF
    U8 flash_xlc_test_cycle[2];   // 2646,2,0x00,0x00,0x00,0xFF,0xFF
    union
    {
        U8 all;
        struct
        {
            U8 _1_enable_nand_retry_read_0_disable: 1;
        };
    } xlc_read_error_option;   // 2648,1,0x00,0x00,0x00,0xFF,0xFF,bit0 : 1: enable NAND retry read, 0: disable
    U8 SLC_Retention_EOT_Threshold[2];   // 2649,2,0x00,0x00,0x00,0xFF,0xFF
    U8 TLC_Retention_EOT_Threshold[2];   // 2651,2,0x00,0x00,0x00,0xFF,0xFF
    U8 SLC_Retention_Time[2];   // 2653,2,0x00,0x00,0x00,0xFF,0xFF
    U8 TLC_Retention_Time[2];   // 2655,2,0x00,0x00,0x00,0xFF,0xFF
    U8 Read_Margin_DR_DL_Threshold;   // 2657,1,0x00,0x00,0x00,0xFF,0xFF
    U8 Read_Margin_DR_Threshold;   // 2658,1,0x00,0x00,0x00,0xFF,0xFF
    U8 Check_Precondition_First_Section_Index[2];   // 2659,2,0x00,0x00,0x00,0xFF,0xFF
    U8 Check_Precondition_First_Section_Size[2];   // 2661,2,0x00,0x00,0x00,0xFF,0xFF
    U8 Check_Precondition_Second_Section_Index[2];   // 2663,2,0x00,0x00,0x00,0xFF,0xFF
    U8 Check_Precondition_Second_Section_Size[2];   // 2665,2,0x00,0x00,0x00,0xFF,0xFF
    U8 Check_Precondition_Third_Section_Index[2];   // 2667,2,0x00,0x00,0x00,0xFF,0xFF
    U8 Check_Precondition_Third_Section_Size[2];   // 2669,2,0x00,0x00,0x00,0xFF,0xFF
    U8 Flash_IO_Test_Count[2];   // 2671,2,0x00,0x00,0x00,0xFF,0xFF
    U8 Flash_IO_Test_Max_Raw_Bit_Error[2];   // 2673,2,0x00,0x00,0x00,0xFF,0xFF
    U8 Reserved_1[13];   // 2675,13,0x00,0x00,0x00,0xFF,0xFF
    U8 PSID[32];   // 2688,32,0x00,0x00,0x00,0xFF,0xFF
    U8 SramTestTime_unit_minute;   // 2720,1,0x00,0x00,0x00,0xFF,0xFF
    U8 industrial_production_flow;   // 2721,1,0x00,0x00,0x00,0xFF,0xFF
    U8 FakeBadPerPlane[2];   // 2722,2,0x00,0x00,0x00,0xFF,0xFF
    U8 Reserved_2[60];   // 2724,60,0x00,0x00,0x00,0xFF,0xFF
    U8 DramTestTime_unit_minute;   // 2784,1,0x00,0x00,0x00,0xFF,0xFF
    union
    {
        U8 all;
        struct
        {
            U8 _1_enable_dram_selfrefresh_0_disable: 1;
            U8 _1_enable_dram_zebra_test_0_disable: 1;
            U8 _1_enable_dram_march_test_0_disable: 1;
            U8 _1_enable_dram_burst_test_0_disable: 1;
            U8 _1_enable_sdr_normal_test: 1;
            U8 _1_enable_sdr_scan_window_test: 1;
            U8 _1_rsv: 1;
            U8 _1_rsv_1: 1;
        };
    } Dram_Test_Option;   // 2785,1,0x00,0x00,0x00,0xFF,0xFF,bit0 : 1: enable DRAM selfrefresh, 0: disable bit1 : 1: enable DRAM zebra test, 0: disable bit2 : 1: enable DRAM march test, 0: disable bit3 : 1: enable DRAM burst test, 0: disable bit4 : 1: enable SDR normal test bit5 : 1: enable SDR scan window test bit6 : 1: rsv bit7 : 1: rsv
    U8 DRAM_waiting_time_to_run_sec[4];   // 2786,4,0x00,0x00,0x00,0xFF,0xFF
    U8 Reserved_3[58];   // 2790,58,0x00,0x00,0x00,0xFF,0xFF
    U8 SN[20];   // 2848,20,0x00,0x00,0x00,0xFF,0xFF
    U8 Current_test_markHTLT;   // 2868,1,0x00,0x00,0x00,0xFF,0xFF,0:HT 1:LT
    union
    {
        U8 all;
        struct
        {
            U8 _1force_show_uart_0_normal_show_uart: 1;
            U8 _1skip_flash_a_ddr_random_0_random: 1;
            U8 _1_skip_sata_connect_check_0_check: 1;
            U8 _1_test_count_rsv_g_8_0_block_count_all: 1;
            U8 _1_detail_information_enable: 1;
            U8 _1_rsv_en_b: 1;
            U8 _1_rsv_en_c: 1;
            U8 _1_rsv_en_d: 1;
        };
    } Special_for_RD;   // 2869,1,0x00,0x00,0x00,0xFF,0xFF,bit0 : 1:force show UART, 0: normal show UART bit1 : 1:skip flash a ddr random, 0: random bit2 : 1: skip SATA connect check, 0: check bit3 : 1: test count= Rsv_g *8, 0: block count = all bit4 : 1: detail information enable bit5 : 1: rsv_en_b bit6 : 1: rsv_en_c bit7 : 1: rsv_en_d
    U8 Bit0_1_enable_power_back_0_disable_Bit1_1_power_back_continue_cycle_0_restart_Bit_2bit7_rsv;   // 2870,1,0x00,0x00,0x00,0xFF,0xFF
    U8 Ramaxel;   // 2871,1,0x00,0x00,0x00,0xFF,0xFF
    U8 XOR_Key[4];   // 2872,4,0x00,0x00,0x00,0xFF,0xFF
    U8 WWN[8];   // 2876,8,0x00,0x00,0x00,0xFF,0xFF
    U8 Other_SN[20];   // 2884,20,0x00,0x00,0x00,0xFF,0xFF
    U8 Thermal_throttling_setting;   // 2904,1,0x00,0x00,0x00,0xFF,0xFF
    U8 RDT_Later_Bad_SPEC_Per_CE;   // 2905,1,0x00,0x00,0x00,0xFF,0xFF
    U8 Special_test_cycle[2];   // 2906,2,0x00,0x00,0x00,0xFF,0xFF
    U8 Log_interval[2];   // 2908,2,0x00,0x00,0x00,0xFF,0xFF
    U8 Block_quantity[2];   // 2910,2,0x00,0x00,0x00,0xFF,0xFF
    U8 Start_Block[2];   // 2912,2,0x00,0x00,0x00,0xFF,0xFF
    U8 End_Block[2];   // 2914,2,0x00,0x00,0x00,0xFF,0xFF
    U8 TLC_Ecc_threshold;   // 2916,1,0x00,0x00,0x00,0xFF,0xFF
    U8 SLC_Ecc_threshold;   // 2917,1,0x00,0x00,0x00,0xFF,0xFF
    union
    {
        U8 all;
        struct
        {
            U8 _1_do_random_test: 1;
            U8 _1_record_t_prog: 1;
            U8 _1_do_banking: 1;
            U8 _1_sample_block_mark_bad: 1;
            U8 _1_log_max_ecc: 1;
            U8 _1_enable_port_id: 1;
            U8 _1_dps_on: 1;
            U8 _1_onlycheckearlybad: 1;
        };
    } Option;   // 2918,1,0x00,0x00,0x00,0xFF,0xFF,bit0 : 1: Do Random Test bit1 : 1: Record t_Prog bit2 : 1: Do Banking bit3 : 1: Sample Block Mark Bad bit4 : 1: Log Max ECC bit5 : 1: Enable Port ID bit6 : 1: DPS ON bit7 : 1: OnlyCheckEarlyBad
    U8 Special_Test_Wait_Times;   // 2919,1,0x00,0x00,0x00,0xFF,0xFF
    U8 SLC_Special_Test_Wait_Times;   // 2920,1,0x00,0x00,0x00,0xFF,0xFF
    U8 SLC_test_cyclek;   // 2921,1,0x00,0x00,0x00,0xFF,0xFF
    U8 SLC_log_intervalk;   // 2922,1,0x00,0x00,0x00,0xFF,0xFF
    U8 Enable_Port_ID;   // 2923,1,0x00,0x00,0x00,0xFF,0xFF
    U8 SLC_Block_quantity[2];   // 2924,2,0x00,0x00,0x00,0xFF,0xFF
    U8 SLC_Start_Block[2];   // 2926,2,0x00,0x00,0x00,0xFF,0xFF
    U8 SLC_End_Block[2];   // 2928,2,0x00,0x00,0x00,0xFF,0xFF
    U8 COP1_search_test_cycle[2];   // 2930,2,0x00,0x00,0x00,0xFF,0xFF
    U8 Ambient_Temperature;   // 2932,1,0x00,0x00,0x00,0xFF,0xFF
    U8 TT_low_bound;   // 2933,1,0x00,0x00,0x00,0xFF,0xFF
    U8 TT_trig_point_Flash_retention_test;   // 2934,1,0x00,0x00,0x00,0xFF,0xFF
    U8 TT_up_bound;   // 2935,1,0x00,0x00,0x00,0xFF,0xFF
    U8 TLC_warning_EOT_bit[2];   // 2936,2,0x00,0x00,0x00,0xFF,0xFF
    U8 SLC_warning_EOT_bit[2];   // 2938,2,0x00,0x00,0x00,0xFF,0xFF
    union
    {
        U8 all;
        struct
        {
            U8 _1_hv_pattern0_test: 1;
            U8 _1_hv_pattern1_test: 1;
            U8 _1_hv_pattern2_test: 1;
            U8 _1_hv_pattern3_test: 1;
            U8 _1_hv_pattern4_test: 1;
            U8 _1_hv_pattern5_test: 1;
            U8 _1_hv_pattern6_test: 1;
            U8 _1_rsv: 1;
        };
    } HV_Pattern_enable;   // 2940,1,0x00,0x00,0x00,0xFF,0xFF,bit0 : 1: HV Pattern0 Test bit1 : 1: HV Pattern1 Test bit2 : 1: HV Pattern2 Test bit3 : 1: HV Pattern3 Test bit4 : 1: HV Pattern4 Test bit5 : 1: HV Pattern5 Test bit6 : 1: HV Pattern6 Test bit7 : 1: rsv MP: Hv_pattern_enable=0x7F
    U8 TLC_read_verify_interval;   // 2941,1,0x00,0x00,0x00,0xFF,0xFF
    U8 Record_TSB_flash_thermal;   // 2942,1,0x00,0x00,0x00,0xFF,0xFF
    U8 SLC_read_verify_interval;   // 2943,1,0x00,0x00,0x00,0xFF,0xFF
    U8 Partial_test_enable;   // 2944,1,0x00,0x00,0x00,0xFF,0xFF
    U8 Partial_vb_start[2];   // 2945,2,0x0010,0x00,0x00,0xFF,0xFF
    U8 Partial_vb_end[2];   // 2947,2,0x0018,0x00,0x00,0xFF,0xFF
    U8 CTL_Temp_Over_Spce;   // 2949,1,0x78,0x00,0x00,0xFF,0xFF
    U8 ddr_refresh_cycle_for_ramaxel;   // 2950,1,0x00,0x00,0x00,0xFF,0xFF,0: 3.8us 1: 0.02us 2: 3.42us 3: 6.82 us 4: 10.22us
    U8 start_bist_soc_low_tempsorintg_retention_flow;   // 2951,1,0x00,0x00,0x00,0xFF,0xFF
    U8 start_bist_soc_high_temp;   // 2952,1,0x00,0x00,0x00,0xFF,0xFF
    U8 start_bist_nand_low_temp;   // 2953,1,0x00,0x00,0x00,0xFF,0xFF
    U8 start_bist_nand_high_temp;   // 2954,1,0x00,0x00,0x00,0xFF,0xFF
    U8 max_wait_temp_time;   // 2955,1,0x00,0x00,0x00,0xFF,0xFF
    U8 max_reset_count;   // 2956,1,0x00,0x00,0x00,0xFF,0xFF
    U8 Voltage_setting;   // 2957,1,0x00,0x00,0x00,0xFF,0xFF
    U8 work_bist_soc_high_temp;   // 2958,1,0x00,0x00,0x00,0xFF,0xFF
    U8 work_bist_nand_high_temp;   // 2959,1,0x00,0x00,0x00,0xFF,0xFF
    U8 MP_use[20];   // 2960,20,0x00,0x00,0x00,0xFF,0xFF
    U8 epr_slc_bb_cnt_thrSLC_cycle_time_out[2];   // 2980,2,0x00,0x00,0x00,0xFF,0xFF
    U8 epr_tlc_bb_cnt_thrTLC_cycle_time_out[2];   // 2982,2,0x00,0x00,0x00,0xFF,0xFF
    U8 overecc_slc_bb_cnt_thr[2];   // 2984,2,0x00,0x00,0x00,0xFF,0xFF
    U8 overecc_tlc_bb_cnt_thr[2];   // 2986,2,0x00,0x00,0x00,0xFF,0xFF
    U8 con_epr_slc_bb_thr;   // 2988,1,0x00,0x00,0x00,0xFF,0xFF
    U8 con_epr_tlc_bb_thr;   // 2989,1,0x00,0x00,0x00,0xFF,0xFF
    U8 con_overecc_slc_bb_thr;   // 2990,1,0x00,0x00,0x00,0xFF,0xFF
    U8 con_overecc_tlc_bb_thr;   // 2991,1,0x00,0x00,0x00,0xFF,0xFF
    U8 pmic_control_slc_loop_AMST_CPU_CLK;   // 2992,1,0x00,0x00,0x00,0xFF,0xFF,CPU CLK (SYS=0) (SYS=1) (SYS=2) 0:666 MHz 0:333 MHz 0:166 Mhz 1:333 MHz 1:166 MHz 1:83 MHz
    U8 pmic_control_slc_loop_BMST_SYS_CLK;   // 2993,1,0x00,0x00,0x00,0xFF,0xFF,SYS CLK 0:333 MHz 1:166 MHz 2:83 MHz
    U8 pmic_control_tlc_loop_A;   // 2994,1,0x00,0x00,0x00,0xFF,0xFF
    U8 pmic_control_tlc_loop_B;   // 2995,1,0x00,0x00,0x00,0xFF,0xFF
    U8 pmic_slc_soc_voltage;   // 2996,1,0x00,0x00,0x00,0xFF,0xFF
    U8 pmic_tlc_soc_voltage;   // 2997,1,0x00,0x00,0x00,0xFF,0xFF
    U8 pmic_slc_flash_voltage;   // 2998,1,0x00,0x00,0x00,0xFF,0xFF
    U8 pmic_tlc_flash_voltage;   // 2999,1,0x00,0x00,0x00,0xFF,0xFF
    union
    {
        U8 all;
        struct
        {
            U8 _1_keep_rdt_logs_into_erl_dbt: 1;
            U8 _1_check_result_and_modify_led: 1;
            U8 _1_check_result_count_early: 1;
            U8 _1_rdt_ending_led: 1;
            U8 _1_vuc_only: 1;
            U8 _1_disable_erase_by_dbt: 1;
            U8 _1_flash_jump_to_save_log: 1;
            U8 _1_disable_voltage_setting: 1;
        };
    } Customer_special_setting;   // 3000,1,0x00,0x00,0x00,0xFF,0xFF,bit0 : 1: Keep RDT logs into ERL & DBT bit1 : 1: Check result and modify led bit2 : 1: Check result count early bit3 : 1: RDT ending led bit4 : 1: VUC only bit5 : 1: Disable Erase by DBT bit6 : 1 Flash jump to save log bit7 : 1 Disable voltage setting
    U8 Record_Read_Retry_Pass;   // 3001,1,0x00,0x00,0x00,0xFF,0xFF
    U8 Check_result_and_modify_led_threshold[12];   // 3002,12,0x00,0x00,0x00,0xFF,0xFF,442-443: bad threshold 444-445: erase fail threshold 446-447: program fail threshold 448-449: read fail threshold 440-451: bad per plane threshold 452-453: bad per die threshold
    U8 retention_flow;   // 3014,1,0x00,0x00,0x00,0xFF,0xFF
    U8 gpio_control_flow_cycle_count;   // 3015,1,0x00,0x00,0x00,0xFF,0xFF
    U8 DDR_Stress_Test_Time[2];   // 3016,2,0x00,0x00,0x00,0xFF,0xFF
    U8 Max_CE_Setting;   // 3018,1,0x00,0x00,0x00,0xFF,0xFF
    U8 vrlc_program_to_read_wait_sec[4];   // 3019,4,0x00,0x00,0x00,0xFF,0xFF
    U8 vhs_vhs1_to_vhs2_wait_sec[4];   // 3023,4,0x00,0x00,0x00,0xFF,0xFF
    U8 vhs_chunck_size;   // 3027,1,0x00,0x00,0x00,0xFF,0xFF
    U8 flash_medium_power_on_status_check_second_until_power_on[2];   // 3028,2,0x00,0x00,0x00,0xFF,0xFF
    U8 flash_read_after_powercycle_check_second_until_power_on[4];   // 3030,4,0x00,0x00,0x00,0xFF,0xFF
    union
    {
        U8 all;
        struct
        {
            U8 _1_tlcqlc_eot_do_read_retry: 1;
            U8 _1_slc_eot_do_read_retry: 1;
        };
    } EOT_with_read_retry;   // 3034,1,0x00,0x00,0x00,0xFF,0xFF,bit0 : 1 TLC/QLC eot do read retry bit 1: 1 SLC eot do read retry
    U8 Enable_PCIe_Loopback_Test;   // 3035,1,0x00,0x00,0x00,0xFF,0xFF
    union
    {
        U8 all;
        struct
        {
            U8 flash_power_on_cycle_test_enable: 1;
            U8 hv_power_on_pattern_enable: 1;
        };
    } Power_On_Pattern_Option;   // 3036,1,0x00,0x00,0x00,0xFF,0xFF,bit0 : flash_power_on_cycle_test_enable bit1 : hv_power_on_pattern_enable
    U8 IB_Table_version[3];   // 3037,3,0x00,0x00,0x00,0xFF,0xFF
    U8 read_retry_pass_count_spec[2];   // 3040,2,0x00,0x00,0x00,0xFF,0xFF
    union
    {
        U8 all;
        struct
        {
            U8 _1_hv_d1_to_d3_test: 1;
            U8 _1_ymtc_program_pattern: 1;
            U8 _1_slc_program_reset_program_test: 1;
            U8 _1_rsv: 1;
            U8 _1_rsv_1: 1;
            U8 _1_rsv_2: 1;
            U8 _1_rsv_3: 1;
            U8 _1_rsv_4: 1;
        };
    } HV_Pattern2_enable;   // 3042,1,0x00,0x00,0x00,0xFF,0xFF,bit0 : 1: HV D1 to D3 test bit1 : 1: YMTC Program Pattern bit2 : 1: SLC_PROGRAM_RESET_PROGRAM_TEST bit3 : 1: rsv bit4 : 1: rsv bit5 : 1: rsv bit6 : 1: rsv bit7 : 1: rsv MP: Hv_pattern2_enable=0xFF
    union
    {
        U8 all;
        struct
        {
            U8 _1_check_precondition_mark_enable: 1;
            U8 _1_rsv: 1;
            U8 _1_rsv_1: 1;
            U8 _1_rsv_2: 1;
            U8 _1_rsv_3: 1;
            U8 _1_rsv_4: 1;
            U8 _1_rsv_5: 1;
            U8 _1_rsv_6: 1;
        };
    } Kingston_Feature_enable;   // 3043,1,0x00,0x00,0x00,0xFF,0xFF,bit0 : 1: check precondition mark enable bit1 : 1: rsv bit2 : 1: rsv bit3 : 1: rsv bit4 : 1: rsv bit5 : 1: rsv bit6 : 1: rsv bit7 : 1: rsv MP: Kingston_Feature_enable=0xFF
    union
    {
        U8 all;
        struct
        {
            U8 _1_disable_lpm_pio_write_log: 1;
        };
    } Special_Test_Option_2;   // 3044,1,0x00,0x00,0x00,0xFF,0xFF,bit1 : 1 : Disable LPM PIO write log
    U8 NAND_SCR_LED_Pattern_Set_By_Ini_File;   // 3045,1,0x00,0x00,0x00,0xFF,0xFF
    U8 NAND_SCR_LED_On_Time[2];   // 3046,2,0x00,0x00,0x00,0xFF,0xFF
    U8 NAND_SCR_LED_Off_Time[2];   // 3048,2,0x00,0x00,0x00,0xFF,0xFF
    union
    {
        U8 all;
        struct
        {
            U8 _1_enable_led: 1;
        };
    } LED_support;   // 3050,1,0x01,0x00,0x00,0xFF,0xFF,bit0: 1 Enable LED
    U8 Reserved_4[17];   // 3051,17,0x00,0x00,0x00,0xFF,0xFF
    U8 CRC[4];   // 3068,4,0x00,0x00,0x00,0xFF,0xFF
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_5_RDT_CONFIGURE) % 512 == 0U, INFO_BLOCK_SECTOR_5_RDT_CONFIGURE_wrong_size);
typedef struct info_block_Sector_6_NAND_Configure            INFO_BLOCK_SECTOR_6_NAND_CONFIGURE, *INFO_BLOCK_SECTOR_6_NAND_CONFIGURE_PTR;
struct info_block_Sector_6_NAND_Configure
{
    U8 IPB_MAX_ACTIVE_CE;   // 3072,1,0x00,0x00,0x00,0xFF,0xFF,nan
    U8 IPB_MAX_ERASE_CE;   // 3073,1,0x00,0x00,0x00,0xFF,0xFF,nan
    U8 Reserved[30];   // 3074,30,0x00,0x00,0x00,0xFF,0xFF,nan
    U8 tlcslc_prog_timeout_cnt[2];   // 3104,2,0x00,0x00,0x00,0xFF,0xFF,how long will cop0 wait, while gather cache prog
    U8 tlcslc_read_timeout_cnt[2];   // 3106,2,0x00,0x00,0x00,0xFF,0xFF,how long will cop0 wait, while gather cache read
    U8 default_read_table_1[8];   // 3108,8,0x00,0x00,0x00,0xFF,0xFF,default specific read table 1 (read level) for NAND
    U8 default_read_table_2[8];   // 3116,8,0x00,0x00,0x00,0xFF,0xFF,default specific read table 2 (read level) for NAND
    U8 Reserved_1[7];   // 3124,8,0x00,0x00,0x00,0xFF,0xFF
    U8 disable_flh_cache_read_die_num;
    U8 aipr_enable;   // 3132,1,0x00,0x00,0x00,0xFF,0xFF,enable aipr feature
    U8 no_support_fast_read;   // 3133,1,0x00,0x00,0x00,0xFF,0xFF,disable fast read feature
    U8 Reserved_2;   // 3134,1,0x00,0x00,0x00,0xFF,0xFF
    U8 NXS_MODE;   // 3135,1,0x00,0x00,0x00,0xFF,0xFF,1: NCS MODE 2: NRC MODE
    union
    {
        U8 all;
        struct
        {
            U8 ncs_crc_dis: 1;
            U8 rsv: 7;
        };
    } NCS_OPTION;   // 3136,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : NCS_CRC DIS Bit 1..7 : RSV
    union
    {
        U8 all;
        struct
        {
            U8 nes_no_refresh: 1;
            U8 rsv: 7;
        };
    } NES_OPTION;   // 3137,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : NES_NO REFRESH Bit 1..7 : RSV
    union
    {
        U8 all;
        struct
        {
            U8 normal_retry_fail: 1;
            U8 hb_retry_faildepend_on_bit0: 1;
            U8 sb_retry_faildepend_on_bit1: 1;
            U8 raidecc_faildepend_on_bit2: 1;
        };
    } rdt_r_gen_fail_ctrl;   // 3138,1,0x00,0x00,0x00,0xFF,0xFF,Bit0 : Normal retry fail Bit1 : HB retry fail(depend on bit0) Bit2 : SB retry fail(depend on bit1) Bit3 : RAIDECC fail(depend on bit2)
    U8 rdt_r_gen_fail_count[8];   // 3139,8,0x00,0x00,0x00,0xFF,0xFF,how many read commands to generate one read error
    U8 Reserved_3[437];   // 3147,437,0x00,0x00,0x00,0xFF,0xFF
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_6_NAND_CONFIGURE) % 512 == 0U, INFO_BLOCK_SECTOR_6_NAND_CONFIGURE_wrong_size);
typedef struct info_block_Sector_7_FW_Advance_Configure_Hidden_Area            INFO_BLOCK_SECTOR_7_FW_ADVANCE_CONFIGURE_HIDDEN_AREA, *INFO_BLOCK_SECTOR_7_FW_ADVANCE_CONFIGURE_HIDDEN_AREA_PTR;
struct info_block_Sector_7_FW_Advance_Configure_Hidden_Area
{
    U8 Reserved[512];   // 3584,512,0x00,0x00,0x00,0xFF,0xFF
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_7_FW_ADVANCE_CONFIGURE_HIDDEN_AREA) % 512 == 0U, INFO_BLOCK_SECTOR_7_FW_ADVANCE_CONFIGURE_HIDDEN_AREA_wrong_size);
typedef struct info_block_Sector_8_Backend_Configure_0            INFO_BLOCK_SECTOR_8_BACKEND_CONFIGURE_0, *INFO_BLOCK_SECTOR_8_BACKEND_CONFIGURE_0_PTR;
struct info_block_Sector_8_Backend_Configure_0
{
    U8 Reserved[4];   // 4096,4,0x00,0x00,0x00,0xFF,0xFF
    U32 endg_tlc_d1_cache_lc;   // 4100,4,0x00000000,0x00,0x00,0xFF,0xFF,Numer of lca of D1 cache at TLC endurance group
    union
    {
        U8 all;
        struct
        {
            U8 use_endg_slc: 1;
            U8 use_endg_he_slc: 1;
            U8 use_endg_tlc_d1: 1;
            U8 use_endg_tlc_d2: 1;
            U8 d3_enale_dynamic_slc: 1;
            U8 d3_enable_open_block_raid: 1;
            U8 d3_enable_mirror_vb: 1;
            U8 rsv: 1;
        };
    } stream_config[5];   // 4104,5,0x0001020118,0x00,0x00,0xFF,0xFF,1 Byte per Stream, bit 0: USE_ENDG_SLC bit 1: USE_ENDG_HE_SLC bit 2: USE_ENDG_TLC_D1 bit 3: USE_ENDG_TLC_D2 bit 4: D3_ENALE_DYNAMIC_SLC bit 5: D3_ENABLE_OPEN_BLOCK_RAID bit 6: D3_ENABLE_MIRROR_VB bit 7: RSV
    U8 prog_rdy_polling_thres[5];   // 4109,5,0x2020202020,0x00,0x00,0xFF,0xFF,1 Byte per Stream, polling how many times to send monitor cmd
    U16 dynamic_slc_max_pe_cycle;   // 4114,2,0x03E8,0x00,0x00,0xFF,0xFF,MAX Erase cnt
    U32 dynamic_slc_vc_threshold;   // 4116,4,0xFFFFFFFF,0x00,0x00,0xFF,0xFF,8GB valid data
    U32 tlc_d3_slc_vc_threshold_bg;   // 4120,4,0x00800000,0x00,0x00,0xFF,0xFF,1.5GB valid data
    U8 d1_flush_mode;   // 4124,1,0x01,0x00,0x00,0xFF,0xFF,0 : NO_FLUSH 1 : SLC_CE 2 : SLC_DY_REFRESH 3 : SLC_WL 4 : SLC_WL_STABLE 5: SLC_PARITY 6: SLC_VB_END 7..255 : RSVD
    U8 d3_flush_mode;   // 4125,1,0x01,0x00,0x00,0xFF,0xFF,0 : NO_FLUSH 1 : TLC_CE 2 : TLC_DY_REFRESH 3 : TLC_WL 4 : TLC_WL_STABLE 5: TLC_PARITY 6: TLC_VB_END 7..255 : RSVD
    U8 prog_ready_threshold;   // 4126,1,0x80,0x00,0x00,0xFF,0xFF,write flow fill threshold
    U8 avail_spr_thres;   // 4127,1,0x05,0x00,0x00,0xFF,0xFF,when the percentage of later bad is more than avail_spr_thres, the controller should notify host by AER event.
    U8 reliability_threshold;   // 4128,1,0x64,0x00,0x00,0xFF,0xFF,when program fail count or erase fail count reaches reliability_threshold, the controller should notify host by AER event.
    U8 dlmc_commit_backup_en;   // 4129,1,0x01,0x00,0x00,0xFF,0xFF,dlmc_commit_backup_en, 1: enable , 0:disable
    U8 erase_on_demand;   // 4130,1,0x01,0x00,0x00,0xFF,0xFF,if erase on demand enable, ENDG TLC D2 vb will be erase only when host write is ready to prog.
    U8 Reserved_1;   // 4131,1,0x00,0x00,0x00,0xFF,0xFF,reserved
    U32 endg_slc_wl_chk_cnt_threshold;   // 4132,4,0x0000012C,0x00,0x00,0xFF,0xFF,Threshold of triggering checking if SLC block need to do wear leveling. (When pop SLC block n times and n is over than the threshold, check if need to do WL for SLC block)
    U32 d1_wl_chk_cnt_threshold;   // 4136,4,0x0000012C,0x00,0x00,0xFF,0xFF,Threshold of triggering checking if D1 block need to do wear leveling. (When pop D1 block n times and n is over than the threshold, check if need to do WL for D1 block)
    U32 d2_d3_wl_chk_cnt_threshold;   // 4140,4,0x00000064,0x00,0x00,0xFF,0xFF,Threshold of triggering checking if D2 & D3 block need to do wear leveling. (When pop D2 & D3 block n times and n is over than the threshold, check if need to do WL for D2 & D3 block)
    U32 endg_slc_dequeue_wl_trig_gap;   // 4144,4,0x000000C0,0x00,0x00,0xFF,0xFF,Threshold for selecting target VB with relatively high EC when it is doing SLC WL
    U32 d1_dequeue_wl_trig_gap;   // 4148,4,0x000000C0,0x00,0x00,0xFF,0xFF,Threshold for selecting target VB with relatively high EC when it is doing D1 WL
    U32 d2_d3_dequeue_wl_trig_gap;   // 4152,4,0x00000040,0x00,0x00,0xFF,0xFF,Threshold for selecting target VB with relatively high EC when it is doing D2 & D3 WL
    U32 endg_slc_max_min_gap;   // 4156,4,0x0000012C,0x00,0x00,0xFF,0xFF,For SLC WL Trigger Condition 1:MAX EC - MinEC > Gap Threshold
    U32 endg_slc_wl_trig_gap;   // 4160,4,0x00000080,0x00,0x00,0xFF,0xFF,For SLC WL Trigger Condition 2: EC of Selected VB - MinEC > Trigger Threshold
    U32 d1_max_min_gap;   // 4164,4,0x0000012C,0x00,0x00,0xFF,0xFF,For D1 WL Trigger Condition 1:MAX EC - MinEC > Gap Threshold
    U32 d1_wl_trig_gap;   // 4168,4,0x00000080,0x00,0x00,0xFF,0xFF,For D1 WL Trigger Condition 2: EC of Selected VB - MinEC > Trigger Threshold
    U32 d2_d3_max_min_gap;   // 4172,4,0x00000064,0x00,0x00,0xFF,0xFF,For D2 & D3 WL Trigger Condition 1:MAX EC - MinEC > Gap Threshold
    U32 d2_d3_wl_trig_gap;   // 4176,4,0x00000040,0x00,0x00,0xFF,0xFF,For D2 & D3 WL Trigger Condition 2: EC of Selected VB - MinEC > Trigger Threshold
    U32 extreme_temp_thres;   // 4180,4,0xFFFF0000,0x00,0x00,0xFF,0xFF,[15:0] low extreme temperature threshold [31:16] high extreme temperature threshold
    U8 hmb_mode;   // 4184,1,0x00,0x00,0x00,0xFF,0xFF,HMB mode 0 : HMB Clean 1 : HMB Dirty
    U8 revoke_thres;   // 4185,1,0x00,0x00,0x00,0xFF,0xFF,For setting revoke thres
    U8 erase_on_demand_wl_threshold;   // 4186,1,0x01,0x00,0x00,0xFF,0xFF,WL threshold for trigger new vb
    U8 erase_on_demand_damper_wl_threshold;   // 4187,1,0x02,0x00,0x00,0xFF,0xFF,WL threshold for trigger erase damper
    U8 Reserved_2[4];   // 4188,4,0x00,0x00,0x00,0xFF,0xFF
    U32 endg_he_slc_wl_chk_cnt_threshold;   // 4192,4,0x0000012C,0x00,0x00,0xFF,0xFF,Threshold of triggering checking if HE-SLC block need to do wear leveling. (When pop HE-SLC block n times and n is over than the threshold, check if need to do WL for HE-SLC block)
    U32 endg_he_slc_dequeue_wl_trig_gap;   // 4196,4,0x000000C0,0x00,0x00,0xFF,0xFF,Threshold for selecting target VB with relatively high EC when it is doing HE-SLC WL
    U32 endg_he_slc_max_min_gap;   // 4200,4,0x0000012C,0x00,0x00,0xFF,0xFF,For HE-SLC WL Trigger Condition 1:MAX EC - MinEC > Gap Threshold
    U32 endg_he_slc_wl_trig_gap;   // 4204,4,0x000000C0,0x00,0x00,0xFF,0xFF,For HE-SLC WL Trigger Condition 2: EC of Selected VB - MinEC > Trigger Threshold
    U8 adjust_vld_blk_mode;   // 4208,1,0x00,0x00,0x00,0xFF,0xFF,preformat adjust valid block mode 0 : ADJUST_VLD_BLK_MODE_NONE 1 : ADJUST_VLD_BLK_MODE_DATA_OP 2 : ADJUST_VLD_BLK_MODE_BAD_BLK_PER_PLN
    U16 specified_data_op;   // 4209,2,0x0000,0x00,0x00,0xFF,0xFF,for preformat adjust valid block mode data op
    U16 specified_bad_blk_per_pln;   // 4211,2,0x0000,0x00,0x00,0xFF,0xFF,for preformat adjust valid block mode bad blk per pln
    U8 max_folding_recc_grp_num;   // 4213,1,0x02,0x00,0x00,0xFF,0xFF,For PRDH folding. If recc grp num in prdh info exceed this value, trigger whole vb folding; Otherwise, trigger recc grp folding
    U32 he_slc_max_pecycle;   // 4214,4,0x00000000,0x00,0x00,0xFF,0xFF,number of he_slc endg max pe cycle
    U16 tlc_d3_free_vb_thres;   // 4218,2,0x0007,0x00,0x00,0xFF,0xFF,endg tlc d3 free vb gc threshold
    U16 tlc_d3_free_vb_thres_bg;   // 4220,2,0x000D,0x00,0x00,0xFF,0xFF,endg tlc d3 free vb gc threshold bg
    U8 Reserved_3[3];   // 4222,3,0x00,0x00,0x00,0xFF,0xFF
    U8 zero_data_enable;   // 4225,1,0x00,0x00,0x00,0xFF,0xFF,switch zero data
    U8 Reserved_4[16];   // 4226,16,0x00,0x00,0x00,0xFF,0xFF
    U8 read_verify_en;   // 4242,1,0x00,0x00,0x00,0xFF,0xFF,0 : disable 1 : enable
    U16 slc_free_vb_thres;   // 4243,2,0x0000,0x00,0x00,0xFF,0xFF,endg slc free vb gc threshold
    U16 slc_free_vb_thres_bg;   // 4245,2,0x0000,0x00,0x00,0xFF,0xFF,endg slc free vb gc threshold bg
    U16 he_slc_free_vb_thres;   // 4247,2,0x0000,0x00,0x00,0xFF,0xFF,endg he slc free vb gc threshold
    U16 he_slc_free_vb_thres_bg;   // 4249,2,0x0000,0x00,0x00,0xFF,0xFF,endg he slc free vb gc threshold bg
    U16 tlc_d1_free_vb_thres;   // 4251,2,0x0000,0x00,0x00,0xFF,0xFF,endg tlc d1 free vb gc threshold
    U16 tlc_d1_free_vb_thres_bg;   // 4253,2,0x0000,0x00,0x00,0xFF,0xFF,endg tlc d1 free vb gc threshold bg
    U16 tlc_d3_slc_free_vb_thres;   // 4255,2,0x0000,0x00,0x00,0xFF,0xFF,endg tlc d3 slc free vb gc threshold
    U16 tlc_d3_slc_free_vb_thres_bg;   // 4257,2,0xFFFE,0x00,0x00,0xFF,0xFF,endg tlc d3 slc free vb gc threshold bg
    U16 drv_log_free_vb_thres;   // 4259,2,0xFFFE,0x00,0x00,0xFF,0xFF,drive log vb gc threshold
    U16 drv_log_free_vb_thres_bg;   // 4261,2,0xFFFE,0x00,0x00,0xFF,0xFF,drive log vb gc threshold bg
    U16 tlc_d3_slc_vb_thres;   // 4263,2,0x00FA,0x00,0x00,0xFF,0xFF,endg tlc d3 slc vb thres
    U8 Reserved_5;   // 4265,1,0x00,0x00,0x00,0xFF,0xFF
    U32 sec_ers_maximum_trim_lca_cnt;   // 4266,4,0x00040000,0x00,0x00,0xFF,0xFF,maximum number of lca sec ers send to trim task
    U32 save_tbl_trim_lc_thres;   // 4270,4,0x05376E70,0x00,0x00,0xFF,0xFF,improve rebuild trim journal timeout, save l2p after trim a range of lc
    U16 pec_for_nxs;   // 4274,2,0x0000,0x00,0x00,0xFF,0xFF,pec for nxs verfication used, normal fw not used
    U8 nxs_mode;   // 4276,1,0x00,0x00,0x00,0xFF,0xFF,nxs_mode 0 : normal fw 1 : ncs_mode 2 : nrc_mode 3 : nps_mode 4 : nrs_mode 5: turbo_rain_ncs_mode
    U8 flush_trim_journal_en;   // 4277,1,0x01,0x00,0x00,0xFF,0xFF,0 : disable 1 : enable
    U32 table_ec_wp_thres;   // 4278,4,0x0000E678,0x00,0x00,0xFF,0xFF,table vb ec threshold to trigger write protect
    U16 idle_gc_idle_time;   // 4282,2,0x09C4,0x00,0x00,0xFF,0xFF,the idle time for idle gc timer event (unit: ms)
    U8 vb_close_save_l2p_thres;   // 4284,1,0x03,0x00,0x00,0xFF,0xFF,the vb threshold for task l2p core monitor dsa to trigger save l2p
    U8 gc_stage1_vb_save_l2p_thres;   // 4285,1,0x06,0x00,0x00,0xFF,0xFF,improve rebuild data gc timeout, save l2p after a certain amount of gc stage1 vb created
    U8 preread_en;   // 4286,1,0x01,0x00,0x00,0xFF,0xFF,0 : disable 1 : enable
    U8 Reserved_6;   // 4287,1,0x00,0x00,0x00,0xFF,0xFF
    U32 shutdown_timeout_ms;   // 4288,4,0x00001388,0x00,0x00,0xFF,0xFF,shutdown timeout duration in ms
    U8 gc_chk_run_out_of_vb;   // 4292,1,0x01,0x00,0x00,0xFF,0xFF,0 : disable 1 : enable
    U8 read_cache_disable;   // 4293,1,0x00,0x00,0xFF,0xFF,0xFF,1 : disable 0 : enable
    U32 idle_gc_dslc_idle_time;   // 4294,4,0x00002AF8,0x00,0x00,0xFF,0xFF,the idle time for dslc idle gc timer event (unit: ms)
    U8 prefill_percentage;   // 4298,1,0x00,0x30,0x00,0xFF,0xFF,prefill idle gc will be triggered when the disk is filled to this percentage
    U8 hd_detect_thres;   // 4299,1,0x02,0x00,0x00,0xFF,0xFF,0 : disable hd detect
    U16 hd_detect_slc_cache_vb_num;   // 4300,2,0x00C3,0x00,0x00,0xFF,0xFF,the dslc cache vb num for hd tune mode in 512GB device (unit: vb), 1T/2T will be 2/3 this value.
    U8 idle_gc_small_vc_vb_thres_512gb;   // 4302,1,0x00,0x50,0xFF,0xFF,0xFF,the vb threshold to trigger idle gc for small vc with 512GB disk
    U8 idle_gc_small_vc_vb_thres_1tb;   // 4303,1,0x00,0x50,0xFF,0xFF,0xFF,the vb threshold to trigger idle gc for small vc with 1024GB disk
    U8 idle_gc_small_vc_vb_thres_2tb;   // 4304,1,0x00,0x28,0xFF,0xFF,0xFF,the vb threshold to trigger idle gc for small vc with 2048GB disk
    U8 idle_gc_small_vc_vb_thres_4tb;   // 4305,1,0x00,0x28,0xFF,0xFF,0xFF,the vb threshold to trigger idle gc for small vc with 4096GB disk
    U8 idle_gc_tlc_vb_small_vc_thres;   // 4306,1,0x00,0x10,0xFF,0xFF,0xFF,The ratio threshold of small vc in tlc vb
    U8 idle_gc_tlc_vb_ratio_thres;   // 4307,1,0x00,0x46,0xFF,0xFF,0xFF,The ratio of tlc to slc triggers idle gc
    U8 idle_gc_tlc_small_vc_vb_ratio_thres;   // 4308,1,0x00,0x32,0xFF,0xFF,0xFF,The ratio of small vc tlc vb triggers idle gc
    U32 pcmark_used_vc_size;   // 4309,4,0x00,0x00F80000,0xFF,0xFF,0xFF,The slc cache size that needs to be reserved for testing pcmark
    U32 pcmark_used_vc_size_for_512gb;   // 4313,4,0x00,0x00440000,0xFF,0xFF,0xFF,The slc cache size that needs to be reserved for testing pcmark for 512gb
    U16 gc_en_delay_time;   // 4317,2,0x0000,0x0064,0xFF,0xFF,0xFF,gc enable delay time(ms)
    U8 disable_lpm_force_close;   // 4319,1,0x00,0x00,0xFF,0xFF,0xFF,1 : disable 0 : enable
    U16 maximum_write_perf_mb;   // 4320,2,0x00,0x00,0x00,0xFF,0x00,device maximum HOST write performance (unit : MB)
    U16 maximum_read_perf_mb;   // 4322,2,0x00,0x00,0x00,0xFF,0x00,device maximum HOST read performance (unit : MB)
    U32 save_tbl_trim_node_count_thres;   // 4324,4,0x00000000,0x000001F4,0xFF,0xFF,0xFF,improve rebuild trim journal timeout, save l2p after handling several trim nodes
    U8 cop0_polling_delay;   // 4328,1,0x00,0x00,0xFF,0xFF,0xFF,control 2T lenovo power peak
    U32 be_init_wait_c0_delay_time_ms;   // 4329,4,0x00,0x00,0xFF,0xFF,0xFF,the time delay be init after c1 rebuild done
    U16 gc_delay_time_ms_512gb;   // 4333,2,0x00,0x08,0xFF,0xFF,0xFF,gc copy delay for seq dslc gc to smooth performance
    U16 gc_delay_time_ms_1tb;   // 4335,2,0x00,0x0d,0xFF,0xFF,0xFF,gc copy delay for seq dslc gc to smooth performance
    U16 gc_delay_time_ms_2tb;   // 4337,2,0x00,0x17,0xFF,0xFF,0xFF,gc copy delay for seq dslc gc to smooth performance
    U32 idle_gc_period;   // 4339,4,0x00,0x00,0xFF,0xFF,0xFF,period in ms to trigger gc check for non dslc idle gc
    U32 idle_gc_dslc_period;   // 4343,4,0x00,0x00,0xFF,0xFF,0xFF,period in ms to trigger gc check for only dslc idle gc
    U16 gc_delay_time_ms_4tb;   // 4347,2,0x00,0x00,0xFF,0xFF,0xFF,gc copy delay for seq dslc gc to smooth performance
    U8 disable_detect_prefill;   // 4349,1,0x00,0x00,0xFF,0xFF,0xFF,Detect prefill pattern mechanism
    U8 prefill_vc_ratio_thres;   // 4350,1,0x00,0x14,0xFF,0xFF,0xFF,The vc ratio threshold to trigger direct TLC
    U16 flush_dslc_damper_perf_512gb;   // 4351,2,0x00,0x00,0xFF,0xFF,0xFF,fg gc flush dslc perf control 512GB
    U16 flush_dslc_damper_perf_1tb;   // 4353,2,0x00,0x00,0xFF,0xFF,0xFF,fg gc flush dslc perf control 1TB
    U16 flush_dslc_damper_perf_2tb;   // 4355,2,0x00,0x00,0xFF,0xFF,0xFF,fg gc flush dslc perf control 2TB
    U16 flush_dslc_gc_delay_ms_512gb;   // 4357,2,0x00,0x00,0xFF,0xFF,0xFF,fg gc flush dslc perf control gc delay 512GB
    U16 flush_dslc_gc_delay_ms_1tb;   // 4359,2,0x00,0x00,0xFF,0xFF,0xFF,fg gc flush dslc perf control gc delay 1TB
    U16 flush_dslc_gc_delay_ms_2tb;   // 4361,2,0x00,0x00,0xFF,0xFF,0xFF,fg gc flush dslc perf control gc delay 2TB
    U8 enable_flush_dslc;   // 4363,1,0x00,0x00,0xFF,0xFF,0xFF,fg gc flush dslc mechanism (0 : disable, 1 : enable)
    U8 enable_gc_delay;   // 4364,1,0x00,0x00,0xFF,0xFF,0xFF,gc delay mechanism (0 : disable, 1 : enable)
    U8 ps_damper_en;   
    U32 wr_delay_timer_ps0;   
    U32 rd_delay_timer_ps0;   
    U32 wr_delay_timer_ps1;   
    U32 rd_delay_timer_ps1;   
    U32 wr_delay_timer_ps2;   
    U32 rd_delay_timer_ps2;   
    U8 Reserved_7[218];   // 4365,243,0x00,0x00,0x00,0xFF,0xFF
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_8_BACKEND_CONFIGURE_0) % 512 == 0U, INFO_BLOCK_SECTOR_8_BACKEND_CONFIGURE_0_wrong_size);
typedef struct info_block_Sector_9_Backend_Configure_1            INFO_BLOCK_SECTOR_9_BACKEND_CONFIGURE_1, *INFO_BLOCK_SECTOR_9_BACKEND_CONFIGURE_1_PTR;
struct info_block_Sector_9_Backend_Configure_1
{
    U8 power_on_load_pte;   // 4608,1,0x00,0x00,0x00,0xFF,0xFF,Power on load pte
    U8 max_percent_used_value;   // 4609,1,0x00,0x00,0x00,0xFF,0xFF,Get log page max percent used value
    U8 Reserved[14];   // 4610,14,0x00,0x00,0x00,0xFF,0xFF
    union
    {
        U8 all;
        struct
        {
            U8 slc_wl: 1;
            U8 slc_wl_stable: 1;
            U8 slc_ce: 1;
            U8 slc_parity: 1;
            U8 slc_vb_end: 1;
            U8 rsvd: 3;
        };
    } setting0;   // 4624,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : SLC_WL Bit 1 : SLC_WL stable Bit 2 : SLC_CE Bit 3 : SLC_PARITY Bit 4 : SLC_VB END Bit 5..7 : RSVD
    union
    {
        U8 all;
        struct
        {
            U8 tlc_wl: 1;
            U8 tlc_wl_stable: 1;
            U8 tlc_ce: 1;
            U8 tlc_parity: 1;
            U8 tlc_vb_end: 1;
            U8 rsvd: 3;
        };
    } setting1;   // 4625,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : TLC_WL Bit 1 : TLC_WL stable Bit 2 : TLC_CE Bit 3 : TLC_PARITY Bit 4 : TLC_VB END Bit 5..7 : RSVD
    union
    {
        U8 all;
        struct
        {
            U8 rsv: 8;
        };
    } setting2;   // 4626,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..7 : RSV
    union
    {
        U8 all;
        struct
        {
            U8 rsv: 8;
        };
    } setting3;   // 4627,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..7 : RSV
    union
    {
        U8 all;
        struct
        {
            U8 rsv: 8;
        };
    } setting4;   // 4628,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..7 : RSV
    union
    {
        U8 all;
        struct
        {
            U8 rsv: 8;
        };
    } setting5;   // 4629,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0..7 : RSV
    U8 Reserved_1[169];   // 4630,169,0x00,0x00,0x00,0xFF,0xFF
    U8 disable_cache_read_for_power_saving;   // 4799,1,0x00,0x00,0x00,0xFF,0xFF,disable cache read for over 1TB
    U32 bgms_expire_time;   // 4800,4,0x00093A80,0x00,0x00,0xFF,0xFF,Whole disc should be read done in bgms_expire_time.
    U32 bgms_time_interval;   // 4804,4,0x00,0x00,0x00,0xFF,0xFF,How many nodes should be read in bgms_time_interval.
    U16 bgms_start_pe_cnt;   // 4808,2,0x03E8,0x00,0x00,0xFF,0xFF,bgms should start after how many pe_cnt .
    U16 host_write_speed_limit;   // 4810,2,0x00,0x00,0x00,0xFF,0xFF,host write speed limit
    U8 bgms_mode;   // 4812,1,0x00,0x00,0x00,0xFF,0xFF,bgms_mode
    U8 Reserved_2[7];   // 4813,7,0x00,0x00,0x00,0xFF,0xFF
    U16 idle_bkops_time;   // 4820,2,0x00,0x00,0x00,0xFF,0xFF,Timer for idle Background Operations .
    U8 Reserved_3;   // 4822,1,0x00,0x00,0x00,0xFF,0xFF
    U32 vb_list_save_period;   // 4823,4,0x00,0x00,0x00,0xFF,0xFF,save vb list period
    U8 en_static_d1;   // 4827,1,0x00,0x00,0x00,0xFF,0xFF,enable static d1
    U16 read_cnt_normal_timer;   // 4828,2,0x00,0x00,0x00,0xFF,0xFF,readcnt normal timer threshold
    U16 read_cnt_active_timer;   // 4830,2,0x001E,0x00,0x00,0xFF,0xFF,readcnt active timer threshold
    U32 read_cnt_seq_scan_max_read_page_cnt_in_period;   
    U8 Reserved_4[156];   // 4832,160,0x00,0x00,0x00,0xFF,0xFF           
    U16 d1_bg_gc_threshold;   // 4992,2,0x000a,0x00,0x00,0xFF,0xFF,D1 background GC threshold
    U16 d3_bg_gc_threshold;   // 4994,2,0x0014,0x00,0x00,0xFF,0xFF,D3 background GC threshold
    U16 d1_gc_threshold;   // 4996,2,0x0003,0x00,0x00,0xFF,0xFF,D1 GC threshold
    U16 d3_gc_threshold;   // 4998,2,0x000a,0x00,0x00,0xFF,0xFF,D3 GC threshold
    U16 d1_build_gc_src_vc_threshold; // 5000,2,0x0003,0x00,0x00,0xFF,0xFF,D1 build GC source VC threshold 
    U16 d3_build_gc_src_vc_threshold; // 5002,2,0x0003,0x00,0x00,0xFF,0xFF,D3 build GC source VC threshold 
    U16 d1_build_gc_src_vb_threshold; // 5004,2,0x0003,0x00,0x00,0xFF,0xFF,D1 build GC source VB threshold 
    U16 d3_build_gc_src_vb_threshold; // 5006,2,0x0003,0x00,0x00,0xFF,0xFF,D3 build GC source VB threshold
    U16 save_pmd_dirty_pte_cnt_threshold;   // 5008,2,0x00,0x00,0x00,0xFF,0xFF,Save PMD dirty count threshold
    U16 save_pmd_dirty_vb_threshold;  // 5010,2,0x000a,0x0000,0x0000,0xFF,0xFF,Save PMD dirty VB threshold
    U16 free_vb_percentage_to_non_slc;   // 5012,2,0x0004,0x00,0x00,0xFF,0xFF,non SLC Vb count threshold
    U8 dynamic_slc_mode;   // 5014,1,0x00,0x00,0x00,0xFF,0xFF,0: default
    U32 dynamic_slc_vcnt_threshold;  // 5015,4,0x00000000,0x00,0x00,0xFF,0xFF,8GB valid data
    U32 dynamic_slc_bg_vcnt_threshold;  // 5019,4,0x00,0x00,0x00,0xFF,0xFF,1.5GB valid data
    U16 dynamic_slc_max_pe_count;   // 5023,2,0x03E8,0x00,0x00,0xFF,0xFF,MAX Erase cnt
    U8 d1_gc_vc_weight;   // 5025,1,0x01,0x00,0x00,0xFF,0xFF,D1 VC weighting during building GC source
    U8 d1_ec_weight;   // 5026,1,0x32,0x00,0x00,0xFF,0xFF,D1 EC weighting during building GC source
    U8 d3_gc_vc_weight;   // 5027,1,0x01,0x00,0x00,0xFF,0xFF,D3 VC weighting during building GC source
    U8 d3_ec_weight;   // 5028,1,0x64,0x00,0x00,0xFF,0xFF,D3 EC weighting during building GC source
    U8 debug_pfail;   // 5029,1,0x00,0x00,0x00,0xFF,0xFF,Switch pfail debug mode
    union
    {
        U8 all;
        struct
        {
            U8 pfail_en: 1;
            U8 allow_power_good_save_none: 1;
        };
    } pfail_config;   // 5030,1,0x00,0x00,0x00,0xFF,0xFF,bit 0: pfail_en bit 1: allow_power_good_save_none
    U8 nuse_en;  // 5031,1,0x00,0x00,0x00,0xFF,0xFF,NUSE enable
    U8 Reserved_5[9];   // 5032,9,0x00,0x00,0x00,0xFF,0xFF       
    U8 disable_dynamic_slc_vc_inc_limit;   // 5041,1,0x00,0x00,0x00,0xFF,0xFF,Enable dynamic_slc_vc_increase_limit = (U32)(disk_cacpity_lc / 9)
    U8 disable_dynamic_slc_vc_over_limit;   // 5042,1,0x00,0x00,0x00,0xFF,0xFF,Enable dynamic_slc_disable_disk_vc_limit = (U32)((disk_cacpity_lc * 19) / 20);
    U8 enable_dynamic_slc_high_disk_vc;   // 5043,1,0x01,0x00,0x00,0xFF,0xFF,Enable dynamic slc even when disk vc > disk vc limit
    U16 dyslc_keep_last_slc_numerator;   // 5044,2,0x00,0x00,0x00,0xFF,0xFF,Dynamic slc keep newest slc size numerator
    U16 dyslc_keep_last_slc_denominator;   // 5046,2,0x00,0x00,0x00,0xFF,0xFF,Dynamic slc keep newest slc size denominator
    U32 seq_w_vc_to_disable_bg_gc;   // 5048,4,0x00,0x00,0x00,0xFF,0xFF,Disable bg gc when seq w slc vc less than this threshold
    U8 Reserved_6[68];   // 5052,68,0x00,0x00,0x00,0xFF,0xFF
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_9_BACKEND_CONFIGURE_1) % 512 == 0U, INFO_BLOCK_SECTOR_9_BACKEND_CONFIGURE_1_wrong_size);
typedef struct info_block_Sector_10_Reserve            INFO_BLOCK_SECTOR_10_RESERVE, *INFO_BLOCK_SECTOR_10_RESERVE_PTR;
struct info_block_Sector_10_Reserve
{
    union
    {
        U8 all;
        struct
        {
            U8 enable_used_gpio: 1;
            U8 enable_gpio3_trigger_mode0_low_to_high_1high_to_low: 1;
            U8 enable_gpio4_trigger_mode0_low_to_high_1high_to_low: 1;
            U8 rsv: 4;
            U8 enable_abort_write_after_write_protect_disable_using_dummy_write: 1;
        };
    } wp_select;   // 5120,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : Enable Used GPIO Bit 1 : Enable GPIO3 trigger mode(0: low to high, 1:high to low) Bit 2 : Enable GPIO4 trigger mode(0: low to high, 1:high to low) Bit 3..6 : RSV Bit 7 : Enable Abort Write after Write Protect (disable using dummy write)
    union
    {
        U8 all;
        struct
        {
            U8 enable_load_l2p_table: 1;
            U8 disable_cache_program: 1;
            U8 enable_security_erase_by_gpio: 1;
            U8 enable_idle_fill_dummy: 1;
            U8 enable_write_dummy: 1;
            U8 enable_dynamic_fast_read_and_cache_read: 1;
            U8 enable_random_4k_read: 1;
            U8 rsv: 1;
        };
    } setting0;   // 5121,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : Enable Load L2P Table Bit 1 : Disable Cache Program Bit 2 : Enable Security Erase by GPIO Bit 3 : Enable Idle Fill Dummy Bit 4 : Enable Write Dummy Bit 5 : Enable Dynamic Fast read and Cache Read Bit 6 : Enable Random 4k read Bit 7 : RSV
    U8 Reserved[2];   // 5122,2,0x0BB8,0x00,0x00,0xFF,0xFF,Max Program/Erase Cycle
    U8 geofence_group;   // 5124,1,0x00,0x00,0x00,0xFF,0xFF,choose GEOFENCE GROUP
    U16 adjust_valid_blk_value;   // 5125,2,0x00,0x00,0x00,0xFF,0xFF,if adjust_valid_blk_mode == 0, no effect if adjust_valid_blk_mode == 1, specified data op for preformat if adjust_valid_blk_mode == 2, specified bad block per plane for preformat
    U8 damper_limit_mode;   // 5127,1,0x00,0x00,0x00,0xFF,0xFF,0: none 1: limited IOPS if TT enabled (1024 IOPS or Extreme_Performance_High, depend on FW version)
    U32 damper_limit_random_performance;   // 5128,4,0x00,0x00,0x00,0xFF,0xFF,limit random preformance (unit: iops for 4K write)
    U8 enable_damper_limit_random;   // 5132,1,0x00,0x00,0x00,0xFF,0xFF,limit random enable
    U16 extreme_read_err_size_thres;   // 5133,2,0x00,0x00,0x00,0xFF,0xFF,read error size to be judged as extreme case
    U16 extreme_performance_high;   // 5135,2,0x00,0x00,0x00,0xFF,0xFF,high-level IOPS in extreme case
    U16 extreme_performance_mid;   // 5137,2,0x00,0x00,0x00,0xFF,0xFF,mid-level IOPS in extreme case
    U16 extreme_performance_low;   // 5139,2,0x00,0x00,0x00,0xFF,0xFF,low-level IOPS in extreme case
    U16 ps_performance_base;   // 5141,2,0x00,0x00,0x00,0xFF,0xFF,IOPS base if PS state != PS0
    U16 wp_performance;   // 5143,2,0x00,0x00,0x00,0xFF,0xFF,IOPS in WP mode
    U16 gc_min_performance_base;   // 5145,2,0x00,0x00,0x00,0xFF,0xFF,min IOPS base when damper calculate delay by data GC efficiency
    U8 enable_full_speed_error_refresh;   // 5147,1,0x00,0x00,0x00,0xFF,0xFF,if error refresh happened, do full speed GC
    U8 set_read_cnt_threshold_by_info_blk;   // 5148,1,0x00,0x00,0x00,0xFF,0xFF,set read count threshold by info block
    U8 disable_skip_read_cnt_scan_even_case;   // 5149,1,0x00,0x00,0x00,0xFF,0xFF,disable skip read count scan even case
    U8 disable_force_refresh;   // 5150,1,0x00,0x00,0x00,0xFF,0xFF,disable force refresh
    U32 min_error_refresh_qos_performance;   // 5151,4,0x00,0x00,0x00,0xFF,0xFF,min QOS performance when error refresh happened (unit: how many GC nodes per 0.5 seconds)
    U8 read_cnt_th_para[128];   // 5155,128,0x00,0x00,0x00,0xFF,0xFF,read count threshold parameter
    U8 Reserved_1[4];   // 5283,4,0x0000EA60,0x00,0x00,0xFF,0xFF,D1 Max Program/Erase Cycle
    U8 idle_slc_erase_en;   // 5287,1,0x01,0x00,0x00,0xFF,0xFF,enable idle slc erase feature
    U8 limit_data_gc_rtv_sh_freq_en;   // 5288,1,0x01,0x00,0x00,0xFF,0xFF
    U8 limit_data_gc_prog_data_freq_en;   // 5289,1,0x01,0x00,0x00,0xFF,0xFF
    U8 limit_insert_gcsa_freq_en;   // 5290,1,0x00,0x00,0x00,0xFF,0xFF
    U8 ignore_wl_gc_efficiency;   // 5291,1,0x01,0x00,0x00,0xFF,0xFF
    U8 Reserved_2[340];   // 5292,340,0x00,0x00,0x00,0xFF,0xFF
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_10_RESERVE) % 512 == 0U, INFO_BLOCK_SECTOR_10_RESERVE_wrong_size);
typedef struct info_block_Sector_11_SYS            INFO_BLOCK_SECTOR_11_SYS, *INFO_BLOCK_SECTOR_11_SYS_PTR;
struct info_block_Sector_11_SYS
{
    U8 IPB_apst_lpm1_0_entime;   // 5632,1,0x00,0x00,0x00,0xFF,0xFF,IO idle timer threshold
    U8 Reserved[7];   // 5633,7,0x00,0x00,0x00,0xFF,0xFF
    U8 ipw_led_flicker_light_duty_ms[2];   // 5640,2,0x00,0x00,0x00,0xFF,0xFF
    U8 ipw_led_flicker_dark_duty_ms[2];   // 5642,2,0x00,0x00,0x00,0xFF,0xFF
    U8 IPB_LED_Flicker_Enable;   // 5644,1,0x00,0x00,0x00,0xFF,0xFF,Enable LED flicker when R/W (only support NVME)
    U8 Reserved_1[3];   // 5645,3,0x00,0x00,0x00,0xFF,0xFF
    union
    {
        U8 all;
        struct
        {
            U8 enable_smbus_master: 1;
            U8 enable_smbus_slave: 1;
            U8 address_type_selection_for_basic_management_command: 3;
            U8 address_type_selection_for_mctp: 3;
        };
    } smbus;   // 5648,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : enable smbus master Bit 1 : enable smbus slave Bit 2 ~ 4 : Address type selection for Basic management command Bit 5 ~ 7: Address type selection for MCTP
    union
    {
        U8 all;
        struct
        {
            U8 force_disable_ai: 1;
            U8 rsv: 7;
        };
    } ai_config;   // 5649,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : force disable AI Bit 1 ~ 7 : rsv
    U16 i3c_extend_normal_run_time_in_ms;
    U8 oob_enable_select;
    U8 Reserved_2[491];   // 5650,494,0x00,0x00,0x00,0xFF,0xFF
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_11_SYS) % 512 == 0U, INFO_BLOCK_SECTOR_11_SYS_wrong_size);
typedef struct info_block_Sector_12_SEC            INFO_BLOCK_SECTOR_12_SEC, *INFO_BLOCK_SECTOR_12_SEC_PTR;
struct info_block_Sector_12_SEC
{
    U8 ata_sec_erase_time;   // 6144,1,0x00,0x00,0x00,0xFF,0xFF,ata security erase time
    U8 ata_sec_enhan_erase_time;   // 6145,1,0x00,0x00,0x00,0xFF,0xFF,ata security enhance erase time
    ATA_SEC_FEAT_STRUCT ata_sec_feat;   // 6146,1,0x00,0x00,0x00,0xFF,0xFF,bit 0..3 : pwd_attempt_limit bit 4 : enhan_erase_sup bit 5 : ata_sec_sup bit 6..7 : RSV1
    U16 key_num;   // 6147,2,0x00,0x00,0x00,0xFF,0xFF,Number of AES Key
    U16 sid_try_limit;   // 6149,2,0x00,0x00,0x00,0xFF,0xFF,SID try limit count
    U16 psid_try_limit;   // 6151,2,0x00,0x00,0x00,0xFF,0xFF,PSID try limit count
    U16 adminsp_admin_try_limit;   // 6153,2,0x00,0x00,0x00,0xFF,0xFF,AdminSP Admin try limit count
    U16 lockingsp_admin_try_limit;   // 6155,2,0x00,0x00,0x00,0xFF,0xFF,LockingSP Admin try limit count
    U16 lockingsp_user_try_limit;   // 6157,2,0x00,0x00,0x00,0xFF,0xFF,LockingSP User try limit count
    union
    {
        U8 all;
        struct
        {
            U8 sup_bg_format: 1;
            U8 rsv: 7;
        };
    } block_erase_config;   // 6159,1,0x00,0x00,0x00,0xFF,0xFF,Bit 0 : sup_bg_format Bit 1..7 : RSV
    U8 sys_info_encryption_enabled;   // 6160,1,0x01,0x00,0x00,0xFF,0xFF
    U8 rd_dump_encryption_enabled;   // 6161,1,0x01,0x00,0x00,0xFF,0xFF
    U8 fw_encryption_enabled;   // 6162,1,0x01,0x00,0x00,0xFF,0xFF
    U8 rd_dump_key[64];   // 6163,493,0x00,0x00,0x00,0xFF,0xFF
    U8 reserved[429];
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_12_SEC) % 512 == 0U, INFO_BLOCK_SECTOR_12_SEC_wrong_size);
typedef struct info_block_Sector_13_Reserve            INFO_BLOCK_SECTOR_13_RESERVE, *INFO_BLOCK_SECTOR_13_RESERVE_PTR;
struct info_block_Sector_13_Reserve
{
    U8 Reserved[512];   // 6656,512,0x00,0x00,0x00,0xFF,0xFF
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_13_RESERVE) % 512 == 0U, INFO_BLOCK_SECTOR_13_RESERVE_wrong_size);
typedef struct info_block_Sector_14_Reserve            INFO_BLOCK_SECTOR_14_RESERVE, *INFO_BLOCK_SECTOR_14_RESERVE_PTR;
struct info_block_Sector_14_Reserve
{
    U8 Reserved[512];   // 7168,512,0x00,0x00,0x00,0xFF,0xFF
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_14_RESERVE) % 512 == 0U, INFO_BLOCK_SECTOR_14_RESERVE_wrong_size);
typedef struct info_block_Sector_15_Reserve            INFO_BLOCK_SECTOR_15_RESERVE, *INFO_BLOCK_SECTOR_15_RESERVE_PTR;
struct info_block_Sector_15_Reserve
{
    U8 pcm_lbasize[8];   // 7680,8,0x00,0x00,0x00,0xFF,0xFF,pcm lbasize
    U8 endg_slc_user_lba[8];   // 7688,8,0x0000000000000000,0x00,0x00,0xFF,0xFF,Numer of lba of SLC endurance group
    U8 endg_he_slc_user_lba[8];   // 7696,8,0x0000000000000000,0x00,0x00,0xFF,0xFF,Numer of lba of HE-SLC endurance group
    U8 pcm_erase_cnt_thres[4];   // 7704,4,0x00,0x00,0x00,0xFF,0xFF,pcm auto lock erase count threshold
    U8 pcm_unlock;   // 7708,1,0x00,0x00,0x00,0xFF,0xFF,pcm unlock status
    U8 density_mode;   // 7709,1,0x00,0x00,0x00,0xFF,0xFF,density mode (non-Binary=1, Binary=0)
    U8 Reserved[482];   // 7710,482,0x00,0x00,0x00,0xFF,0xFF
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_15_RESERVE) % 512 == 0U, INFO_BLOCK_SECTOR_15_RESERVE_wrong_size);
typedef struct INFO_BLOCK_VENDOR_LOG_ID            INFO_BLOCK_VENDOR_LOG_ID, *INFO_BLOCK_VENDOR_LOG_ID_PTR;
struct INFO_BLOCK_VENDOR_LOG_ID
{
    U16 vendor_logid[NVME_MAX_LOG_ID_NUM];   // 8192,200,0x00,0x00,0x00,0xFF,0xFF,i = 0 ~ 99
    U8 Reserved[312];   // 8392,312,0x00,0x00,0x00,0xFF,0xFF
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_VENDOR_LOG_ID) % 512 == 0U, INFO_BLOCK_VENDOR_LOG_ID_wrong_size);
typedef struct INFO_BLOCK_NVME_CONFIG2            INFO_BLOCK_NVME_CONFIG2, *INFO_BLOCK_NVME_CONFIG2_PTR;
struct INFO_BLOCK_NVME_CONFIG2
{
    U8 AVAIL_SPR_THRES_ENDGID_1;   // 13824,1,0x05,0x00,0x00,0xFF,0xFF,Available Spare Threshold of Endurance Group[1]
    U8 AVAIL_SPR_THRES_ENDGID_2;   // 13825,1,0x00,0x00,0x00,0xFF,0xFF,Available Spare Threshold of Endurance Group[2]
    U8 AVAIL_SPR_THRES_ENDGID_3;   // 13826,1,0x00,0x00,0x00,0xFF,0xFF,Available Spare Threshold of Endurance Group[3]
    U8 AVAIL_SPR_THRES_ENDGID_4;   // 13827,1,0x00,0x00,0x00,0xFF,0xFF,Available Spare Threshold of Endurance Group[4]
    U8 AVAIL_SPR_THRES_ENDGID_5;   // 13828,1,0x00,0x00,0x00,0xFF,0xFF,Available Spare Threshold of Endurance Group[5]
    U8 AVAIL_SPR_THRES_ENDGID_6;   // 13829,1,0x00,0x00,0x00,0xFF,0xFF,Available Spare Threshold of Endurance Group[6]
    U8 AVAIL_SPR_THRES_ENDGID_7;   // 13830,1,0x00,0x00,0x00,0xFF,0xFF,Available Spare Threshold of Endurance Group[7]
    U8 AVAIL_SPR_THRES_ENDGID_8;   // 13831,1,0x00,0x00,0x00,0xFF,0xFF,Available Spare Threshold of Endurance Group[8]
    U8 AVAIL_SPR_THRES_ENDGID_9;   // 13832,1,0x00,0x00,0x00,0xFF,0xFF,Available Spare Threshold of Endurance Group[9]
    U8 AVAIL_SPR_THRES_ENDGID_10;   // 13833,1,0x00,0x00,0x00,0xFF,0xFF,Available Spare Threshold of Endurance Group[10]
    U8 AVAIL_SPR_THRES_ENDGID_11;   // 13834,1,0x00,0x00,0x00,0xFF,0xFF,Available Spare Threshold of Endurance Group[11]
    U8 AVAIL_SPR_THRES_ENDGID_12;   // 13835,1,0x00,0x00,0x00,0xFF,0xFF,Available Spare Threshold of Endurance Group[12]
    U8 AVAIL_SPR_THRES_ENDGID_13;   // 13836,1,0x00,0x00,0x00,0xFF,0xFF,Available Spare Threshold of Endurance Group[13]
    U8 AVAIL_SPR_THRES_ENDGID_14;   // 13837,1,0x00,0x00,0x00,0xFF,0xFF,Available Spare Threshold of Endurance Group[14]
    U8 AVAIL_SPR_THRES_ENDGID_15;   // 13838,1,0x00,0x00,0x00,0xFF,0xFF,Available Spare Threshold of Endurance Group[15]
    U8 AVAIL_SPR_THRES_ENDGID_16;   // 13839,1,0x00,0x00,0x00,0xFF,0xFF,Available Spare Threshold of Endurance Group[16]
    U8 NUM_NVMSET_ENDGID_1;   // 13840,1,0x00,0x00,0x00,0xFF,0xFF,Numbers of NVMSET in ENDGID[1]
    U8 NUM_NVMSET_ENDGID_2;   // 13841,1,0x00,0x00,0x00,0xFF,0xFF,Numbers of NVMSET in ENDGID[2]
    U8 NUM_NVMSET_ENDGID_3;   // 13842,1,0x00,0x00,0x00,0xFF,0xFF,Numbers of NVMSET in ENDGID[3]
    U8 NUM_NVMSET_ENDGID_4;   // 13843,1,0x00,0x00,0x00,0xFF,0xFF,Numbers of NVMSET in ENDGID[4]
    U8 NUM_NVMSET_ENDGID_5;   // 13844,1,0x00,0x00,0x00,0xFF,0xFF,Numbers of NVMSET in ENDGID[5]
    U8 NUM_NVMSET_ENDGID_6;   // 13845,1,0x00,0x00,0x00,0xFF,0xFF,Numbers of NVMSET in ENDGID[6]
    U8 NUM_NVMSET_ENDGID_7;   // 13846,1,0x00,0x00,0x00,0xFF,0xFF,Numbers of NVMSET in ENDGID[7]
    U8 NUM_NVMSET_ENDGID_8;   // 13847,1,0x00,0x00,0x00,0xFF,0xFF,Numbers of NVMSET in ENDGID[8]
    U8 NUM_NVMSET_ENDGID_9;   // 13848,1,0x00,0x00,0x00,0xFF,0xFF,Numbers of NVMSET in ENDGID[9]
    U8 NUM_NVMSET_ENDGID_10;   // 13849,1,0x00,0x00,0x00,0xFF,0xFF,Numbers of NVMSET in ENDGID[10]
    U8 NUM_NVMSET_ENDGID_11;   // 13850,1,0x00,0x00,0x00,0xFF,0xFF,Numbers of NVMSET in ENDGID[11]
    U8 NUM_NVMSET_ENDGID_12;   // 13851,1,0x00,0x00,0x00,0xFF,0xFF,Numbers of NVMSET in ENDGID[12]
    U8 NUM_NVMSET_ENDGID_13;   // 13852,1,0x00,0x00,0x00,0xFF,0xFF,Numbers of NVMSET in ENDGID[13]
    U8 NUM_NVMSET_ENDGID_14;   // 13853,1,0x00,0x00,0x00,0xFF,0xFF,Numbers of NVMSET in ENDGID[14]
    U8 NUM_NVMSET_ENDGID_15;   // 13854,1,0x00,0x00,0x00,0xFF,0xFF,Numbers of NVMSET in ENDGID[15]
    U8 NUM_NVMSET_ENDGID_16;   // 13855,1,0x00,0x00,0x00,0xFF,0xFF,Numbers of NVMSET in ENDGID[16]
    U8 NSSR_SPD_CHG_SUP;   // 13856,1,0x00,0x00,0x00,0xFF,0xFF,Speed change support bit for NSSR
    U8 SEL_STREAM_NVMSET_1;   // 13857,1,0x00,0x00,0x00,0xFF,0xFF,Select Stream for NVMSET[1]
    U8 SEL_STREAM_NVMSET_2;   // 13858,1,0x00,0x00,0x00,0xFF,0xFF,Select Stream for NVMSET[2]
    U8 SEL_STREAM_NVMSET_3;   // 13859,1,0x00,0x00,0x00,0xFF,0xFF,Select Stream for NVMSET[3]
    U8 SEL_STREAM_NVMSET_4;   // 13860,1,0x00,0x00,0x00,0xFF,0xFF,Select Stream for NVMSET[4]
    U8 SEL_STREAM_NVMSET_5;   // 13861,1,0x00,0x00,0x00,0xFF,0xFF,Select Stream for NVMSET[5]
    U8 SEL_STREAM_NVMSET_6;   // 13862,1,0x00,0x00,0x00,0xFF,0xFF,Select Stream for NVMSET[6]
    U8 SEL_STREAM_NVMSET_7;   // 13863,1,0x00,0x00,0x00,0xFF,0xFF,Select Stream for NVMSET[7]
    U8 SEL_STREAM_NVMSET_8;   // 13864,1,0x00,0x00,0x00,0xFF,0xFF,Select Stream for NVMSET[8]
    U8 SEL_STREAM_NVMSET_9;   // 13865,1,0x00,0x00,0x00,0xFF,0xFF,Select Stream for NVMSET[9]
    U8 SEL_STREAM_NVMSET_10;   // 13866,1,0x00,0x00,0x00,0xFF,0xFF,Select Stream for NVMSET[10]
    U8 SEL_STREAM_NVMSET_11;   // 13867,1,0x00,0x00,0x00,0xFF,0xFF,Select Stream for NVMSET[11]
    U8 SEL_STREAM_NVMSET_12;   // 13868,1,0x00,0x00,0x00,0xFF,0xFF,Select Stream for NVMSET[12]
    U8 SEL_STREAM_NVMSET_13;   // 13869,1,0x00,0x00,0x00,0xFF,0xFF,Select Stream for NVMSET[13]
    U8 SEL_STREAM_NVMSET_14;   // 13870,1,0x00,0x00,0x00,0xFF,0xFF,Select Stream for NVMSET[14]
    U8 SEL_STREAM_NVMSET_15;   // 13871,1,0x00,0x00,0x00,0xFF,0xFF,Select Stream for NVMSET[15]
    U8 SEL_STREAM_NVMSET_16;   // 13872,1,0x00,0x00,0x00,0xFF,0xFF,Select Stream for NVMSET[16]
    U8 DTWIN_RD_THRES_0[4];   // 13873,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Reads Threshold for Stream[0]
    U8 DTWIN_RD_THRES_1[4];   // 13877,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Reads Threshold for Stream[1]
    U8 DTWIN_RD_THRES_2[4];   // 13881,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Reads Threshold for Stream[2]
    U8 DTWIN_RD_THRES_3[4];   // 13885,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Reads Threshold for Stream[3]
    U8 DTWIN_WR_THRES_0[4];   // 13889,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Writes Threshold for Stream[0]
    U8 DTWIN_WR_THRES_1[4];   // 13893,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Writes Threshold for Stream[1]
    U8 DTWIN_WR_THRES_2[4];   // 13897,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Writes Threshold for Stream[2]
    U8 DTWIN_WR_THRES_3[4];   // 13901,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Writes Threshold for Stream[3]
    U8 DTWIN_TIME_THRES_0[4];   // 13905,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Time Threshold for Stream[0]
    U8 DTWIN_TIME_THRES_1[4];   // 13909,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Time Threshold for Stream[1]
    U8 DTWIN_TIME_THRES_2[4];   // 13913,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Time Threshold for Stream[2]
    U8 DTWIN_TIME_THRES_3[4];   // 13917,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Time Threshold for Stream[3]
    U8 DTWIN_RD_TYPICAL_0[4];   // 13921,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Reads Typical for Stream[0]
    U8 DTWIN_RD_TYPICAL_1[4];   // 13925,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Reads Typical for Stream[1]
    U8 DTWIN_RD_TYPICAL_2[4];   // 13929,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Reads Typical for Stream[2]
    U8 DTWIN_RD_TYPICAL_3[4];   // 13933,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Reads Typical for Stream[3]
    U8 DTWIN_WR_TYPICAL_0[4];   // 13937,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Writes Typical for Stream[0]
    U8 DTWIN_WR_TYPICAL_1[4];   // 13941,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Writes Typical for Stream[1]
    U8 DTWIN_WR_TYPICAL_2[4];   // 13945,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Writes Typical for Stream[2]
    U8 DTWIN_WR_TYPICAL_3[4];   // 13949,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Writes Typical for Stream[3]
    U8 DTWIN_TIME_MAX_0[4];   // 13953,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Time Maximum for Stream[0]
    U8 DTWIN_TIME_MAX_1[4];   // 13957,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Time Maximum for Stream[1]
    U8 DTWIN_TIME_MAX_2[4];   // 13961,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Time Maximum for Stream[2]
    U8 DTWIN_TIME_MAX_3[4];   // 13965,4,0x00,0x00,0x00,0xFF,0xFF,DTWIN Time Maximum for Stream[3]
    U8 NDWIN_TIME_MIN_HIGH_0[4];   // 13969,4,0x00,0x00,0x00,0xFF,0xFF,NDWIN Time Minimum High for Stream[0]
    U8 NDWIN_TIME_MIN_HIGH_1[4];   // 13973,4,0x00,0x00,0x00,0xFF,0xFF,NDWIN Time Minimum High for Stream[1]
    U8 NDWIN_TIME_MIN_HIGH_2[4];   // 13977,4,0x00,0x00,0x00,0xFF,0xFF,NDWIN Time Minimum High for Stream[2]
    U8 NDWIN_TIME_MIN_HIGH_3[4];   // 13981,4,0x00,0x00,0x00,0xFF,0xFF,NDWIN Time Minimum High for Stream[3]
    U8 NDWIN_TIME_MIN_LOW_0[4];   // 13985,4,0x00,0x00,0x00,0xFF,0xFF,NDWIN Time Minimum Low for Stream[0]
    U8 NDWIN_TIME_MIN_LOW_1[4];   // 13989,4,0x00,0x00,0x00,0xFF,0xFF,NDWIN Time Minimum Low for Stream[1]
    U8 NDWIN_TIME_MIN_LOW_2[4];   // 13993,4,0x00,0x00,0x00,0xFF,0xFF,NDWIN Time Minimum Low for Stream[2]
    U8 NDWIN_TIME_MIN_LOW_3[4];   // 13997,4,0x00,0x00,0x00,0xFF,0xFF,NDWIN Time Minimum Low for Stream[3]
    U8 Reserved[333];   // 14001,333,0x00,0x00,0x00,0xFF,0xFF
    U8 avail_spr_thres_endgid[1];   // 14334,1,0x00,0x00,0x00,0xFF,0xFF
    U8 nssr_spd_chg_sup;   // 14335,1,0x00,0x00,0x00,0xFF,0xFF
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_NVME_CONFIG2) % 512 == 0U, INFO_BLOCK_NVME_CONFIG2_wrong_size);
typedef struct INFO_BLOCK_NVME_CONFIG3            INFO_BLOCK_NVME_CONFIG3, *INFO_BLOCK_NVME_CONFIG3_PTR;
struct INFO_BLOCK_NVME_CONFIG3
{
    U8 Reserved[512];   // 14336,512,0x00,0x00,0x00,0xFF,0xFF
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_NVME_CONFIG3) % 512 == 0U, INFO_BLOCK_NVME_CONFIG3_wrong_size);
typedef struct info_block_Sector_29_Reserve            INFO_BLOCK_SECTOR_29_RESERVE, *INFO_BLOCK_SECTOR_29_RESERVE_PTR;
struct info_block_Sector_29_Reserve
{
    U8 Reserved[512];   // 14848,512,0x00,0x00,0x00,0xFF,0xFF
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_29_RESERVE) % 512 == 0U, INFO_BLOCK_SECTOR_29_RESERVE_wrong_size);
typedef struct info_block_Sector_30_Reserve            INFO_BLOCK_SECTOR_30_RESERVE, *INFO_BLOCK_SECTOR_30_RESERVE_PTR;
struct info_block_Sector_30_Reserve
{
    U8 Reserved[512];   // 15360,512,0x00,0x00,0x00,0xFF,0xFF
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_30_RESERVE) % 512 == 0U, INFO_BLOCK_SECTOR_30_RESERVE_wrong_size);
typedef struct info_block_Sector_31_AP_used            INFO_BLOCK_SECTOR_31_AP_USED, *INFO_BLOCK_SECTOR_31_AP_USED_PTR;
struct info_block_Sector_31_AP_used
{
    U8 RSV_for_all_Customer[20];   // 15872,20,0x00,0x00,0x00,0xFF,0xFF,8 byte for Panasonic requirement 20 byte for Toshiba requirement 9 byte for HGST requirement 1 byte for SMARTM requirement (256..259 VendorFlags, 260..275 ManufDate)
    U8 Reserved[424];   // 15892,424,0x00,0x00,0x00,0xFF,0xFF
    U8 AP_Use[64];   // 16316,64,0x00,0x00,0x00,0xFF,0xFF
    U8 CRC32[4];   // 16380,4,0x00,0x00,0x00,0xFF,0xFF,InfoBlock CRC32
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_31_AP_USED) % 512 == 0U, INFO_BLOCK_SECTOR_31_AP_USED_wrong_size);
typedef struct info_blk_struct  INFO_BLK_STRUCT, *INFO_BLK_STRUCT_PTR;
struct info_blk_struct
{
    INFO_BLOCK_COMMON_CONFIG0    common0;
    INFO_BLOCK_COMMON_CONFIG1    common1;
    INFO_BLOCK_NVME_CONFIG0    nvme0;
    INFO_BLOCK_NVME_CONFIG1    nvme1;
    INFO_BLOCK_HOST_CONFIG    host_config;
    INFO_BLOCK_SECTOR_5_RDT_CONFIGURE    Sector_5_RDT_Configure;
    INFO_BLOCK_SECTOR_6_NAND_CONFIGURE    Sector_6_NAND_Configure;
    INFO_BLOCK_SECTOR_7_FW_ADVANCE_CONFIGURE_HIDDEN_AREA    Sector_7_FW_Advance_Configure_Hidden_Area;
    INFO_BLOCK_SECTOR_8_BACKEND_CONFIGURE_0    Sector_8_Backend_Configure_0;
    INFO_BLOCK_SECTOR_9_BACKEND_CONFIGURE_1    Sector_9_Backend_Configure_1;
    INFO_BLOCK_SECTOR_10_RESERVE    Sector_10_Reserve;
    INFO_BLOCK_SECTOR_11_SYS    Sector_11_SYS;
    INFO_BLOCK_SECTOR_12_SEC    Sector_12_SEC;
    INFO_BLOCK_SECTOR_13_RESERVE    Sector_13_Reserve;
    INFO_BLOCK_SECTOR_14_RESERVE    Sector_14_Reserve;
    INFO_BLOCK_SECTOR_15_RESERVE    Sector_15_Reserve;
    INFO_BLOCK_VENDOR_LOG_ID    vendor_log_id;
    U64    nguid_ns[NVME_NS_MAX_NUM_HW][2];
    U64    eui64_ns[NVME_NS_MAX_NUM_HW];
    U64    uuid_ns[NVME_NS_MAX_NUM_HW][2];
    INFO_BLOCK_NVME_CONFIG2    nvme2;
    INFO_BLOCK_NVME_CONFIG3    nvme3;
    INFO_BLOCK_SECTOR_29_RESERVE    Sector_29_Reserve;
    INFO_BLOCK_SECTOR_30_RESERVE    Sector_30_Reserve;
    INFO_BLOCK_SECTOR_31_AP_USED    Sector_31_AP_used;
};
#pragma pack()
#endif /*_INFO_BLK_H_*/
