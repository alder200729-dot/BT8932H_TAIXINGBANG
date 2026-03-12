#include "include.h"

#if BT_SNDP_SMIC_AI_EN
    static sndp_sm_cb_t sndp_sm_cb AT(.sndp_buf);
#elif BT_SNDP_DM_AI_EN
    static sndp_dm_cb_t sndp_dm_cb AT(.sndp_dm_buf);
    uint8_t cfg_micr_phase_en;
#elif BT_SNDP_FBDM_EN
    static sndp_fbdm_cb_t sndp_fbdm_cb AT(.sndp_fbdm_buf);
#elif BT_SCO_SMIC_AI_EN
    static dnn_cb_t dnn_cb AT(.dnn_buf);
#elif BT_SCO_SMIC_AI_PLUS_EN
    static dnn_plus_cb_t dnn_plus_cb AT(.dnn_plus_buf);
#elif BT_SCO_SMIC_AI_PRO_EN
    static dnn_pro_cb_t dnn_pro_cb AT(.dnn_pro_buf);
#elif BT_SCO_AIAEC_DNN_EN
    static dnn_aec_ns_cb_t aiaec_dnn_cb AT(.aiaec_dnn_buf);
#elif BT_SCO_DMIC_AIAEC_EN
    static dmdnn_aiaec_cb_t aiaec_dmdnn_cb AT(.aiaec_dmdnn_buf);
    uint8_t cfg_micr_phase_en;
#elif BT_SCO_FFDM_AI_PRO_EN
    static ffdm_pro_cb_t ffdm_pro_cb AT(.ffdm_pro_buf);
    uint8_t cfg_micr_phase_en;
#elif BT_SCO_FFDM_AI_EN
    static ffdm_cb_t ffdm_cb AT(.ffdm_buf);
    uint8_t cfg_micr_phase_en;
#elif BT_SCO_FBDM_AI_EN
    static fbdm_cb_t fbdm_cb AT(.fbdm_buf);
    uint8_t cfg_micr_phase_en;
#elif BT_SCO_FFDM_AI_PLUS_EN
    static ffdm_plus_cb_t ffdm_plus_cb AT(.ffdm_plus_buf);
    uint8_t cfg_micr_phase_en;
#elif BT_SCO_DMIC_AI_EN
    static dmns_cb_t dmns_cb AT(.dmdnn_buf);
    uint8_t cfg_micr_phase_en;
#elif BT_SCO_DMIC_AI_PLUS_EN
    static dmdnn_plus_cb_t dmdnn_plus_cb AT(.dmdnn_buf);
    static u8 dmdnn_npu_code_buf[16 * 1024] AT(.npu_weight) ALIGNED(16);
    u8 dmdnn_npu_weight_buf[48 * 1024] AT(.npu_weight) ALIGNED(16);
    u8 dmdnn_npu_ram0_buf[16 * 1024] AT(.npu_ram0);
    u8 dmdnn_npu_ram1_buf[14 * 1024] AT(.npu_ram1);
    uint8_t cfg_micr_phase_en;
#elif BT_SCO_LDMIC_AI_EN
    static ldmdnn_cb_t ldmdnn_cb AT(.ldmdnn_buf);
    uint8_t cfg_micr_phase_en;
#elif BT_SCO_NR_EN
    static ains_cb_t ains_cb AT(.ains_buf);
#endif

#if BT_SCO_FAR_NR_EN
static peri_nr_cfg_t far_cfg AT(.nr_buf.far);
#endif

void bt_sco_rec_exit(void);

AT(.text.sco.gain.tbl)
const int mic_gain_tbl[32] = {
    SOFT_DIG_P0DB,
    SOFT_DIG_P1DB,
    SOFT_DIG_P2DB,
    SOFT_DIG_P3DB,
    SOFT_DIG_P4DB,
    SOFT_DIG_P5DB,
    SOFT_DIG_P6DB,
    SOFT_DIG_P7DB,
    SOFT_DIG_P8DB,
    SOFT_DIG_P9DB,
    SOFT_DIG_P10DB,
    SOFT_DIG_P11DB,
    SOFT_DIG_P12DB,
    SOFT_DIG_P13DB,
    SOFT_DIG_P14DB,
    SOFT_DIG_P15DB,
    SOFT_DIG_P16DB,
    SOFT_DIG_P17DB,
    SOFT_DIG_P18DB,
    SOFT_DIG_P19DB,
    SOFT_DIG_P20DB,
    SOFT_DIG_P21DB,
    SOFT_DIG_P22DB,
    SOFT_DIG_P23DB,
    SOFT_DIG_P24DB,
    SOFT_DIG_P25DB,
    SOFT_DIG_P26DB,
    SOFT_DIG_P27DB,
    SOFT_DIG_P28DB,
    SOFT_DIG_P29DB,
    SOFT_DIG_P30DB,
    SOFT_DIG_P31DB,
};

void bt_sco_aec_init(u8 *sysclk, aec_cfg_t *aec, alc_cb_t *alc)
{
    if (xcfg_cb.bt_aec_en) {
    #if BT_AEC_EN
        aec->type           = AEC_TYPE_DEFAULT;
        aec->mode           = 1;
        aec->nlp_bypass     = BT_AEC_NLP_BYPASS_EN;
        aec->nlp_only       = 0;
        aec->nlp_level      = BT_ECHO_LEVEL;
        aec->nlp_part       = 1;
        aec->comforn_level  = 10;
        aec->comforn_floor  = 300;
        aec->comforn_en     = 0;
        aec->xe_add_corr    = 16384;
        aec->upbin          = 63;
        aec->lowbin         = 7;
        aec->diverge_th     = 15;
        aec->echo_th        = 66666;
        aec->gamma          = 27852;
        aec->aggrfact       = 16384;
        aec->depre_mode     = 1;
        aec->mic_ch         = 0;
        aec->qidx           = (16384 * (aec->upbin - aec->lowbin + 1)) >> 15;
        aec->dig_gain       = mic_gain_tbl[xcfg_cb.aec_dig_gain] >> 8;
        *sysclk = *sysclk < SYS_48M ? SYS_48M : *sysclk;
    #endif
    } else {
        aec->type         = AEC_TYPE_NONE;
    }
    aec->far_offset     = xcfg_cb.aec_far_offset;           //声加1+1会用到这个参数，单独放到外面初始化
	aec->ff_mic_ref_en  = BT_AEC_FF_MIC_REF_EN;
}

void bt_sco_far_nr_init(u8 *sysclk, nr_cb_t *nr)
{
#if BT_SCO_FAR_NR_EN
    nr->nr_cfg_en |= NR_CFG_FAR_EN;
    memset(&far_cfg, 0, sizeof(peri_nr_cfg_t));
    nr->far_nr = &far_cfg;
    far_cfg.level = BT_SCO_FAR_NOISE_LEVEL;
    far_cfg.min_range1 = 30;
    far_cfg.min_range2 = 50;
    far_cfg.min_range3 = 80;
    far_cfg.min_range4 = 120;
    far_cfg.nera_val = 0x7eb8;
#endif

#if BT_SCO_DAC_DRC_EN
    nr->nr_cfg_en |= NR_CFG_DAC_DRC_EN;
    bt_sco_dac_drc_init((u8 *)RES_BUF_EQ_CALL_DAC_DRC, RES_LEN_EQ_CALL_DAC_DRC);
#endif

#if BT_SCO_DAC_DNR_EN
    nr->nr_cfg_en |= NR_CFG_DAC_DNR_EN;
    nr->dac_dnr_thr = BT_SCO_DAC_DNR_THR;
#endif

#if BT_SCO_CALLING_NR_EN
    nr->calling_voice_cnt = BT_SCO_CALLING_VOICE_CNT;
    nr->calling_voice_pow = BT_SCO_CALLING_VOICE_POW;
#endif
}

void bt_sco_nr_init(u8 *sysclk, nr_cb_t *nr)
{
#if BT_TRUMPET_NR_EN
    nr->nr_cfg_en |= NR_CFG_TRUMPET_EN;
    trumpet_denoise_init(BT_TRUMPET_NR_LEVEL);
#endif

#if BT_SCO_FADE_EN
    nr->nr_cfg_en |= NR_CFG_SCO_FADE_EN;
#endif

    bt_sco_near_nr_init(sysclk, nr);

    if (!xcfg_cb.bt_nr_en) {
        nr->nr_type = ((nr->nr_type & ~NR_CFG_TYPE_MASK) | NR_TYPE_NONE);
    }
}

