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
    U8 name[6];
    U8 snumber[20];
    U8 version[8];
    U8 mnumber[40];
    union
    {
        U8 all;
        struct
        {
            U8 if_1_nvme_else_sata: 1;
            U8 rsv: 7;
        };
    } Interface;
    U8 Reserved;
    U64 lbasize;
    U8 formfactor;
    U8 Reserved_1[19];
    U32 d1_max_pecycle;
    U32 d3_max_pecycle;
    U8 Reserved_2[20];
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
    } wp_config;
    U8 assert_handle;
    U8 Reserved_3[20];
    U8 cid;
    U8 sub_cid;
    U8 Reserved_4[21];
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
    } tcg_ssc;
    U16 tcg_mbr_size;
    U8 tcg_msid[32];
    SEC_CFG sec;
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
    } fw_feat_setting0_cfg;
    U8 Reserved_5[38];
    U16 info_ver;
    U16 info_format_rev;
    U8 Throttling_Setting;
    U8 TMT1[2];
    U8 TMT2[2];
    U8 Over[2];
    U8 Under[2];
    U8 WCTEMP[2];
    U8 CCTEMP[2];
    U8 Protect[2];
    U8 Abort[2];
    U8 Shut_down[2];
    U8 MXTMT[2];
    U8 MNTMT[2];
    U8 CTRL_TMT1[2];
    U8 CTRL_TMT2[2];
    U8 CTRL_Protect[2];
    U8 CTRL_Abort[2];
    U8 CTRL_Shutdown[2];
    U8 Hysteresis;
    U8 Time_to_trigger_thermal_sensor;
    U8 External_TS_to_Flash_Offset;
    U8 Flash_TjToTc;
    U8 CTRL_Tj_to_Tc;
    U8 TMT_Formula_lower;
    U8 TMT_Formula_higher;
    U8 TMT_Formula_Constant;
    U8 TT_Reserved[87];
    U8 MP_Reserved[128];
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_COMMON_CONFIG0) % 512 == 0U, INFO_BLOCK_COMMON_CONFIG0_wrong_size);
typedef struct INFO_BLOCK_COMMON_CONFIG1            INFO_BLOCK_COMMON_CONFIG1, *INFO_BLOCK_COMMON_CONFIG1_PTR;
struct INFO_BLOCK_COMMON_CONFIG1
{
    U8 kernel_debug_mode;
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
    } Cmd_Log_Buffer_Setting;
    union
    {
        U8 all;
        struct
        {
            U8 buffer_lc_size: 4;
            U8 buffer_num: 2;
            U8 rsv: 2;
        };
    } Drv_Log_Buffer_Setting;
    U8 INTEGRATION_DRV_LOG;
    U8 Reserved[28];
    U16 cpu_long_period;
    U16 cpu_mid_period;
    U16 cpu_short_period;
    U16 flh_long_period;
    U16 flh_short_period;
    U8 Reserved_1[2];
    U8 hyst_cold;
    U8 hyst_hot;
    U8 Reserved_2[2];
    U16 thres_cold_abort;
    U16 thres_cold_abort_exit;
    U16 thres_tmt1;
    U16 thres_tmt1_exit;
    U16 thres_tmt2;
    U16 thres_tmt2_exit;
    U16 thres_protect;
    U16 thres_protect_exit;
    U16 thres_abort;
    U16 thres_abort_exit;
    U16 thres_fatal;
    U16 thres_eg_fatal;
    U8 Reserved_3[20];
    U16 thres_flh_cold_abort;
    U16 thres_flh_cold_abort_exit;
    U8 Reserved_4[8];
    U16 thres_flh_protect;
    U16 thres_flh_protect_exit;
    U16 thres_flh_abort;
    U16 thres_flh_abort_exit;
    U16 thres_flh_fatal;
    U16 thres_flh_eg_fatal;
    U8 Reserved_5[20];
    U16 thres_cpu_cold_abort;
    U16 thres_cpu_cold_abort_exit;
    U16 thres_cpu_tmt1;
    U16 thres_cpu_tmt1_exit;
    U16 thres_cpu_tmt2;
    U16 thres_cpu_tmt2_exit;
    U16 thres_cpu_protect;
    U16 thres_cpu_protect_exit;
    U16 thres_cpu_abort;
    U16 thres_cpu_abort_exit;
    U16 thres_cpu_fatal;
    U16 thres_cpu_eg_fatal;
    U8 Reserved_6[20];
    U8 disable_cop0_wfi;
    U8 disable_rng;
    U8 disable_lock_io;
    U8 disable_fphy_shutdown;
    U8 pwm_rsv_setting_0;
    U8 pwm_rsv_setting_1;
    U8 pwm_rsv_setting_2;
    U16 cpu_src_clk;
    U16 sys_src_clk;
    U16 default_cpu_clk;
    U16 default_sys_clk;
    U8 cpu_clk_div;
    U8 sys_clk_div;
    U8 sec_clk_div;
    U8 cop0_clk_div;
    U8 pke_clk_div;
    U8 pip_clk_div;
    U8 pcie_gen;
    U8 apu_rw_lock;
    U8 mtq_delay;
    U8 force_tt_state;
    U8 enter_lpm;
    U8 ps_pwm_en;
    U8 hp_temp_warning_en;
    U8 Reserved_7[175];
    U16 sensor1_over_threshold;
    U16 sensor1_under_threshold;
    U16 sensor2_over_threshold;
    U16 sensor2_under_threshold;
    U16 sensor3_over_threshold;
    U16 sensor3_under_threshold;
    U8 Reserved_8[5];
    U16 pwm_period_ms;
    U8 Reserved_9[6];
    U16 pwm_tmt0_high_period_ms;
    U16 pwm_tmt1_high_period_ms;
    U16 pwm_tmt2_high_period_ms;
    U16 pwm_protect_high_period_ms;
    U16 update_temp_period_ms;
    U8 Reserved_10[6];
    U16 pwm_ps0_high_period_ms;
    U16 pwm_ps1_high_period_ms;
    U16 pwm_ps2_high_period_ms;
    U8 Reserved_11[10];
    U8 Throttling_Freq[2];
    U8 TMT_Stable[2];
    U8 TMT_Delta[2];
    U8 Throttling_Seting;
    U8 Reserved_12;
    U8 Reserved_13[2];
    U16 under_threshold;
    U8 lpm1_en;
    U8 lpm3_en;
    U8 lpm5_en;
    U8 Reserved_14;
    U8 PFAIL_TEST_TIME[2];
    U8 PFAIL_CAPACITOR_VALUE[2];
    U8 PANIC_DUMP_TIME[2];
    U8 lpm_trig_cop1_lpm_mode_en;
    U8 Reserved_15;
    U8 LP_STARTTime[2];
    U8 LPM_WakeUpTime[2];
    U8 Reserved_16[2];
    U8 pmic_bulk1_ovp_chk_en;
    U8 modern_standby_en;
    U8 ps0_to_lpm;
    U8 ps1_to_lpm;
    U8 ps2_to_lpm;
    U8 ps3_to_lpm;
    U8 ps4_to_lpm;
    U8 ps5_to_lpm;
    U8 ps6_to_lpm;
    U8 ps7_to_lpm;
    U8 PD0_WUTime[2];
    U8 PD1_WUTime[2];
    U8 PD2_WUTime[2];
    U8 PD3_WUTime[2];
    U8 PD5_WUTime[2];
    U8 PD5_1_WUTime[2];
    U8 PD5_2_WUTime[2];
    U8 Reserved_17[2];
    U8 PD0_ENTime[2];
    U8 PD1_ENTime[2];
    U8 PD2_ENTime[2];
    U8 PD3_ENTime[2];
    U8 PD5_ENTime[2];
    U8 PD5_1_ENTime[2];
    U8 PD5_2_ENTime[2];
    U8 Reserved_18[2];
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_COMMON_CONFIG1) % 512 == 0U, INFO_BLOCK_COMMON_CONFIG1_wrong_size);
typedef struct INFO_BLOCK_NVME_CONFIG0            INFO_BLOCK_NVME_CONFIG0, *INFO_BLOCK_NVME_CONFIG0_PTR;
struct INFO_BLOCK_NVME_CONFIG0
{
    NVME_IDFY_OACS oacs;
    NVME_IDFY_OACS oacs_vf;
    NVME_RESCAP rescap;
    NVME_IDFY_FRMW frmw;
    NVME_IDFY_LPA lpa;
    NVME_IDFY_LPA lpa_vf;
    NVME_IDFY_OAES oaes;
    NVME_IDFY_CTRATT ctratt;
    NVME_IDFY_SANICAP sanicap;
    NVME_IDFY_SANICAP sanicap_vf;
    NVME_IDFY_RPMBS rpmbs;
    NVME_IDFY_ONCS oncs;
    NVME_IDFY_ONCS oncs_vf;
    NVME_IDFY_FNA fna;
    NVME_IDFY_VWC vwc;
    NVME_IDFY_VWC vwc_vf;
    NVME_IDFY_CMIC cmic;
    NVME_IDFY_CMIC cmic_vf;
    NVME_IDFY_NWPC nwpc;
    NVME_IDFY_PLSI plsi;
    NVME_NSSC nssc;
    NVME_NSFEAT nsfeat;
    NVME_DLFEAT dlfeat;
    NVME_MC mc;
    NVME_DPC dpc;
    NVME_IDFY_CTRATT ctratt_vf;
    NVME_IDFY_FRMW frmw_vf;
    NVME_IDFY_FNA fna_vf;
    NVME_IDFY_PLSI plsi_vf;
    NVME_IDFY_SGLS sgls;
    U8 Reserved[7];
    NVME_IDFY_MISC_SUP misc_idfy_sup;
    NVME_IDFY_MISC1 misc1;
    NVME_IDFY_NS_MISC1 ns_misc1;
    U8 Reserved_1[5];
    NVME_IO_CMD_SET_SUP io_cmd_set_sup;
    NVME_LID_SUP_IOS lid_sup_ios;
    NVME_NSFEAT_INDEP nsfeat_indep;
    U8 Reserved_2[13];
    NVME_CMD_ATTR_TO_ASYNC cmd_attr_to_async;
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
    } NVME_VENDOR_FEATURE;
    NVME_IDFY_CNS_OPT identify_cns_opt;
    NVME_FEAT feat_sup;
    NVME_FEAT feat_sup_vf;
    NVME_FEAT feat_chg;
    NVME_FEAT feat_save;
    NVME_MI_FEAT mi_feat_sup;
    NVME_MI_FEAT mi_feat_sup_vf;
    NVME_MI_FEAT mi_feat_chg;
    NVME_MI_FEAT mi_feat_save;
    NVME_SPECIFIC_FEAT specific_feat_sup;
    NVME_SPECIFIC_FEAT specific_feat_sup_vf;
    NVME_SPECIFIC_FEAT specific_feat_chg;
    NVME_SPECIFIC_FEAT specific_feat_save;
    NVME_PEL_FID_SUP_BMP pel_fid_sup_bmp;
    NVME_PEL_SUP_BMP pel_sup_events_bmp;
    U16 aec;
    NVME_MCTP_IF_SUP mctp_if_sup;
    NVME_INT_COA_DIS int_coa_dis_cfg;
    NVME_DSM_ATTR dsm_attr;
    NVME_MISC_COMM_OPT misc_comm_opt;
    NVME_NIDT nidt;
    NVME_PEL_VUC_FID_SUP_BMP pel_vuc_fid_sup_bmp;
    NVME_MISC_COMM_OPT2 misc_comm_opt2;
    NVME_PRSTNT_HW_ERR_SUP_BMP pel_hw_err_sup_bmp;
    U8 rmp;
    NVME_LTM_SUP_CAP ltm_sup_cap;
    NVME_PEL_FID_SUP_BMP2 pel_fid_sup_bmp2;
    U8 Reserved_3[3];
    NVME_VENDOR_LOG_SUP vendor_log_sup;
    NVME_VENDOR_CMD_SUP_CAP vendor_cmd_sup_cap;
    NVME_SUP_CAP_MISC1 sup_cap_misc1;
    NVME_SUP_CAP_MISC2 sup_cap_misc2;
    U8 Reserved_4[3];
    U16 noiob;
    U8 mnan;
    U8 mdts;
    U32 ieee_oui;
    U8 subnqn[120];
    U32 rtd3r;
    U32 rtd3e;
    U16 rrls;
    U16 crdt1;
    U16 crdt2;
    U16 crdt3;
    U8 acl;
    U8 aerl;
    U8 elpe;
    U8 npss;
    U8 Reserved_5[4];
    U16 mtfa;
    U16 edstt;
    U32 hmpre;
    U32 hmmin;
    U16 kas;
    U16 mntmt;
    U8 Reserved_6[2];
    U16 hmmaxd;
    U32 hmminds;
    U8 nsetidmax;
    U8 endgidmax;
    U8 nn;
    U8 fwug;
    U16 pels;
    U16 maxcmd;
    U16 awun;
    U16 awupf;
    U32 sws;
    U16 sgs;
    NVME_VENDOR_LOG_SUP vendor_log_sup_vf;
    U8 Reserved_7[26];
    U8 vqprt_num[PCIE_PORT_MAX_NUM];
    U8 reserved[3];
    NVME_APST_INFO ps_apst_info[5];
    U8 Reserved_8[8];
    U8 vsl;
    U8 wzsl;
    U8 wusl;
    U8 dmrl;
    U32 dmrsl;
    U64 dmsl;
    U32 maxdna;
    U32 maxcna;
    NVME_VENDOR_FEAT vendor_feat_sup;
    NVME_VENDOR_FEAT vendor_feat_chg;
    NVME_VENDOR_FEAT vendor_feat_save;
    NVME_VENDOR_FEAT vendor_feat_sup_vf;
    NVME_IDFY_BPCAP bpcap;
    U8 Reserved_9[6];
    U8 smbus_protocol_delay;
    U32 int_coa_hi_qd;
    U8 rtype_max;
    U8 lpm_pwr_on_delay;
    U8 hmb_latency;
    U8 flush_mode;
    U32 bp_rsv_lca_size;
    U32 pel_rsv_lca_size;
    U16 rpmb_rsv_lca_size;
    U16 aes_rsv_lca_size;
    U16 adm_cpl_delay;
    U16 nvm_cpl_delay;
    U16 fe_init_done_delay;
    U8 dst_tolerance;
    U8 Reserved_10[4];
    FUA_EN_FORCE_STRUCT fua;
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_NVME_CONFIG0) % 512 == 0U, INFO_BLOCK_NVME_CONFIG0_wrong_size);
typedef struct INFO_BLOCK_NVME_CONFIG1            INFO_BLOCK_NVME_CONFIG1, *INFO_BLOCK_NVME_CONFIG1_PTR;
struct INFO_BLOCK_NVME_CONFIG1
{
    NVME_PS_DES ps_des[NVME_MAX_PS_NUM];
    U8 short_dst_state[16];
    U8 ext_dst_state[16];
    U8 Reserved[16];
    U16 enter_lpm_ltr_value;
    U16 leave_lpm_ltr_value;
    U16 ltr_act2_value;
    U16 ltr_semi_idle_value;
    U8 enter_lpm_ltr_scale;
    U8 leave_lpm_ltr_scale;
    U8 ltr_act2_scale;
    U8 ltr_semi_idle_scale;
    U32 ltr_act2_thres;
    U32 ltr_semi_idle_thres;
    U32 ps4_enter_lpm_5_2_limit;
    U16 ps_to_lpm_time_thres[NVME_MAX_PS_NUM];
    U8 chk_rcvry_cnt_interval;
    U8 chk_rcvry_cnt_thres;
    U8 aspm_l1_delay;
    U8 bootup_rdy_time;
    U8 lpm_regret_time;
    U8 LPM_HMB_EN_DELAY[2];
    U8 Reserved_1[33];
    NVME_CAP_SUP cap_sup;
    U16 cap_mqes;
    U8 cap_to;
    NVME_CAP_CSS cap_css;
    NVME_CAP_MPS cap_mps;
    NVME_CAP_MISC cap_misc;
    NVME_VS vs;
    NVME_CRTO crto;
    NVME_CTM_CTRL ctm_ctrl;
    U16 ai_vuc_timeout_ms_thr;
    U8 ai_vuc_timeout_sct;
    U8 ai_vuc_timeout_sc;
    U8 ai_vuc_fail_sct;
    U8 ai_vuc_fail_sc;
    U8 ai_vuc_not_ready_sct;
    U8 ai_vuc_not_ready_sc;
    U8 ai_vuc_disable_sct;
    U8 ai_vuc_disable_sc;
    U8 Reserved_2[2];
    NVME_MI_INFO mi_info;
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_NVME_CONFIG1) % 512 == 0U, INFO_BLOCK_NVME_CONFIG1_wrong_size);
typedef struct INFO_BLOCK_HOST_CONFIG            INFO_BLOCK_HOST_CONFIG, *INFO_BLOCK_HOST_CONFIG_PTR;
struct INFO_BLOCK_HOST_CONFIG
{
    U16 record_req_time_threshold;
    U16 record_stm_time_threshold;
    U8 hmb_conf;
    U8 auto_int_coalesce;
    U8 Reserved[506];
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_HOST_CONFIG) % 512 == 0U, INFO_BLOCK_HOST_CONFIG_wrong_size);
typedef struct info_block_Sector_5_RDT_Configure            INFO_BLOCK_SECTOR_5_RDT_CONFIGURE, *INFO_BLOCK_SECTOR_5_RDT_CONFIGURE_PTR;
struct info_block_Sector_5_RDT_Configure
{
    U8 Header[3];
    U8 read_write_delays;
    U8 Host_link_waiting_time_sec[4];
    U8 Stop_by_DBT_1enable0disable;
    U8 Flash_test_enable_Bit0TLC_Bit1SLC;
    U8 SRAM_test_enable;
    U8 DRAM_test_enable;
    U8 Flash_SLC_test_loop[2];
    U8 Flash_SLC_test_cycle[2];
    U8 Flash_TLC_test_loop[2];
    U8 Flash_TLC_test_cycle[2];
    U8 SRAM_test_loop[2];
    U8 SRAM_test_cycle[2];
    U8 DRAM_test_loop[2];
    U8 DRAM_test_cycle[2];
    U8 Flash_dummy_loop;
    U8 SLC_dummy_loop;
    U8 erasepage_count_zero_thrd;
    U8 flash_scan_window_ecc_bit;
    U8 RDT_fast_mode;
    U8 mst_debug;
    U8 reserved_34[2];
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
    } Special_nand_test_option;
    U8 Set_flash_interface;
    U8 Set_flash_clock;
    U8 RDT_Time_Temperature_Interval;
    U8 SLC_TestTime_unit_minute[2];
    U8 SLC_CycleTimeOutunit_minute[2];
    U8 SLC_ECC_threshold[2];
    U8 SLC_NAND_MaxTotalBadBlockCountPerPlane;
    U8 SLC_NandTestCycCount;
    U8 SLC_Test_enable_16ce;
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
    } Fail_Retry_Times;
    union
    {
        U8 all;
        struct
        {
            U8 _1_enable_nand_retry_read_0_disable: 1;
            U8 _1_enable_over_120_error_bit_trigger_gbb_mark: 1;
            U8 _1_enable_over_120_error_bit_trigger_scr: 1;
        };
    } Read_Error_option;
    U8 RDT_AIPR_enable;
    U8 NandTestTime_unit_minute[2];
    U8 NandCycleTimeOutunit_minute[2];
    U8 TLC_ECC_threshold[2];
    U8 NAND_MaxTotalBadBlockCountPerPlane;
    U8 TLC_NandTestCycCount;
    U8 NandTest_enable_16ce;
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
    } Fail_Retry_Times_1;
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
    } Read_Error_option_1;
    U8 Micron_Flash_TLC_Dummy_Loop;
    U8 Micron_Flash_SLC_Dummy_Loop;
    U8 Micron_BEC_Histogram_Limit_Lower;
    U8 Micron_BEC_Histogram_Limit_Upper;
    U8 Micron_Info_Ecc_Corrected_Bit_Count;
    U8 Micron_BEC_Histogram_Enable;
    U8 Flash_test_delay_time[2];
    U8 TLC_Retention_Read_ECC_Threshold;
    U8 read_write_delayms[2];
    U8 TP_test_enable;
    U8 Reserved;
    U8 XLC_Full_Die_Loop[2];
    U8 XLC_Full_Die_Dummy_Loop;
    U8 XLC_Full_Die_Loop_ECC_Threshold[2];
    U8 XLC_Full_Die_Read_Verify_Interval;
    U8 XLC_Retention_ECC_Threshold[2];
    U8 XLC_Retention_Time[2];
    U8 flash_xlc_test_cycle[2];
    union
    {
        U8 all;
        struct
        {
            U8 _1_enable_nand_retry_read_0_disable: 1;
        };
    } xlc_read_error_option;
    U8 SLC_Retention_EOT_Threshold[2];
    U8 TLC_Retention_EOT_Threshold[2];
    U8 SLC_Retention_Time[2];
    U8 TLC_Retention_Time[2];
    U8 Read_Margin_DR_DL_Threshold;
    U8 Read_Margin_DR_Threshold;
    U8 Check_Precondition_First_Section_Index[2];
    U8 Check_Precondition_First_Section_Size[2];
    U8 Check_Precondition_Second_Section_Index[2];
    U8 Check_Precondition_Second_Section_Size[2];
    U8 Check_Precondition_Third_Section_Index[2];
    U8 Check_Precondition_Third_Section_Size[2];
    U8 Flash_IO_Test_Count[2];
    U8 Flash_IO_Test_Max_Raw_Bit_Error[2];
    U8 Reserved_1[13];
    U8 PSID[32];
    U8 SramTestTime_unit_minute;
    U8 industrial_production_flow;
    U8 FakeBadPerPlane[2];
    U8 Reserved_2[60];
    U8 DramTestTime_unit_minute;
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
    } Dram_Test_Option;
    U8 DRAM_waiting_time_to_run_sec[4];
    U8 Reserved_3[58];
    U8 SN[20];
    U8 Current_test_markHTLT;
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
    } Special_for_RD;
    U8 Bit0_1_enable_power_back_0_disable_Bit1_1_power_back_continue_cycle_0_restart_Bit_2bit7_rsv;
    U8 Ramaxel;
    U8 XOR_Key[4];
    U8 WWN[8];
    U8 Other_SN[20];
    U8 Thermal_throttling_setting;
    U8 RDT_Later_Bad_SPEC_Per_CE;
    U8 Special_test_cycle[2];
    U8 Log_interval[2];
    U8 Block_quantity[2];
    U8 Start_Block[2];
    U8 End_Block[2];
    U8 TLC_Ecc_threshold;
    U8 SLC_Ecc_threshold;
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
    } Option;
    U8 Special_Test_Wait_Times;
    U8 SLC_Special_Test_Wait_Times;
    U8 SLC_test_cyclek;
    U8 SLC_log_intervalk;
    U8 Enable_Port_ID;
    U8 SLC_Block_quantity[2];
    U8 SLC_Start_Block[2];
    U8 SLC_End_Block[2];
    U8 COP1_search_test_cycle[2];
    U8 Ambient_Temperature;
    U8 TT_low_bound;
    U8 TT_trig_point_Flash_retention_test;
    U8 TT_up_bound;
    U8 TLC_warning_EOT_bit[2];
    U8 SLC_warning_EOT_bit[2];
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
    } HV_Pattern_enable;
    U8 TLC_read_verify_interval;
    U8 Record_TSB_flash_thermal;
    U8 SLC_read_verify_interval;
    U8 Partial_test_enable;
    U8 Partial_vb_start[2];
    U8 Partial_vb_end[2];
    U8 CTL_Temp_Over_Spce;
    U8 ddr_refresh_cycle_for_ramaxel;
    U8 start_bist_soc_low_tempsorintg_retention_flow;
    U8 start_bist_soc_high_temp;
    U8 start_bist_nand_low_temp;
    U8 start_bist_nand_high_temp;
    U8 max_wait_temp_time;
    U8 max_reset_count;
    U8 Voltage_setting;
    U8 work_bist_soc_high_temp;
    U8 work_bist_nand_high_temp;
    U8 MP_use[20];
    U8 epr_slc_bb_cnt_thrSLC_cycle_time_out[2];
    U8 epr_tlc_bb_cnt_thrTLC_cycle_time_out[2];
    U8 overecc_slc_bb_cnt_thr[2];
    U8 overecc_tlc_bb_cnt_thr[2];
    U8 con_epr_slc_bb_thr;
    U8 con_epr_tlc_bb_thr;
    U8 con_overecc_slc_bb_thr;
    U8 con_overecc_tlc_bb_thr;
    U8 pmic_control_slc_loop_AMST_CPU_CLK;
    U8 pmic_control_slc_loop_BMST_SYS_CLK;
    U8 pmic_control_tlc_loop_A;
    U8 pmic_control_tlc_loop_B;
    U8 pmic_slc_soc_voltage;
    U8 pmic_tlc_soc_voltage;
    U8 pmic_slc_flash_voltage;
    U8 pmic_tlc_flash_voltage;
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
    } Customer_special_setting;
    U8 Record_Read_Retry_Pass;
    U8 Check_result_and_modify_led_threshold[12];
    U8 retention_flow;
    U8 gpio_control_flow_cycle_count;
    U8 DDR_Stress_Test_Time[2];
    U8 Max_CE_Setting;
    U8 vrlc_program_to_read_wait_sec[4];
    U8 vhs_vhs1_to_vhs2_wait_sec[4];
    U8 vhs_chunck_size;
    U8 flash_medium_power_on_status_check_second_until_power_on[2];
    U8 flash_read_after_powercycle_check_second_until_power_on[4];
    union
    {
        U8 all;
        struct
        {
            U8 _1_tlcqlc_eot_do_read_retry: 1;
            U8 _1_slc_eot_do_read_retry: 1;
        };
    } EOT_with_read_retry;
    U8 Enable_PCIe_Loopback_Test;
    union
    {
        U8 all;
        struct
        {
            U8 flash_power_on_cycle_test_enable: 1;
            U8 hv_power_on_pattern_enable: 1;
        };
    } Power_On_Pattern_Option;
    U8 IB_Table_version[3];
    U8 read_retry_pass_count_spec[2];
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
    } HV_Pattern2_enable;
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
    } Kingston_Feature_enable;
    union
    {
        U8 all;
        struct
        {
            U8 _1_disable_lpm_pio_write_log: 1;
        };
    } Special_Test_Option_2;
    U8 NAND_SCR_LED_Pattern_Set_By_Ini_File;
    U8 NAND_SCR_LED_On_Time[2];
    U8 NAND_SCR_LED_Off_Time[2];
    union
    {
        U8 all;
        struct
        {
            U8 _1_enable_led: 1;
        };
    } LED_support;
    U8 Reserved_4[17];
    U8 CRC[4];
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_5_RDT_CONFIGURE) % 512 == 0U, INFO_BLOCK_SECTOR_5_RDT_CONFIGURE_wrong_size);
typedef struct info_block_Sector_6_NAND_Configure            INFO_BLOCK_SECTOR_6_NAND_CONFIGURE, *INFO_BLOCK_SECTOR_6_NAND_CONFIGURE_PTR;
struct info_block_Sector_6_NAND_Configure
{
    U8 IPB_MAX_ACTIVE_CE;
    U8 IPB_MAX_ERASE_CE;
    U8 Reserved[30];
    U8 tlcslc_prog_timeout_cnt[2];
    U8 tlcslc_read_timeout_cnt[2];
    U8 default_read_table_1[8];
    U8 default_read_table_2[8];
    U8 Reserved_1[7];
    U8 disable_flh_cache_read_die_num;
    U8 aipr_enable;
    U8 no_support_fast_read;
    U8 Reserved_2;
    U8 NXS_MODE;
    union
    {
        U8 all;
        struct
        {
            U8 ncs_crc_dis: 1;
            U8 rsv: 7;
        };
    } NCS_OPTION;
    union
    {
        U8 all;
        struct
        {
            U8 nes_no_refresh: 1;
            U8 rsv: 7;
        };
    } NES_OPTION;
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
    } rdt_r_gen_fail_ctrl;
    U8 rdt_r_gen_fail_count[8];
    U8 Reserved_3[437];
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_6_NAND_CONFIGURE) % 512 == 0U, INFO_BLOCK_SECTOR_6_NAND_CONFIGURE_wrong_size);
typedef struct info_block_Sector_7_FW_Advance_Configure_Hidden_Area            INFO_BLOCK_SECTOR_7_FW_ADVANCE_CONFIGURE_HIDDEN_AREA, *INFO_BLOCK_SECTOR_7_FW_ADVANCE_CONFIGURE_HIDDEN_AREA_PTR;
struct info_block_Sector_7_FW_Advance_Configure_Hidden_Area
{
    U8 Reserved[512];
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_7_FW_ADVANCE_CONFIGURE_HIDDEN_AREA) % 512 == 0U, INFO_BLOCK_SECTOR_7_FW_ADVANCE_CONFIGURE_HIDDEN_AREA_wrong_size);
typedef struct info_block_Sector_8_Backend_Configure_0            INFO_BLOCK_SECTOR_8_BACKEND_CONFIGURE_0, *INFO_BLOCK_SECTOR_8_BACKEND_CONFIGURE_0_PTR;
struct info_block_Sector_8_Backend_Configure_0
{
    U8 Reserved[4];
    U32 endg_tlc_d1_cache_lc;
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
    } stream_config[5];
    U8 prog_rdy_polling_thres[5];
    U16 dynamic_slc_max_pe_cycle;
    U32 dynamic_slc_vc_threshold;
    U32 tlc_d3_slc_vc_threshold_bg;
    U8 d1_flush_mode;
    U8 d3_flush_mode;
    U8 prog_ready_threshold;
    U8 avail_spr_thres;
    U8 reliability_threshold;
    U8 dlmc_commit_backup_en;
    U8 erase_on_demand;
    U8 Reserved_1;
    U32 endg_slc_wl_chk_cnt_threshold;
    U32 d1_wl_chk_cnt_threshold;
    U32 d2_d3_wl_chk_cnt_threshold;
    U32 endg_slc_dequeue_wl_trig_gap;
    U32 d1_dequeue_wl_trig_gap;
    U32 d2_d3_dequeue_wl_trig_gap;
    U32 endg_slc_max_min_gap;
    U32 endg_slc_wl_trig_gap;
    U32 d1_max_min_gap;
    U32 d1_wl_trig_gap;
    U32 d2_d3_max_min_gap;
    U32 d2_d3_wl_trig_gap;
    U32 extreme_temp_thres;
    U8 hmb_mode;
    U8 revoke_thres;
    U8 erase_on_demand_wl_threshold;
    U8 erase_on_demand_damper_wl_threshold;
    U8 Reserved_2[4];
    U32 endg_he_slc_wl_chk_cnt_threshold;
    U32 endg_he_slc_dequeue_wl_trig_gap;
    U32 endg_he_slc_max_min_gap;
    U32 endg_he_slc_wl_trig_gap;
    U8 adjust_vld_blk_mode;
    U16 specified_data_op;
    U16 specified_bad_blk_per_pln;
    U8 max_folding_recc_grp_num;
    U32 he_slc_max_pecycle;
    U16 tlc_d3_free_vb_thres;
    U16 tlc_d3_free_vb_thres_bg;
    U8 Reserved_3[3];
    U8 zero_data_enable;
    U8 Reserved_4[16];
    U8 read_verify_en;
    U16 slc_free_vb_thres;
    U16 slc_free_vb_thres_bg;
    U16 he_slc_free_vb_thres;
    U16 he_slc_free_vb_thres_bg;
    U16 tlc_d1_free_vb_thres;
    U16 tlc_d1_free_vb_thres_bg;
    U16 tlc_d3_slc_free_vb_thres;
    U16 tlc_d3_slc_free_vb_thres_bg;
    U16 drv_log_free_vb_thres;
    U16 drv_log_free_vb_thres_bg;
    U16 tlc_d3_slc_vb_thres;
    U8 Reserved_5;
    U32 sec_ers_maximum_trim_lca_cnt;
    U32 save_tbl_trim_lc_thres;
    U16 pec_for_nxs;
    U8 nxs_mode;
    U8 flush_trim_journal_en;
    U32 table_ec_wp_thres;
    U16 idle_gc_idle_time;
    U8 vb_close_save_l2p_thres;
    U8 gc_stage1_vb_save_l2p_thres;
    U8 preread_en;
    U8 Reserved_6;
    U32 shutdown_timeout_ms;
    U8 gc_chk_run_out_of_vb;
    U8 read_cache_disable;
    U32 idle_gc_dslc_idle_time;
    U8 prefill_percentage;
    U8 hd_detect_thres;
    U16 hd_detect_slc_cache_vb_num;
    U8 idle_gc_small_vc_vb_thres_512gb;
    U8 idle_gc_small_vc_vb_thres_1tb;
    U8 idle_gc_small_vc_vb_thres_2tb;
    U8 idle_gc_small_vc_vb_thres_4tb;
    U8 idle_gc_tlc_vb_small_vc_thres;
    U8 idle_gc_tlc_vb_ratio_thres;
    U8 idle_gc_tlc_small_vc_vb_ratio_thres;
    U32 pcmark_used_vc_size;
    U32 pcmark_used_vc_size_for_512gb;
    U16 gc_en_delay_time;
    U8 disable_lpm_force_close;
    U16 maximum_write_perf_mb;
    U16 maximum_read_perf_mb;
    U32 save_tbl_trim_node_count_thres;
    U8 cop0_polling_delay;
    U32 be_init_wait_c0_delay_time_ms;
    U16 gc_delay_time_ms_512gb;
    U16 gc_delay_time_ms_1tb;
    U16 gc_delay_time_ms_2tb;
    U32 idle_gc_period;
    U32 idle_gc_dslc_period;
    U16 gc_delay_time_ms_4tb;
    U8 disable_detect_prefill;
    U8 prefill_vc_ratio_thres;
    U16 flush_dslc_damper_perf_512gb;
    U16 flush_dslc_damper_perf_1tb;
    U16 flush_dslc_damper_perf_2tb;
    U16 flush_dslc_gc_delay_ms_512gb;
    U16 flush_dslc_gc_delay_ms_1tb;
    U16 flush_dslc_gc_delay_ms_2tb;
    U8 enable_flush_dslc;
    U8 enable_gc_delay;
    U8 ps_damper_en;
    U32 wr_delay_timer_ps0;
    U32 rd_delay_timer_ps0;
    U32 wr_delay_timer_ps1;
    U32 rd_delay_timer_ps1;
    U32 wr_delay_timer_ps2;
    U32 rd_delay_timer_ps2;
    U8 Reserved_7[218];
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_8_BACKEND_CONFIGURE_0) % 512 == 0U, INFO_BLOCK_SECTOR_8_BACKEND_CONFIGURE_0_wrong_size);
typedef struct info_block_Sector_9_Backend_Configure_1            INFO_BLOCK_SECTOR_9_BACKEND_CONFIGURE_1, *INFO_BLOCK_SECTOR_9_BACKEND_CONFIGURE_1_PTR;
struct info_block_Sector_9_Backend_Configure_1
{
    U8 power_on_load_pte;
    U8 max_percent_used_value;
    U8 Reserved[14];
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
    } setting0;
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
    } setting1;
    union
    {
        U8 all;
        struct
        {
            U8 rsv: 8;
        };
    } setting2;
    union
    {
        U8 all;
        struct
        {
            U8 rsv: 8;
        };
    } setting3;
    union
    {
        U8 all;
        struct
        {
            U8 rsv: 8;
        };
    } setting4;
    union
    {
        U8 all;
        struct
        {
            U8 rsv: 8;
        };
    } setting5;
    U8 Reserved_1[169];
    U8 disable_cache_read_for_power_saving;
    U32 bgms_expire_time;
    U32 bgms_time_interval;
    U16 bgms_start_pe_cnt;
    U16 host_write_speed_limit;
    U8 bgms_mode;
    U8 Reserved_2[7];
    U16 idle_bkops_time;
    U8 Reserved_3;
    U32 vb_list_save_period;
    U8 en_static_d1;
    U16 read_cnt_normal_timer;
    U16 read_cnt_active_timer;
    U32 read_cnt_seq_scan_max_read_page_cnt_in_period;
    U8 Reserved_4[156];
    U16 d1_bg_gc_threshold;
    U16 d3_bg_gc_threshold;
    U16 d1_gc_threshold;
    U16 d3_gc_threshold;
    U16 d1_build_gc_src_vc_threshold;
    U16 d3_build_gc_src_vc_threshold;
    U16 d1_build_gc_src_vb_threshold;
    U16 d3_build_gc_src_vb_threshold;
    U16 save_pmd_dirty_pte_cnt_threshold;
    U16 save_pmd_dirty_vb_threshold;
    U16 free_vb_percentage_to_non_slc;
    U8 dynamic_slc_mode;
    U32 dynamic_slc_vcnt_threshold;
    U32 dynamic_slc_bg_vcnt_threshold;
    U16 dynamic_slc_max_pe_count;
    U8 d1_gc_vc_weight;
    U8 d1_ec_weight;
    U8 d3_gc_vc_weight;
    U8 d3_ec_weight;
    U8 debug_pfail;
    union
    {
        U8 all;
        struct
        {
            U8 pfail_en: 1;
            U8 allow_power_good_save_none: 1;
        };
    } pfail_config;
    U8 nuse_en;
    U8 Reserved_5[9];
    U8 disable_dynamic_slc_vc_inc_limit;
    U8 disable_dynamic_slc_vc_over_limit;
    U8 enable_dynamic_slc_high_disk_vc;
    U16 dyslc_keep_last_slc_numerator;
    U16 dyslc_keep_last_slc_denominator;
    U32 seq_w_vc_to_disable_bg_gc;
    U8 Reserved_6[68];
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
    } wp_select;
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
    } setting0;
    U8 Reserved[2];
    U8 geofence_group;
    U16 adjust_valid_blk_value;
    U8 damper_limit_mode;
    U32 damper_limit_random_performance;
    U8 enable_damper_limit_random;
    U16 extreme_read_err_size_thres;
    U16 extreme_performance_high;
    U16 extreme_performance_mid;
    U16 extreme_performance_low;
    U16 ps_performance_base;
    U16 wp_performance;
    U16 gc_min_performance_base;
    U8 enable_full_speed_error_refresh;
    U8 set_read_cnt_threshold_by_info_blk;
    U8 disable_skip_read_cnt_scan_even_case;
    U8 disable_force_refresh;
    U32 min_error_refresh_qos_performance;
    U8 read_cnt_th_para[128];
    U8 Reserved_1[4];
    U8 idle_slc_erase_en;
    U8 limit_data_gc_rtv_sh_freq_en;
    U8 limit_data_gc_prog_data_freq_en;
    U8 limit_insert_gcsa_freq_en;
    U8 ignore_wl_gc_efficiency;
    U8 Reserved_2[340];
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_10_RESERVE) % 512 == 0U, INFO_BLOCK_SECTOR_10_RESERVE_wrong_size);
typedef struct info_block_Sector_11_SYS            INFO_BLOCK_SECTOR_11_SYS, *INFO_BLOCK_SECTOR_11_SYS_PTR;
struct info_block_Sector_11_SYS
{
    U8 IPB_apst_lpm1_0_entime;
    U8 Reserved[7];
    U8 ipw_led_flicker_light_duty_ms[2];
    U8 ipw_led_flicker_dark_duty_ms[2];
    U8 IPB_LED_Flicker_Enable;
    U8 Reserved_1[3];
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
    } smbus;
    union
    {
        U8 all;
        struct
        {
            U8 force_disable_ai: 1;
            U8 rsv: 7;
        };
    } ai_config;
    U16 i3c_extend_normal_run_time_in_ms;
    U8 oob_enable_select;
    U8 Reserved_2[491];
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_11_SYS) % 512 == 0U, INFO_BLOCK_SECTOR_11_SYS_wrong_size);
typedef struct info_block_Sector_12_SEC            INFO_BLOCK_SECTOR_12_SEC, *INFO_BLOCK_SECTOR_12_SEC_PTR;
struct info_block_Sector_12_SEC
{
    U8 ata_sec_erase_time;
    U8 ata_sec_enhan_erase_time;
    ATA_SEC_FEAT_STRUCT ata_sec_feat;
    U16 key_num;
    U16 sid_try_limit;
    U16 psid_try_limit;
    U16 adminsp_admin_try_limit;
    U16 lockingsp_admin_try_limit;
    U16 lockingsp_user_try_limit;
    union
    {
        U8 all;
        struct
        {
            U8 sup_bg_format: 1;
            U8 rsv: 7;
        };
    } block_erase_config;
    U8 sys_info_encryption_enabled;
    U8 rd_dump_encryption_enabled;
    U8 fw_encryption_enabled;
    U8 rd_dump_key[64];
    U8 reserved[429];
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_12_SEC) % 512 == 0U, INFO_BLOCK_SECTOR_12_SEC_wrong_size);
typedef struct info_block_Sector_13_Reserve            INFO_BLOCK_SECTOR_13_RESERVE, *INFO_BLOCK_SECTOR_13_RESERVE_PTR;
struct info_block_Sector_13_Reserve
{
    U8 Reserved[512];
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_13_RESERVE) % 512 == 0U, INFO_BLOCK_SECTOR_13_RESERVE_wrong_size);
typedef struct info_block_Sector_14_Reserve            INFO_BLOCK_SECTOR_14_RESERVE, *INFO_BLOCK_SECTOR_14_RESERVE_PTR;
struct info_block_Sector_14_Reserve
{
    U8 Reserved[512];
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_14_RESERVE) % 512 == 0U, INFO_BLOCK_SECTOR_14_RESERVE_wrong_size);
typedef struct info_block_Sector_15_Reserve            INFO_BLOCK_SECTOR_15_RESERVE, *INFO_BLOCK_SECTOR_15_RESERVE_PTR;
struct info_block_Sector_15_Reserve
{
    U8 pcm_lbasize[8];
    U8 endg_slc_user_lba[8];
    U8 endg_he_slc_user_lba[8];
    U8 pcm_erase_cnt_thres[4];
    U8 pcm_unlock;
    U8 density_mode;
    U8 Reserved[482];
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_15_RESERVE) % 512 == 0U, INFO_BLOCK_SECTOR_15_RESERVE_wrong_size);
typedef struct INFO_BLOCK_VENDOR_LOG_ID            INFO_BLOCK_VENDOR_LOG_ID, *INFO_BLOCK_VENDOR_LOG_ID_PTR;
struct INFO_BLOCK_VENDOR_LOG_ID
{
    U16 vendor_logid[NVME_MAX_LOG_ID_NUM];
    U8 Reserved[312];
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_VENDOR_LOG_ID) % 512 == 0U, INFO_BLOCK_VENDOR_LOG_ID_wrong_size);
typedef struct INFO_BLOCK_NVME_CONFIG2            INFO_BLOCK_NVME_CONFIG2, *INFO_BLOCK_NVME_CONFIG2_PTR;
struct INFO_BLOCK_NVME_CONFIG2
{
    U8 AVAIL_SPR_THRES_ENDGID_1;
    U8 AVAIL_SPR_THRES_ENDGID_2;
    U8 AVAIL_SPR_THRES_ENDGID_3;
    U8 AVAIL_SPR_THRES_ENDGID_4;
    U8 AVAIL_SPR_THRES_ENDGID_5;
    U8 AVAIL_SPR_THRES_ENDGID_6;
    U8 AVAIL_SPR_THRES_ENDGID_7;
    U8 AVAIL_SPR_THRES_ENDGID_8;
    U8 AVAIL_SPR_THRES_ENDGID_9;
    U8 AVAIL_SPR_THRES_ENDGID_10;
    U8 AVAIL_SPR_THRES_ENDGID_11;
    U8 AVAIL_SPR_THRES_ENDGID_12;
    U8 AVAIL_SPR_THRES_ENDGID_13;
    U8 AVAIL_SPR_THRES_ENDGID_14;
    U8 AVAIL_SPR_THRES_ENDGID_15;
    U8 AVAIL_SPR_THRES_ENDGID_16;
    U8 NUM_NVMSET_ENDGID_1;
    U8 NUM_NVMSET_ENDGID_2;
    U8 NUM_NVMSET_ENDGID_3;
    U8 NUM_NVMSET_ENDGID_4;
    U8 NUM_NVMSET_ENDGID_5;
    U8 NUM_NVMSET_ENDGID_6;
    U8 NUM_NVMSET_ENDGID_7;
    U8 NUM_NVMSET_ENDGID_8;
    U8 NUM_NVMSET_ENDGID_9;
    U8 NUM_NVMSET_ENDGID_10;
    U8 NUM_NVMSET_ENDGID_11;
    U8 NUM_NVMSET_ENDGID_12;
    U8 NUM_NVMSET_ENDGID_13;
    U8 NUM_NVMSET_ENDGID_14;
    U8 NUM_NVMSET_ENDGID_15;
    U8 NUM_NVMSET_ENDGID_16;
    U8 NSSR_SPD_CHG_SUP;
    U8 SEL_STREAM_NVMSET_1;
    U8 SEL_STREAM_NVMSET_2;
    U8 SEL_STREAM_NVMSET_3;
    U8 SEL_STREAM_NVMSET_4;
    U8 SEL_STREAM_NVMSET_5;
    U8 SEL_STREAM_NVMSET_6;
    U8 SEL_STREAM_NVMSET_7;
    U8 SEL_STREAM_NVMSET_8;
    U8 SEL_STREAM_NVMSET_9;
    U8 SEL_STREAM_NVMSET_10;
    U8 SEL_STREAM_NVMSET_11;
    U8 SEL_STREAM_NVMSET_12;
    U8 SEL_STREAM_NVMSET_13;
    U8 SEL_STREAM_NVMSET_14;
    U8 SEL_STREAM_NVMSET_15;
    U8 SEL_STREAM_NVMSET_16;
    U8 DTWIN_RD_THRES_0[4];
    U8 DTWIN_RD_THRES_1[4];
    U8 DTWIN_RD_THRES_2[4];
    U8 DTWIN_RD_THRES_3[4];
    U8 DTWIN_WR_THRES_0[4];
    U8 DTWIN_WR_THRES_1[4];
    U8 DTWIN_WR_THRES_2[4];
    U8 DTWIN_WR_THRES_3[4];
    U8 DTWIN_TIME_THRES_0[4];
    U8 DTWIN_TIME_THRES_1[4];
    U8 DTWIN_TIME_THRES_2[4];
    U8 DTWIN_TIME_THRES_3[4];
    U8 DTWIN_RD_TYPICAL_0[4];
    U8 DTWIN_RD_TYPICAL_1[4];
    U8 DTWIN_RD_TYPICAL_2[4];
    U8 DTWIN_RD_TYPICAL_3[4];
    U8 DTWIN_WR_TYPICAL_0[4];
    U8 DTWIN_WR_TYPICAL_1[4];
    U8 DTWIN_WR_TYPICAL_2[4];
    U8 DTWIN_WR_TYPICAL_3[4];
    U8 DTWIN_TIME_MAX_0[4];
    U8 DTWIN_TIME_MAX_1[4];
    U8 DTWIN_TIME_MAX_2[4];
    U8 DTWIN_TIME_MAX_3[4];
    U8 NDWIN_TIME_MIN_HIGH_0[4];
    U8 NDWIN_TIME_MIN_HIGH_1[4];
    U8 NDWIN_TIME_MIN_HIGH_2[4];
    U8 NDWIN_TIME_MIN_HIGH_3[4];
    U8 NDWIN_TIME_MIN_LOW_0[4];
    U8 NDWIN_TIME_MIN_LOW_1[4];
    U8 NDWIN_TIME_MIN_LOW_2[4];
    U8 NDWIN_TIME_MIN_LOW_3[4];
    U8 Reserved[333];
    U8 avail_spr_thres_endgid[1];
    U8 nssr_spd_chg_sup;
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_NVME_CONFIG2) % 512 == 0U, INFO_BLOCK_NVME_CONFIG2_wrong_size);
typedef struct INFO_BLOCK_NVME_CONFIG3            INFO_BLOCK_NVME_CONFIG3, *INFO_BLOCK_NVME_CONFIG3_PTR;
struct INFO_BLOCK_NVME_CONFIG3
{
    U8 Reserved[512];
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_NVME_CONFIG3) % 512 == 0U, INFO_BLOCK_NVME_CONFIG3_wrong_size);
typedef struct info_block_Sector_29_Reserve            INFO_BLOCK_SECTOR_29_RESERVE, *INFO_BLOCK_SECTOR_29_RESERVE_PTR;
struct info_block_Sector_29_Reserve
{
    U8 Reserved[512];
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_29_RESERVE) % 512 == 0U, INFO_BLOCK_SECTOR_29_RESERVE_wrong_size);
typedef struct info_block_Sector_30_Reserve            INFO_BLOCK_SECTOR_30_RESERVE, *INFO_BLOCK_SECTOR_30_RESERVE_PTR;
struct info_block_Sector_30_Reserve
{
    U8 Reserved[512];
};
STATIC_ASSERT_MSG(sizeof(INFO_BLOCK_SECTOR_30_RESERVE) % 512 == 0U, INFO_BLOCK_SECTOR_30_RESERVE_wrong_size);
typedef struct info_block_Sector_31_AP_used            INFO_BLOCK_SECTOR_31_AP_USED, *INFO_BLOCK_SECTOR_31_AP_USED_PTR;
struct info_block_Sector_31_AP_used
{
    U8 RSV_for_all_Customer[20];
    U8 Reserved[424];
    U8 AP_Use[64];
    U8 CRC32[4];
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
