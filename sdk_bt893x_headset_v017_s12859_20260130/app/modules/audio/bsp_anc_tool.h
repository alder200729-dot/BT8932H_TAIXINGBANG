#ifndef __BSP_ANC_TOOL_H__
#define __BSP_ANC_TOOL_H__


typedef struct __attribute__((packed)) _tag_anc_tool_start_dump_cmd_buf_cb_t {
    u8  data_function;
    u16 data_time_limit;
    u32 data_type;
    u8  pcm_nch : 4;
    u8  pcm_bits : 4;
    u8  pcm_spr;
} anc_tool_start_dump_cmd_buf_cb_t;


void anc_tool_process(void);
bool bsp_anc_tool_rx_done(u8* rx_buf, u8 type);
void bsp_anc_tool_parse_cmd(void);
void anc_tool_spp_connect_callback(void);
void anc_tool_spp_disconnect_callback(void);

enum ANC_TOOL_TODO_FLAG {
    ANC_TOOL_TODO_SPP_DISCONNECT,
    ANC_TOOL_TODO_FB_MSC_SIMU_DATA_FULL,
};

#endif // __BSP_ANC_TOOL_H__