void bt_sco_nr_exit(void)
{
    bt_sco_near_nr_exit();
}

#if BT_SNDP_DMIC_EN
void bt_sco_sndp_dm_init(u8 *sysclk, nr_cb_t *nr)
{
}
#endif

#if BT_SNDP_SMIC_AI_EN
void bt_sco_sndp_sm_init(u8 *sysclk, nr_cb_t *nr)
{
    if (!xcfg_cb.bt_sndp_smic_ai_en) {
        printf("SNDP DNN xcfg init warning!\n");
        return;
    }
    nr->nr_type             = NR_TYPE_SNDP_SM;

    memset(&sndp_sm_cb, 0, sizeof(sndp_sm_cb_t));
    sndp_sm_cb.param_printf = 0;
    sndp_sm_cb.level        = xcfg_cb.bt_sndp_level;
    sndp_sm_cb.dnn_level    = xcfg_cb.bt_sndp_dnn_level;
#ifdef RES_BUF_SPECCFGPARAST_F_BIN
    if (RES_LEN_SPECCFGPARAST_F_BIN > 0) {
        sndp_sm_cb.coef = (const u32 *)RES_BUF_SPECCFGPARAST_F_BIN;
    }
#endif
    bt_sndp_sm_init(&sndp_sm_cb);

    *sysclk = *sysclk < SYS_48M ? SYS_48M : *sysclk;
}
#endif

#if BT_SNDP_FBDM_EN
void bt_sco_sndp_fbdm_init(u8 *sysclk, nr_cb_t *nr)
{
    if (!xcfg_cb.bt_sndp_fbdm_en) {
        printf("SNDP FBDM xcfg init warning!\n");
        return;
    }
    nr->nr_type             = NR_TYPE_SNDP_FBDM;
    memset(&sndp_fbdm_cb, 0, sizeof(sndp_fbdm_cb_t));
    sndp_fbdm_cb.param_printf   = 0;
    sndp_fbdm_cb.level          = xcfg_cb.sndp_fbdm_level;
    sndp_fbdm_cb.dnn_level      = xcfg_cb.sndp_fbdm_dnn_level;
    sndp_fbdm_cb.noiserms_th0   = xcfg_cb.sndp_fbdm_noiserms_th0;

#ifdef RES_BUF_SPECCFGPARAST_F_BIN
    if (RES_LEN_SPECCFGPARAST_F_BIN > 0) {
        sndp_fbdm_cb.coef = (const u32 *)RES_BUF_SPECCFGPARAST_F_BIN;
    }
#endif
    bt_sndp_fbdm_init(&sndp_fbdm_cb);

    *sysclk = *sysclk < SYS_100M ? SYS_100M : *sysclk;
}
#endif

#if BT_SNDP_DM_AI_EN
void bt_sco_sndp_dm_init(u8 *sysclk, nr_cb_t *nr)
{
    if (!xcfg_cb.bt_sndp_dm_ai_en) {
        printf("SNDP DM xcfg init warning!\n");
        return;
    }
    nr->nr_type             = NR_TYPE_SNDP_DM;

    memset(&sndp_dm_cb, 0, sizeof(sndp_dm_cb_t));
    sndp_dm_cb.param_printf = 0;
    sndp_dm_cb.level        = xcfg_cb.sndp_dm_level;
    sndp_dm_cb.dnn_level    = xcfg_cb.sndp_dm_dnn_level;
    sndp_dm_cb.distance     = xcfg_cb.sndp_dm_distance;
    sndp_dm_cb.degree       = xcfg_cb.sndp_dm_degree;
    sndp_dm_cb.degree1      = xcfg_cb.sndp_dm_degree1;
    sndp_dm_cb.bf_upper     = 128;

    if (sndp_dm_cb.degree1 < sndp_dm_cb.degree) {
        sndp_dm_cb.degree1 = sndp_dm_cb.degree;
    } else {
        sndp_dm_cb.degree1 = sndp_dm_cb.degree1 - sndp_dm_cb.degree;    //相减得出过渡角
    }

    if(xcfg_cb.micr_phase_en == 1){
        cfg_micr_phase_en = 1;
    }

#ifdef RES_BUF_SPECCFGPARAST_F_BIN
    if (RES_LEN_SPECCFGPARAST_F_BIN > 0) {
        sndp_dm_cb.coef = (const u32 *)RES_BUF_SPECCFGPARAST_F_BIN;
    }
#endif
    bt_sndp_dm_init(&sndp_dm_cb);

    *sysclk = *sysclk < SYS_100M ? SYS_100M : *sysclk;
}
#endif

#if BT_SCO_DMIC_AI_EN
void bt_sco_dmns_init(u8 *sysclk, nr_cb_t *nr)
{
    if (!xcfg_cb.bt_dmns_en) {  //配置上面的DMNS双麦降噪功能未打开
        printf("DMNS xcfg init warning!\n");
    }
	memset(&dmns_cb, 0, sizeof(dmns_cb_t));
	nr->nr_type             = NR_TYPE_DMIC_AI;

	//辅助参数
	dmns_cb.param_printf                = 0;
	dmns_cb.ai_postF_en                 = 1;
	dmns_cb.show_out                    = 0;  //0表示没有特殊输出,1:YAM,2:YBM,3:f1_tmp,4:f2_tmp,5:talk

    //mic孔堵塞
	dmns_cb.block_detect_limt           = 0;   //参数大于这个值会被认为是堵住mic孔了，切只判断wind_len_used范围内的, 0为关闭
	dmns_cb.only_postfilter             = 0;
	dmns_cb.which_blocked               = 2;   //1则talk有被堵风险， 2则ff被堵风险

	//基本参数
	dmns_cb.distance                    = xcfg_cb.bt_dmns_distance;

	//线性相位差参数
    dmns_cb.linear_en                   = 1;
	dmns_cb.linear_len                  = 150;
	dmns_cb.linear_len_low              = 0;    //线性相位差
	dmns_cb.linear_level                = 5;
	dmns_cb.linear_gain                 = 0;
	dmns_cb.grad_mu                     = 327;

	// 风噪参数
	dmns_cb.wind_sig_choose             = 1;//0时代表副mic受风小  1代表主mic受风小
	dmns_cb.atf_smr                     = 30084;
	dmns_cb.wind_len_used               = 40;
	dmns_cb.wind_sup_open               = 1;
	dmns_cb.wind_state_lim              = 25000;
	dmns_cb.low_windstate_len           = 10;
	dmns_cb.low_windstate_gain          = 1024;
	dmns_cb.wind_or_en                  = 1;
	dmns_cb.wind_sup_floor              = 23000;
	dmns_cb.Gcoh_thr                    = 13666;
	dmns_cb.Gcoh_sum_thr                = 9666;
	dmns_cb.wind_pick_mode              = 2;
	dmns_cb.after_tf_norm               = 324;
    dmns_cb.gcoh_gain                   = 0;

	//白噪编辑
	dmns_cb.white_detect                = 32767;
	dmns_cb.white_nomal_scale           = 4;
	dmns_cb.highFcanc_256_to            = 0;
    dmns_cb.all_smr                     = 26635;    //全额补偿平滑系数 X_AMAM_sm_w[i] X_BMBM_sm_w[i]
    dmns_cb.white_type_len		        = 0;

	//baseline参数
	dmns_cb.comp_mic_fre_L              = 0;
	dmns_cb.comp_mic_fre_H              = 255;
	dmns_cb.opt_limit				    = 32767;
	dmns_cb.bf_choose				    = xcfg_cb.bt_dmdnn_bf_choose;
	dmns_cb.adp_smr                     = 26635;    //自适应补偿平滑系数 X_BMBM_sm[i] X_AMAM_sm[i]

	//RTF参数
	dmns_cb.tf_en					    = 1;
	dmns_cb.tf_len				        = 256; //smart: range:1-140   zoom:1:256
	dmns_cb.tf_norm_en			        = 1;
	dmns_cb.tf_norm_only_en		        = 0;
	dmns_cb.white_approach_shape        = xcfg_cb.bt_dmdnn_white_approach_shape;
	dmns_cb.v_white_en			        = 1;
	dmns_cb.tf_SMrate                   = 32000;
	dmns_cb.rtf_post_thres              = 2048;

	//相位贴合
	dmns_cb.phase_to_w                  = 0;  //如果为0则最终相位为糅合，1为使用talk相位，2为使用ff相位
	dmns_cb.phase_to_nw                 = 0;

    // 波束增强模块选择
	dmns_cb.sup180rtf                   = 40;           //让180°入射tf更新快一点，越大越快,为0则关闭，与bf3的开启与否没关系
	dmns_cb.grad_shift                  = 0;  //bf波束宽度调节，越大波束越窄，可以为负数
	dmns_cb.frame_G_opt                 = 0;    //帧级别低频范围，用来修正波束宽度，

	dmns_cb.bfrein2_en                  = 0;    //就是一个用tf后数据做的后滤波，和bf1，bf3不影响
	dmns_cb.bf2_gainfloor               = 20000;   //bf2点级别，双上支路使用频段，必须大于bfrein2_len，为0时bfrein2_len也必为0，最大255,会有分层，主要是上之路选了更小的幅度
#if 1 //baseline2
	dmns_cb.all_comp_gainfloor          = 5000;
	dmns_cb.baseline_gainfloor          = 10000;
#endif

#if 0 //baseline1
	dmns_cb.bfrein_en			        = 0;//if set "1", the "cb->bfrein3_en" must be "0". baseline2的情况下没有bf1
	dmns_cb.b_frein_floor		        = 19666;
#endif

	dmns_cb.bfrein3_en		            = xcfg_cb.bt_dmdnn_bfrein3_en;//if set "1", the "cb->bfrein_en" must be "0".
	dmns_cb.bfrein3_intensity           = 1024;  //噪声估计强度，q10越大去噪越强最大不超过u16
	dmns_cb.sup180                      = 20;
	dmns_cb.bfrein3_ns		            = 0;
	dmns_cb.bfrein3_freq_sm             = 0;    //频点级别bf3mask平滑率，为0则与dmask挂钩

    //整形
	dmns_cb.high_tf_Llim                = 130;  //大于这个频率的tf用的gpost和平滑率略有不同
	dmns_cb.high_tf_rate                = 30000;
	dmns_cb.high_gpost_appd             = 5000;

	// AI参数
	dmns_cb.prior_opt_ada_en            = 1;
	dmns_cb.noise_ps_rate               = 1;
	dmns_cb.music_lev			        = 11;
    dmns_cb.gain_expand			        = 1024;
	dmns_cb.nn_only				        = 0;
	dmns_cb.nn_only_len			        = 16;
	dmns_cb.hi_fre_en 			        = 0;
    dmns_cb.gain_assign			        = xcfg_cb.bt_dmdnn_gain_assign;
	dmns_cb.sin_gain_post_en		    = xcfg_cb.bt_dmdnn_sin_gain_post_en;
	dmns_cb.sin_gain_post_len	        = 0;
    dmns_cb.sin_gain_post_len_f	        = 256;
	dmns_cb.enlarge_v				    = 1;//1 or 2 or 3
	dmns_cb.mask_floor			        = xcfg_cb.bt_dmdnn_mask_floor;
	dmns_cb.mask_floor_hi		        = 160;
	dmns_cb.low_fre_range               = 1;
	dmns_cb.prior_opt_idx               = 3;

	dmns_cb.sp_thres				    = 12000;
	dmns_cb.mic1_gain_idx               = 10;
	dmns_cb.mic2_gain_idx               = 10;
	dmns_cb.smooth_en				    = 1;
	dmns_cb.spp_dnn_max_en		        = 1;
	dmns_cb.gain_hard_thres		        = 32767;

    bt_dmns_init(&dmns_cb);

    if(xcfg_cb.micr_phase_en == 1){
        cfg_micr_phase_en = 1;
    }

    *sysclk = *sysclk < SYS_120M ? SYS_120M : *sysclk;
}
#endif

#if BT_SCO_DMIC_AI_PLUS_EN
void bt_sco_dmdnn_plus_init(u8 *sysclk, nr_cb_t *nr)
{
    if (!xcfg_cb.bt_dmns_en) {  //配置上面的DMNS双麦降噪功能未打开
        printf("DMDNN PLUS xcfg init warning!\n");
    }
	memset(&dmdnn_plus_cb, 0, sizeof(dmdnn_plus_cb_t));
	nr->nr_type             = NR_TYPE_DMIC_AI;

	dmdnn_plus_cb_t *cb = &dmdnn_plus_cb;

	//辅助参数
	cb->param_printf            = 1;
	cb->ai_postF_en             = 1;
	cb->show_out                = 0;  //0表示没有特殊输出,1:YAM,2:YBM,3:f1_tmp,4:f2_tmp,5:talk，6:YAM_R_w, 7:YBM_R_w, 8:风燥归0，11:白噪范围

	//基本参数
	cb->distance                = xcfg_cb.bt_dmns_distance;
    cb->mic1_gain_idx           = 10;
	cb->mic2_gain_idx           = 10;
	cb->f_farfromf1_distance    = 0;

	//mic孔堵塞
	cb->block_detect_limt       = 0;   //参数大于这个值会被认为是堵住mic孔了，切只判断wind_len_used范围内的, 0为关闭
	cb->only_postfilter         = 0;
	cb->which_blocked           = 2;   //1则talk有被堵风险， 2则ff被堵风险


	//线性相位差参数
	cb->linear_en               = 1;     //开关，关掉的话highFcanc_256_to， sup180rtf，sup180都不起作用
	cb->linear_len              = 150;
	cb->linear_len_low          = 0;    //线性相位差
	cb->linear_level            = 5;       //线性相位差线性度平滑度，越大越线性
	cb->linear_gain             = 0;   //线性相位差补偿使用程度gain调节,如果为0则增益挂白噪大小，如果不为0则为定值
	cb->grad_mu                 = 327;     //grad学习率，越小越慢，不能超过400

	// 风噪参数
	cb->wind_sig_choose		    = 1;     //0时代表副mic受风小  1代表主mic受风小
	cb->atf_smr                 = 30084;  //风噪，线性化的通道间tf的平滑率
	cb->wind_len_used           = 40;    //风噪抑制以及判断使用范围66
	cb->wind_sup_open           = 1;     //是否打开风噪抑制，风噪抑制是加在baseline上的，而非风噪会进入tf, wind_sup_open开启就是baseline和风燥一起输出，关闭就是只baseline
	cb->wind_state_lim          = 25000; //风噪判断的阈值，越大判断风噪范围越大，即使没打开风噪抑制也需要判断是否是风噪
	cb->low_windstate_len       = 10;     //低频的风噪判断阈值范围
	cb->low_windstate_gain      = 1024;   //低频的风噪判断阈值增益
	cb->wind_or_en			    = 1;     //风噪判断的模式，1表示判断为风噪的范围更大
	cb->wind_sup_floor          = 32767; //风噪抑制floor
	cb->Gcoh_thr			    = 13666;
	cb->Gcoh_sum_thr		    = 9666;

	//白噪编辑
	cb->white_detect            = 32767;   //白噪启动（检测）阈值，目标信号是噪声的倍数,越大white范围越小越严格
	cb->white_nomal_scale       = 5;       //白噪归一化尺度，越大白噪强度越小（但是会导致baseline相位差线性度削弱）,太大了会导致线性相位补偿效果弱
	cb->highFcanc_256_to        = 0;       //最大255，若检测声音方向是180°，高频白噪屏蔽，为255则关闭
	cb->all_smr                 = 26635;    //全额补偿平滑系数 X_AMAM_sm_w[i] X_BMBM_sm_w[i],对white形状很关键,当white_type_len使用gain3_save的时候这个无效
	cb->white_type_len		    = 0;    //使用gain3_save作为white判断的低频范围，低于这个值的频段相位线性会变弱波束也会变差

	// baseline参数
	cb->comp_mic_fre_L          = 0;
	cb->comp_mic_fre_H          = 255;     //幅度补偿增益上限
	cb->opt_limit               = 32767;   //调整baseline波束宽度，波束后滤波下之路最大增益，越大baseline输出被挖掉的下之路越多
	cb->bsl_floor               = 500;    //baseline的底噪大小
	cb->bsl_yb_Ksm              = 0;     //baseline的下之路KLM平滑率, 越小越平滑, 0为关闭，一般327，扩散噪声场景使用
	cb->bf_choose			    = xcfg_cb.bt_dmdnn_bf_choose;       //baseline的波叔形状选择
	cb->bsl_final_gain          = 2024;     //bsl最终gain q10
	cb->adp_smr                 = 26635;    //自适应补偿平滑系数 X_BMBM_sm[i] X_AMAM_sm[i]，X_BMBM_sm也是bf3噪声谱的重要判据，会影响baseline结果，越小越锐利，
	                                        // 降噪越好，但有可能杀谐波
	//RTF参数
	cb->tf_en				    = 1;
	cb->tf_len				    = 256; //smart: range:1-140   zoom:1:256
	cb->tf_norm_en			    = 1;
	cb->tf_norm_only_en		    = 0;
	cb->white_approach_shape    = xcfg_cb.bt_dmdnn_white_approach_shape;
	cb->v_white_en			    = 1;           //白噪开关
	cb->tf_SMrate               = 31000;       //最大32767  tf的平滑率
	cb->rtf_post_thres          = 2048;   //判断baseline结构是否为语音的阈值,越大判定噪声范围越大

	// 波束增强模块选择
	cb->sup180rtf               = 40;           //让180°入射tf更新快一点，越大越快,为0则关闭，与bf3的开启与否没关系
	cb->grad_shift              = 0;  //bf波束宽度调节，越大波束越窄，可以为负数
	cb->frame_G_opt             = 0;    //帧级别低频范围，用来修正波束宽度，

	cb->bfrein2_en              = 0;    //就是一个用tf后数据做的后滤波，和bf1，bf3不影响
	cb->bf2_gainfloor           = 20000;   //bf2点级别，双上支路使用频段，必须大于bfrein2_len，为0时bfrein2_len也必为0，最大255,会有分层，主要是上之路选了更小的幅度

	cb->bfrein_en			    = 0;//if set "1", the "cb->bfrein3_en" must be "0". baseline2的情况下没有bf1
	cb->b_frein_floor		    = 19666;

	cb->bfrein3_en		        = xcfg_cb.bt_dmdnn_bfrein3_en;//if set "1", the "cb->bfrein_en" must be "0".
	cb->bfrein3_intensity       = 1024;  //噪声估计强度，q10越大去噪越强最大不超过u16
	cb->sup180                  = 20;   //Q8//如果关掉bf3或者linear_en任意一个，sup180都失效，为0则关闭，越大抑制越大,越大180°方向噪声谱能量越大
	cb->bfrein3_gainfloor		= 0;  //波束增强模块gain的floor，越大floor越小，底噪越小
	cb->bfrein3_freq_sm         = 0;    //频点级别bf3mask平滑率，为0则与dmask挂钩

	//整形
	cb->high_tf_Llim            = 130;  //大于这个频率的tf用的gpost和平滑率略有不同 255为关闭
	cb->high_tf_rate            = 30000;
	cb->high_gpost_appd         = 5000;
	cb->after_tf_norm           = 324;    //1024 q10,越小谐波幅度可达到越高，但风噪有可能会突变
	cb->wind_pick_mode          = 1;     //防止风噪放大情况，如果不为0则能量最大值会加以限制，2为选取f1f2最小值作为界限，1为最大值作为界限
	cb->wind_pick_len           = 255;
	cb->phase_to_w              = 0;  //风噪条件下，如果为0则最终相位为糅合，1为使用talk相位，2为使用ff相位， 3则使用自适应相位
	cb->phase_to_nw             = 0;  //非风噪条件下，如果为0则最终相位为糅合，1为使用talk相位，2为使用ff相位， 3则使用自适应相位
	cb->phase_to_len            = 0;
	cb->gcoh_gain               = 0;      //为0则关闭风噪低频压制模式， q10，太小了会导致压制过度，越大低频谐波越多,作用在ai的gain上面

	// AI参数
	cb->prior_opt_ada_en	    = 1;
	cb->noise_ps_rate           = 1;
	cb->music_lev			    = 11;
	cb->vad_en					= 0;
	cb->vad_hard_thres			= 3000;
	cb->overdrive				= 32768;
	cb->hi_fre_en 			    = 0;
	cb->gain_assign			    = xcfg_cb.bt_dmdnn_gain_assign;
	cb->sin_gain_post_en	    = xcfg_cb.bt_dmdnn_sin_gain_post_en;
	cb->sin_dnn_en				= 1;   //nn的sin化
	cb->sin_gain_post_len_f	    = 0;  //最终gain的sin化
	cb->enlarge_v			    = 1;//1 or 2 or 3
	cb->mask_floor			    = xcfg_cb.bt_dmdnn_mask_floor;
	cb->mask_floor_hi		    = 160;
	cb->low_fre_range           = 11; //

	cb->prior_opt_idx           = 3;
	cb->sp_thres				= 6000;
	cb->smooth_en				= 1;
	cb->spp_dnn_max_en		    = 1;
	cb->gain_hard_thres		    = 32767;

	//双麦自定义NPU的ram
    npu_ram_init(dmdnn_npu_code_buf, sizeof(dmdnn_npu_code_buf),
                 dmdnn_npu_weight_buf, sizeof(dmdnn_npu_weight_buf),
                 dmdnn_npu_ram0_buf, sizeof(dmdnn_npu_ram0_buf),
                 dmdnn_npu_ram1_buf, sizeof(dmdnn_npu_ram1_buf));

    bt_dmdnn_plus_init(&dmdnn_plus_cb);

    if(xcfg_cb.micr_phase_en == 1){
        cfg_micr_phase_en = 1;
    }

    *sysclk = *sysclk < SYS_160M ? SYS_160M : *sysclk;
}
#endif

#if BT_SCO_LDMIC_AI_EN
void bt_sco_ldmdnn_init(u8 *sysclk, nr_cb_t *nr)
{
    if (!xcfg_cb.bt_ldmdnn_en) {  //配置上面的DMNS双麦降噪功能未打开
        printf("LDMDNN xcfg init warning!\n");
    }
	memset(&ldmdnn_cb, 0, sizeof(ldmdnn_cb_t));
	nr->nr_type             = NR_TYPE_DMIC_AI;
	ldmdnn_cb_t *cb = &ldmdnn_cb;

	//辅助参数
    cb->param_printf            = 1;
	cb->ai_postF_en             = 1;

	//基本参数
    cb->distance                = xcfg_cb.bt_ldmdnn_distance;

	//baseline参数
	cb->comp_mic_fre_L          = 0;
	cb->comp_mic_fre_H          = 256;
	cb->bf_choose			    = 1;

	//入射角度估计
	cb->Ftrust                  = 54;   //用前多少个点来确定入射角 不能超过FTRUST，不能小于21

	//TF参数
	cb->tf_en				    = 1;
	cb->tf_len				    = 256; //smart: range:1-140   zoom:1:256
	cb->tf_norm_en			    = 0;
	cb->tf_norm_only_en		    = 0;
	cb->lowF_change_en		    = 25;   //不能超过FTRUST，低频谐波强化参数，如果tf导致低频谐波损失较多，则使用上支路强化
	cb->protect_Agl			    = 50;    //越大保护角越大，255时相当于180°128相当于90°，超出保护角tf模会拉小

	//波束增强参数
	cb->huawu_en                = xcfg_cb.bt_ldmdnn_huawu_en;
	cb->opt_limt                = 10000; //话务模式的调节参数，表示通道一瞬时能量要减去多少的f2，不要太高10000
	cb->huawu_floor_gain        = 6000;
	cb->huawu_ceil_gain         = 52768;
	cb->frame_gain_f            = 15;   //帧级别bf增强的置信频段,设为0即关掉
	cb->counter_en              = 1;   //只有当frame_gain_f大于0时才有效
	cb->counter_lim             = 20;  //如果连续lim个帧都是非目标方向则判断此时没有说话
	cb->counter_substep         = 5000;  //没有说话时增益减小量
	cb->gain_used               = 200;
	cb->gain_sm                 = 26384;

	//风噪参数
	cb->wind_len_used           = 40;  //要小于 WIND_LEN 66, 会影响低频谐波，如果要关掉就要
	cb->wind_sm_len             = 40;   //不能大于wind_len_used
	cb->wind_sig_choose		    = 1;//0时代表副mic受风小  1代表主mic受风小
	cb->wind_state_lim          = 20000;
	cb->wind_sup_floor          = 25000;
	cb->wind_sup_open           = 1;
	cb->wind_or_en			    = 1;
	cb->wind_assign             = 1024;  // q10通道1的缩放倍数，与通道二对齐方便计算风噪

	//单麦模式
	cb->single_mic_en			= 0;
	cb->single_mic_gain			= 0;

	//AI参数
	cb->prior_opt_ada_en	    = 1;
	cb->noise_ps_rate           = 1;
	cb->music_lev			    = 11;
	cb->vad_en					= 0;
	cb->vad_hard_thres			= 3000;
	cb->overdrive				= 32768;
	cb->hi_fre_en 			    = 0;
	cb->gain_assign			    = xcfg_cb.bt_ldmdnn_gain_assign;
	cb->sin_gain_post_en	    = xcfg_cb.bt_ldmdnn_sin_gain_post_en;
	cb->sin_dnn_en				= 1;   //nn的sin化
	cb->sin_gain_post_len_f	    = 0;  //最终gain的sin化
	cb->enlarge_v			    = 1;//1 or 2 or 3
	cb->mask_floor			    = xcfg_cb.bt_ldmdnn_mask_floor;
	cb->mask_floor_hi		    = 160;
	cb->low_fre_range           = 11; //

	cb->prior_opt_idx           = 3;
	cb->sp_thres				= 6000;
	cb->smooth_en				= 1;
	cb->spp_dnn_max_en		    = 1;
	cb->gain_hard_thres		    = 32767;

    bt_ldmdnn_init(&ldmdnn_cb);

    if(xcfg_cb.micr_phase_en == 1){
        cfg_micr_phase_en = 1;
    }

    *sysclk = *sysclk < SYS_120M ? SYS_120M : *sysclk;
}
#endif

#if BT_SCO_FBDM_AI_EN
void bt_sco_fbdm_init(u8 *sysclk, nr_cb_t *nr)
{
    if (!xcfg_cb.bt_fbdm_en) {  //配置上面的耳夹（1+VPU）降噪功能未打开
        printf("FBDM xcfg init warning!\n");
    }
	memset(&fbdm_cb, 0, sizeof(fbdm_cb_t));
	nr->nr_type             = NR_TYPE_DMIC_AI;
	fbdm_cb_t *cb = &fbdm_cb;

    //辅助参数
	cb->param_printf            = 1;
	cb->ai_postF_en             = 1;
	cb->only_postfilter         = 0;       //1为前处理后的talk, 2为前处理后的ff 这个会在process函数内部跑
	cb->show_out                = 0;       //1为前处理后的talk, 2为前处理后的ff,3为去风噪后的通道1, 4为用来融合的2通道, 5为用来融合的1通道

	//前处理
	cb->mic1_gain_idx           = 10;
	cb->mic2_gain_idx           = 15;
	cb->f2_farfromf1_distance   = 0;       //给f2附加的相位落后距离，单位mm，可以为负，单独给f2附加一个相位落后
	cb->fb_ampcomp_len          = 40;      // 低频fb使用线性下降增益，0为关闭
	cb->fb_ampcomp_gain         = 5024;    // 最低频增益大小 q10  风噪下太大容易溢出
	cb->fb_tblcomp_en           = 1;       // 给fb添加额外的eq table

	// 风噪参数
	cb->de_x1x2_wind_en         = 1;       //打开则talk需要减去通过2通道求得的风噪
	cb->time_wind_smr           = 30084;   //风噪，线性化的通道间tf的平滑率
	cb->wind_len_used           = 125;     //风噪抑制以及判断使用范围  要求wind_len_used > fb_trust > low_wind_gain_len
	cb->wind_sup_open           = 1;       //

	//fb相关
	cb->low_wind_gain_len       = 0;
	cb->ta_wind_gain            = 22767;   //给通道1减去的风噪增益，越小1通道保留的谐波越多
	cb->fb_trust                = 48;      //骨导偏信范围,不能大于wind_used_len
	cb->time_ch_smr             = 31491;   //eq的时间维度平滑
	cb->freq_ch_smr             = 327;     //eq的频率维度平滑
	cb->fb_noise_gain           = 163840;   //计算风噪的rtf模大小上限 q15 越大1通道保留的谐波越多，应当设置让1通道刚好消掉风噪
	cb->gain_fb                 = 524;     //fb能量与外界能量匹配 Q10，越大最终结果包含fb越多

	//VAD
	cb->vad_len                 = 48;      //用来求vad的低频范围

	// AI参数
	cb->prior_opt_ada_en	    = 1;
	cb->noise_ps_rate           = 1;
	cb->music_lev			    = 11;
	cb->vad_en					= 0;
	cb->vad_hard_thres			= 3000;
	cb->overdrive				= 32768;
	cb->hi_fre_en 			    = 0;
	cb->gain_assign			    = 26666; //(-32767 ~32767)如果为正，则取aimask为floor，为负则取传统mask为floor，绝对值大小表示对传统部分的信任度
	cb->sin_gain_post_en	    = 1;
	cb->sin_dnn_en				= 1;   //nn的sin化
	cb->sin_gain_post_len_f	    = 0;  //最终gain的sin化
	cb->enlarge_v			    = 1;//1 or 2 or 3
	cb->mask_floor			    = xcfg_cb.bt_fbdm_mask_floor;
	cb->mask_floor_hi		    = 160;
	cb->low_fre_range           = 11; //

	cb->prior_opt_idx           = 3;
	cb->sp_thres				= 6000;
	cb->smooth_en				= 1;
	cb->spp_dnn_max_en		    = 0;
	cb->gain_hard_thres		    = 32767;

    bt_fbdm_init(&fbdm_cb);

    *sysclk = *sysclk < SYS_80M ? SYS_80M : *sysclk;
}
#endif

#if BT_SCO_FFDM_AI_EN
void bt_sco_ffdm_init(u8 *sysclk, nr_cb_t *nr)
{
    if (!xcfg_cb.bt_ffdm_en) {  //配置上面的耳夹（1+1）降噪功能未打开
        printf("FFDM xcfg init warning!\n");
    }
	memset(&ffdm_cb, 0, sizeof(ffdm_cb_t));
	nr->nr_type             = NR_TYPE_DMIC_AI;

	ffdm_cb.param_printf                = 0;
	ffdm_cb.noise_ps_rate               = 1;
	ffdm_cb.prior_opt_idx	            = 3;
	ffdm_cb.prior_opt_ada_en	        = 1;

	ffdm_cb.low_fre_range               = 1;
	ffdm_cb.low_fre_range0              = 0;

	ffdm_cb.mask_floor			        = xcfg_cb.bt_ffdm_mask_floor;
	ffdm_cb.mask_floor_wind		        = xcfg_cb.bt_ffdm_wind_mask_floor;
	ffdm_cb.noise_ceil			        = 0;
	ffdm_cb.music_lev			        = 11;
	ffdm_cb.gain_expand			        = 1024;
	ffdm_cb.nn_only				        = 0;
	ffdm_cb.nn_only_len			        = 16;

	ffdm_cb.gain_assign			        = 26666;
	ffdm_cb.sin_gain_post_en	        = 0;
	ffdm_cb.sin_gain_post_len	        = 84;
	ffdm_cb.sin_gain_post_len_f	        = 256;
	ffdm_cb.spp_thr			            = 6000;
	ffdm_cb.spp_ffdm_max_en		        = 1;
	ffdm_cb.gain_hard_thres		        = 32767;
	ffdm_cb.sin_hard_thres		        = 32767;
	ffdm_cb.sin_gain_post_len_wind	    = 3;

	ffdm_cb.wind_len_used			    = 256;
	ffdm_cb.Gcoh_lim				    = 10000;
	ffdm_cb.wind_state_lim			    = 25000;
	ffdm_cb.wind_chg_thr			    = 10000; //多大风开始进融合
	ffdm_cb.wind_alluse_thr			    = 160000; //多大风开始全部用风小的mic，不再融合
	ffdm_cb.mix_fre_len				    = 195;//range:3-196
	ffdm_cb.wind_vaild_len			    = 43;
	ffdm_cb.wind_vaild_end			    = 313;
	ffdm_cb.wind_or_en				    = 0;
	ffdm_cb.low_windstate_len		    = 40;
	ffdm_cb.low_windstate_gain          = 1024;
	ffdm_cb.alluse_en				    = 1;
	ffdm_cb.phase_alluse_en			    = 0;
	ffdm_cb.wind_sm_factor			    = 0;
	ffdm_cb.wind_all_or_and			    = 1;
	ffdm_cb.wind_gain_sin_en		    = 1;

	ffdm_cb.single_mic_en			    = 0;
	ffdm_cb.single_mic_choose		    = 1;

    bt_ffdm_init(&ffdm_cb);

    if(xcfg_cb.micr_phase_en == 1){
        cfg_micr_phase_en = 1;
    }

    *sysclk = *sysclk < SYS_80M ? SYS_80M : *sysclk;
}
#endif

#if BT_SCO_FFDM_AI_PLUS_EN
void bt_sco_ffdm_plus_init(u8 *sysclk, nr_cb_t *nr)
{
    if (!xcfg_cb.bt_ffdm_plus_en) {  //配置上面的耳夹（1+1）降噪功能未打开
        printf("FFDM xcfg init warning!\n");
    }
	memset(&ffdm_plus_cb, 0, sizeof(ffdm_plus_cb_t));
	nr->nr_type             = NR_TYPE_DMIC_AI;
	ffdm_plus_cb_t * cb = &ffdm_plus_cb;

	cb->overdrive			= 32768;
	cb->distance            = xcfg_cb.bt_ffdm_plus_distance;
	cb->denoiseBound		= xcfg_cb.bt_ffdm_plus_denoisebound;
	cb->denoiseBound_wind   = xcfg_cb.bt_ffdm_plus_wind_denoisebound;

	cb->smooth_en			= 1;
	cb->modelUpdatePars0	= 2;
	cb->prior_opt_idx		= 10;
	cb->prior_opt_ada_en	= 1;

	cb->sin_dnn_en			= 1;
	cb->sin_dnn_wind_en		= 1;
	cb->sin_all_en			= 0;
	cb->sin_all_len			= 0;

	cb->low_noise_range		= 1;
	cb->spp_fre_p			= 6000;
	cb->spp_fre_p_wind		= 3000;
	cb->spp_fre_len			= 16;
	//cb->high_gain_len       = 32;
	cb->music_lev			= 16;
	cb->prev_noise_len		= 11;
	cb->gain_assign			= 19666;
	cb->gain_assign_wind	= 16666;
	cb->hi_gain_mode		= 0;
	cb->spp_dnn_max_en		= 1;
	cb->gain_hard_thres	    = 32767;
	cb->vad_hard_thres	    = 3000;
	cb->vad_en				= 0;

	// ---------------wind related parameters----------------
	cb->mask_floor_wind		    = 1100;
	cb->sin_gain_post_len_wind	= 3;
	cb->Gcoh_lim			    = 10000;
	cb->wind_state_lim			= 25000;
	cb->wind_chg_thr		    = 10000; //多大风开始进融合
	cb->wind_alluse_thr			= 60000; //多大风开始全部用风小的mic，不再融合
	cb->mix_fre_len				= 195;//range:3-196
	cb->wind_vaild_len			= 43;
	cb->wind_vaild_end			= 313;
	cb->wind_or_en				= 0;
	cb->low_windstate_len		= 40;
	cb->low_windstate_gain      = 1024;
	cb->alluse_en				= 1;
	cb->phase_alluse_en			= 0;
	cb->wind_sm_factor			= 0;
	cb->wind_all_or_and			= 1;
	cb->wind_gain_sin_en		= 1;
	// -----------------------------------------------

	cb->single_mic_en			= 0;
	cb->single_mic_choose		= 1;

    bt_ffdm_plus_init(&ffdm_plus_cb);

    if(xcfg_cb.micr_phase_en == 1){
        cfg_micr_phase_en = 1;
    }

    *sysclk = *sysclk < SYS_60M ? SYS_60M : *sysclk;
}
#endif

#if BT_SCO_FFDM_AI_PRO_EN
void bt_sco_ffdm_pro_init(u8 *sysclk, nr_cb_t *nr)
{
    if (!xcfg_cb.bt_ffdm_pro_en) {  //配置上面的耳夹（1+1）降噪功能未打开
        printf("FFDM xcfg init warning!\n");
    }
	memset(&ffdm_pro_cb, 0, sizeof(ffdm_pro_cb_t));
	nr->nr_type             = NR_TYPE_DMIC_AI;

	ffdm_pro_cb.param_printf           	= 0;
	ffdm_pro_cb.distance                = xcfg_cb.bt_ffdm_pro_distance;
	ffdm_pro_cb.gain_floor              = xcfg_cb.bt_ffdm_pro_gain_floor;
    ffdm_pro_cb.noise_ps_rate			= 1;
	ffdm_pro_cb.prior_opt_idx			= 10;
	ffdm_pro_cb.prior_opt_ada_en        = 1;
	ffdm_pro_cb.low_fre_range			= 15;
	ffdm_pro_cb.music_lev				= 11;
	ffdm_pro_cb.nn_only					= 0;
	ffdm_pro_cb.nn_only_len				= 16;
	ffdm_pro_cb.gain_assign				= 16666;
	ffdm_pro_cb.sin_gain_post_en        = 0;
	ffdm_pro_cb.sin_gain_post_len		= 128;
	ffdm_pro_cb.sin_gain_post_len_f		= 256;
	ffdm_pro_cb.wind_len_used			= 256;
	ffdm_pro_cb.Gcoh_lim                = 10000;
	ffdm_pro_cb.wind_state_lim			= 25000;
	ffdm_pro_cb.wind_chg_thr            = 10000; //多大风开始进融合
	ffdm_pro_cb.wind_alluse_thr			= 180000; //多大风开始全部用风小的mic，不再融合
	ffdm_pro_cb.mix_fre_len				= 195;//range:3-196
	ffdm_pro_cb.wind_vaild_len			= 43;
	ffdm_pro_cb.wind_vaild_end			= 313;
    ffdm_pro_cb.wind_or_en				= 0;
	ffdm_pro_cb.low_windstate_len		= 40;
	ffdm_pro_cb.low_windstate_gain      = 1024;
	ffdm_pro_cb.alluse_en				= 1;
	ffdm_pro_cb.phase_alluse_en			= 0;
	ffdm_pro_cb.wind_sm_factor			= 0;
	ffdm_pro_cb.wind_all_or_and			= 1;
	ffdm_pro_cb.wind_all_or_and			= 0;
	ffdm_pro_cb.wind_gain_sin_en		= 1;
	ffdm_pro_cb.single_mic_en			= 0;
	ffdm_pro_cb.single_mic_choose		= 1;

    bt_ffdm_pro_init(&ffdm_pro_cb);

    if(xcfg_cb.micr_phase_en == 1){
        cfg_micr_phase_en = 1;
    }

    *sysclk = *sysclk < SYS_160M ? SYS_160M : *sysclk;
}
#endif

void bt_sco_near_nr_dft_init(u8 *sysclk, nr_cb_t *nr)
{
    nr->nr_type     = NR_TYPE_NONE;
    *sysclk = *sysclk < SYS_48M ? SYS_48M : *sysclk;

#if BT_SCO_NR_EN
    nr->nr_type     = NR_TYPE_AINS;
    memset(&ains_cb, 0, sizeof(ains_cb_t));
    ains_cb.nt              = BT_SCO_NR_LEVEL;
    ains_cb.prior_opt_idx   = 10;
    ains_cb.ns_ps_rate		= 1;
    ains_cb.trumpet_en		= 0;
	ains_cb.nt_post         = 0;    //0-6 >0才起效 0为不开gain指数化 开的话默认为3
	ains_cb.exp_range	    = 90;
	bt_ains_init(&ains_cb);
#endif
}

#if BT_SCO_SMIC_AI_EN
void bt_sco_dnn_init(u8 *sysclk, nr_cb_t *nr)
{
    if (!xcfg_cb.bt_dnn_en) {
        printf("DNN xcfg init warning!\n");
        return;
    }
    nr->nr_type = NR_TYPE_SMIC_AI;
    memset(&dnn_cb, 0, sizeof(dnn_cb_t));
    dnn_cb_t *cb = &dnn_cb;

	cb->param_printf           = 0;
	cb->prior_opt_idx	       = 3;
	cb->prior_opt_ada_en	   = 1;
	cb->low_fre_range          = 1;
	cb->low_fre_range0         = 0;
	cb->mask_floor			   = xcfg_cb.bt_dnn_mask_floor;
	cb->mask_floor_wind		   = 300;
	cb->noise_ceil			   = 0;
	cb->music_lev			   = 11;
	cb->gain_expand			   = 1024;
	cb->nn_only				   = 0;
	cb->nn_only_len			   = 16;
	cb->gain_assign			   = 26666;
	cb->gain_assign_wind	   = 16666;
	cb->sin_gain_post_en	   = 0;
	cb->sin_gain_post_len	   = 84;
	cb->sin_gain_post_len_wind = 2;
	cb->sin_gain_post_len_f	   = 256;
	cb->spp_thr				   = 6000;
	cb->spp_thr_wind		   = 3000;
	cb->wind_en		           = 0;
	cb->spp_dnn_max_en		   = 1;
	cb->gain_hard_thres		   = 32767;
	cb->sin_hard_thres		   = 32767;

	bt_dnn_init(&dnn_cb);
    *sysclk = *sysclk < SYS_48M ? SYS_48M : *sysclk;
}
#endif

#if BT_SCO_SMIC_AI_PLUS_EN
void bt_sco_dnn_plus_init(u8 *sysclk, nr_cb_t *nr)
{
    if (!xcfg_cb.bt_dnn_plus_en) {
        printf("DNN xcfg init warning!\n");
        return;
    }
    nr->nr_type = NR_TYPE_SMIC_AI;
    memset(&dnn_plus_cb, 0, sizeof(dnn_plus_cb_t));
    dnn_plus_cb_t *cb = &dnn_plus_cb;

	cb->param_printf		= 0;
	cb->overdrive			= 32768;

	cb->denoiseBound		= xcfg_cb.bt_dnn_plus_denoisebound;
	cb->denoiseBound_wind   = xcfg_cb.bt_dnn_plus_wind_denoisebound;

	cb->smooth_en			= 1;
	cb->modelUpdatePars0	= 2;
	cb->prior_opt_idx		= 10;
	cb->prior_opt_ada_en	= 1;

	cb->sin_dnn_en			= 1;
	cb->sin_dnn_wind_en		= 1;
	cb->sin_all_en			= 0;
	cb->sin_all_len			= 0;

	cb->low_noise_range		= 1;
	cb->spp_fre_p			= 6000;
	cb->spp_fre_p_wind		= 3000;
	cb->spp_fre_len			= 16;
	//cb->high_gain_len       = 32;
	cb->music_lev			= 16;
	cb->prev_noise_len		= 11;
	cb->gain_assign			= 19666;
	cb->gain_assign_wind	= 16666;
	cb->hi_gain_mode		= 0;
	cb->wind_en				= 0;
	cb->spp_dnn_max_en		= 1;
	cb->gain_hard_thres	    = 32767;
	cb->vad_hard_thres	    = 3000;
	cb->vad_en				= 0;

	bt_dnn_plus_init(&dnn_plus_cb);
    *sysclk = *sysclk < SYS_60M ? SYS_60M : *sysclk;
}
#endif

#if BT_SCO_SMIC_AI_PRO_EN
void bt_sco_dnn_pro_init(u8 *sysclk, nr_cb_t *nr)
{
    if (!xcfg_cb.bt_dnn_pro_en) {
        printf("DNN_PRO xcfg init warning!\n");
        return;
    }
    nr->nr_type = NR_TYPE_SMIC_PRO_AI;
    memset(&dnn_pro_cb, 0, sizeof(dnn_pro_cb_t));

	dnn_pro_cb.param_printf           	= 0;
	dnn_pro_cb.gain_floor          	    = xcfg_cb.bt_dnn_pro_gain_floor;
//	dnn_pro_cb.nt_post                	= 0;
//	dnn_pro_cb.exp_range_H			   	= 1;
//	dnn_pro_cb.exp_range_L			   	= 0;
	dnn_pro_cb.noise_ps_rate          	= 1;
	dnn_pro_cb.prior_opt_idx	       	= 10;
	dnn_pro_cb.prior_opt_ada_en	   		= 1;
//	dnn_pro_cb.wind_level			   	= 0;
//	dnn_pro_cb.wind_range			   	= 0;
	dnn_pro_cb.low_fre_range          	= 15;
	dnn_pro_cb.music_lev			   	= 11;
	dnn_pro_cb.nn_only				   	= 0;
	dnn_pro_cb.nn_only_len			   	= 16;
	dnn_pro_cb.gain_assign			   	= 16666;
	dnn_pro_cb.sin_gain_post_en	   		= 0;
	dnn_pro_cb.sin_gain_post_len	   	= 128;
	dnn_pro_cb.sin_gain_post_len_f	   	= 256;
	dnn_pro_cb.sp_thres					= 8000;

	bt_dnn_pro_init(&dnn_pro_cb);
    *sysclk = *sysclk < SYS_120M ? SYS_120M : *sysclk;
}
#endif

#if BT_SCO_AIAEC_DNN_EN
void bt_sco_aiaec_dnn_init(u8 *sysclk, nr_cb_t *nr)
{
    if (!xcfg_cb.bt_dnn_en) {
        printf("DNN xcfg init warning!\n");
        return;
    }
    nr->nr_type = NR_TYPE_SMIC_AIAEC;
    memset(&aiaec_dnn_cb, 0, sizeof(dnn_aec_ns_cb_t));

	aiaec_dnn_cb.param_printf           	= 0;
//	aiaec_dnn_cb.exp_range_H			   	= 1;
//	aiaec_dnn_cb.exp_range_L			   	= 0;
	aiaec_dnn_cb.noise_ps_rate          	= 1;
	aiaec_dnn_cb.prior_opt_idx	       	    = 10;
	aiaec_dnn_cb.prior_opt_ada_en           = 1;
	aiaec_dnn_cb.wind_level			   	    = 0;
	aiaec_dnn_cb.wind_range			   	    = 0;
	aiaec_dnn_cb.low_fre_range          	= 15;
	aiaec_dnn_cb.mask_floor			   	    = 600;
//	aiaec_dnn_cb.mask_floor_r		   		= 0;
	aiaec_dnn_cb.music_lev			   	    = 11;
//	aiaec_dnn_cb.gain_expand			   	= 1024;
	aiaec_dnn_cb.nn_only				   	= 0;
	aiaec_dnn_cb.nn_only_len			   	= 16;
	aiaec_dnn_cb.gain_assign                = 16666;
	aiaec_dnn_cb.sin_gain_post_en           = 0;
	aiaec_dnn_cb.sin_gain_post_len          = 128;
	aiaec_dnn_cb.sin_gain_post_len_f        = 0;
    aiaec_dnn_cb.gamma                      = 27852;
	aiaec_dnn_cb.nlp_en                     = 1;
	aiaec_dnn_cb.nlp_level                  = 3;
    aiaec_dnn_cb.smooth_en				    = 1;
    aiaec_dnn_cb.far_post_thr				= 1024;         //Q8
    aiaec_dnn_cb.dtd_post_thr				= 80000000;     //Q15
    aiaec_dnn_cb.echo_gain_floor			= 100;
    aiaec_dnn_cb.dtd_smooth				    = 29491;
	aiaec_dnn_cb.single_floor				= 0;
	aiaec_dnn_cb.gain_assign_nlp		    = 16000;
	aiaec_dnn_cb.gain_st_thr		        = 12000;
	aiaec_dnn_cb.intensity					= 1;
	aiaec_dnn_cb.aec_gain_db				= 6;            //AEC增益 0-30（放大0到30db）
	aiaec_dnn_cb.nlms_en					= 0;
	aiaec_dnn_cb.nlms_len					= 0;
	nr->aiaec_pinknoise_en                  = BT_SCO_AIAEC_PINK_NOISE_EN;

    bt_aiaec_dnn_init(&aiaec_dnn_cb);
    *sysclk = *sysclk < SYS_60M ? SYS_60M : *sysclk;
}
#endif

#if BT_SCO_DMIC_AIAEC_EN
void bt_sco_aiaec_dmdnn_init(u8 *sysclk, nr_cb_t *nr)
{
    if (!xcfg_cb.bt_dmns_en) {
        printf("DMDNN xcfg init warning!\n");
    }
    nr->nr_type = NR_TYPE_DMIC_AIAEC;
    memset(&aiaec_dmdnn_cb, 0, sizeof(dmdnn_aiaec_cb_t));
    dmdnn_aiaec_cb_t *cb = &aiaec_dmdnn_cb;

	cb->param_printf            = 0;
	cb->ai_postF_en             = 1;
	cb->show_out                = 0;

	//基本参数
	cb->distance                = xcfg_cb.bt_dmns_distance;

	//线性相位差参数
	cb->linear_en               = 1;  //开关，关掉的话highFcanc_256_to， sup180rtf，sup180都不起作用
	cb->linear_len              = 150;
	cb->linear_level            = 5;       //线性相位差线性度，越大越线性
	cb->linear_gain             = 0;   //线性相位差补偿使用程度gain调节,如果为0则增益挂白噪大小，如果不为0则为定值
	cb->grad_mu                 = 327;     //grad学习率，越小越慢，不能超过400

	// 风噪参数
	cb->wind_sig_choose		    = 1;     //0时代表副mic受风小  1代表主mic受风小
	cb->atf_smr                 = 30084;  //风噪，线性化的通道间tf的平滑率
	cb->wind_len_used           = 40;    //风噪抑制以及判断使用范围66
	cb->wind_sup_open           = 1;     //是否打开风噪抑制，风噪抑制是加在baseline上的，而非风噪会进入tf
	cb->wind_state_lim          = 25000; //风噪判断的阈值，越大判断风噪范围越大，即使没打开风噪抑制也需要判断是否是风噪
	cb->low_windstate_len       = 10;     //低频的风噪判断阈值范围
	cb->low_windstate_gain      = 1024;   //低频的风噪判断阈值增益
	cb->wind_or_en			    = 1;     //风噪判断的模式，1表示判断为风噪的范围更大
	cb->wind_sup_floor          = 23000; //风噪抑制floor
	cb->Gcoh_thr			    = 13666;
	cb->Gcoh_sum_thr		    = 9666;
	cb->wind_pick_mode          = 2;     //防止风噪放大情况，如果不为0则能量最大值会加以限制，2为选取f1f2最小值作为界限，1为最大值作为界限
	cb->after_tf_norm           = 324;    //1024 q10,越小谐波幅度可达到越高，但风噪有可能会突变
	cb->gcoh_gain               = 0;      //为0则关闭风噪低频压制模式， q10，太小了会导致压制过度，越大低频谐波越多,作用在ai的gain上面

	cb->white_detect            = 32767;   //白噪启动（检测）阈值，目标信号是噪声的倍数,越大white范围越小越严格
	cb->white_nomal_scale       = 4;       //白噪归一化尺度，越大白噪强度越小（但是会导致baseline相位差线性度削弱）,太大了会导致线性相位补偿效果弱
	cb->highFcanc_256_to        = 0;    //最大255，若检测声音方向是180°，高频白噪屏蔽，为255则关闭
	cb->all_smr                 = 26635;    //全额补偿平滑系数 X_AMAM_sm_w[i] X_BMBM_sm_w[i],对white形状很关键,当white_type_len使用gain3_save的时候这个无效
	cb->white_type_len		    = 0;    //使用gain3_save作为white判断的低频范围，低于这个值的频段相位线性会变弱波束也会变差

	// baseline参数
	cb->comp_mic_fre_L          = 0;
	cb->comp_mic_fre_H          = 255;     //幅度补偿增益上限
	cb->opt_limit               = 32767;   //波束后滤波下之路最大增益，越大baseline输出被挖掉的下之路越多
	cb->bf_choose			    = 1;       //baseline的波叔形状选择
	cb->adp_smr                 = 26635;    //自适应补偿平滑系数 X_BMBM_sm[i] X_AMAM_sm[i]，X_BMBM_sm也是bf3噪声谱的重要判据，会影响baseline结果，越小越锐利，
	                                        // 降噪越好，但有可能杀谐波

	//RTF参数
	cb->tf_en				    = 1;
	cb->tf_len				    = 256; //smart: range:1-140   zoom:1:256
	cb->tf_norm_en			    = 1;
	cb->tf_norm_only_en		    = 0;
	cb->white_approach_shape    = 1;
	cb->v_white_en			    = 1;           //白噪开关
	cb->tf_SMrate               = 32000;       //最大32767  tf的平滑率
	cb->rtf_post_thres          = 2048;   //判断baseline结构是否为语音的阈值


	//相位贴合
	cb->phase_to_w              = 0;
	cb->phase_to_nw             = 0;  //非风噪条件下，如果为0则最终相位为糅合，1为使用talk相位，2为使用ff相位， 3则使用自适应相位

	// 波束增强模块选择
	cb->sup180rtf               = 40;           //让180°入射tf更新快一点，越大越快,为0则关闭，与bf3的开启与否没关系
	cb->grad_shift              = 0;  //bf波束宽度调节，越大波束越窄，可以为负数
	cb->frame_G_opt             = 0;    //帧级别低频范围，用来修正波束宽度，

	cb->bfrein2_en              = 0;    //就是一个用tf后数据做的后滤波，和bf1，bf3不影响
	cb->bf2_gainfloor           = 25000;   //bf2点级别，双上支路使用频段，必须大于bfrein2_len，为0时bfrein2_len也必为0，最大255,会有分层，主要是上之路选了更小的幅度
#if 0
	cb->all_comp_gainfloor      = 5000;
	cb->baseline_gainfloor      = 10000;
#endif

#if 1
	cb->bfrein_en			    = 0;//if set "1", the "cb->bfrein3_en" must be "0". baseline2的情况下没有bf1
	cb->b_frein_floor		    = 19666;

	cb->bfrein3_en		        = 0;//if set "1", the "cb->bfrein_en" must be "0".
	cb->bfrein3_intensity       = 1024;  //噪声估计强度，q10越大去噪越强最大不超过u16
	cb->sup180                  = 20;   //Q8//如果关掉bf3或者linear_en任意一个，sup180都失效，为0则关闭，越大抑制越大,越大180°方向噪声谱能量越大
	cb->bfrein3_ns		        = 3;  //波束增强模块gain的floor，越大floor越小，底噪越小
	cb->bfrein3_freq_sm         = 0;    //频点级别bf3mask平滑率，为0则与dmask挂钩
#endif

	//整形
	cb->high_tf_Llim            = 130;  //大于这个频率的tf用的gpost和平滑率略有不同 255为关闭
	cb->high_tf_rate            = 30000;
	cb->high_gpost_appd         = 5000;

	// AI参数
	cb->prior_opt_ada_en	    = 1;
	cb->noise_ps_rate           = 1;
	cb->music_lev			    = 11;
	cb->gain_expand			    = 1024;
	cb->nn_only				    = 0;
	cb->nn_only_len			    = 16;
	cb->hi_fre_en 			    = 0;
	cb->gain_assign			    = 26666;
	cb->sin_gain_post_en	    = 1;
	cb->sin_gain_post_len	    = 0;   //nn的sin化
	cb->sin_gain_post_len_f	    = 256;  //最终gain的sin化
	cb->enlarge_v			    = 1;//1 or 2 or 3
	cb->mask_floor			    = 500;
	cb->mask_floor_hi		    = 160;
	cb->low_fre_range           = 1; //
	//cb->low_fre_range0          = 0;
	//cb->low_fre_ns0_range	    = 16;//range:1-200
	cb->prior_opt_idx           = 3;

	cb->sp_thres				= 6000;
	cb->mic1_gain_idx           = 10;
	cb->mic2_gain_idx           = 10;
	cb->gamma                   = 27852;
	cb->nlp_en                  = 1;
	cb->far_post_thr		    = 1024;//Q8
	cb->dtd_post_thr		    = 80000000;//Q15
	cb->echo_gain_floor			= 100;
	cb->dtd_smooth			    = 29491;
	cb->single_floor		    = 0;
	cb->gain_assign_nlp			= 16000;
	cb->gain_st_thr				= 12000;
	cb->aec_gain_db				= 0;//AEC增益 0-30（放大0到30db）
	cb->refer_dfw				= 0;
	cb->nlms_en					= 0;
	cb->nlms_len				= 0;
    cb->nlp_level               = 0;
    cb->nlp_choose				= 0;//0代表主mic，1代表副mic
	cb->smooth_en				= 1;
	cb->index_lim				= 10000;
	cb->state_zero_en			= 1;
	cb->state_clr_en			= 1;
	cb->spp_dnn_max_en			= 0;
	cb->gain_hard_thres			= 19666;
	cb->no_nn_len				= 256;
	nr->aiaec_pinknoise_en                  = BT_SCO_AIAEC_PINK_NOISE_EN;

    bt_aiaec_dmdnn_init(&aiaec_dmdnn_cb);
    *sysclk = *sysclk < SYS_100M ? SYS_100M : *sysclk;
}
#endif

#if BT_SCO_NR_USER_SMIC_EN || BT_SCO_NR_USER_DMIC_EN
AT(.bt_voice.sco_nr.user)
void bt_nr_user_proc_do(s16 *mic1, s16 *mic2, nr_cb_t *nr_cb)
{
    //define your nr proc func here, and define nr_input by yourself

    //if you need aec ref signal, you can refer to ↓↓↓
//    if (!bt_sco_far_cache_read((u8*)&nr_input[nr_cb->nr_samples*2], nr_cb->nr_samples*2)) {
//        memset(&nr_input[nr_samples*2], 0, nr_samples * 2);
//    }
}

AT(.bt_voice.sco_nr.user)
void bt_nr_user_init(void *alg_cb, nr_cb_t *nr_cb)
{
    //define your nr init func here
    printf("nr user\n");
}

void bt_sco_nr_user_init(u8 *sysclk, nr_cb_t *nr)
{
    nr->nr_type = NR_TYPE_USER;

    *sysclk = *sysclk < SYS_60M ? SYS_60M : *sysclk;
}
#endif
