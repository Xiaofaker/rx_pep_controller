#ifndef __COMMON_H
#define __COMMON_H

#include <linux/types.h>

#define MAX_FLOWS 4096

struct flow_id {
    __u32 src_ip;
    __u32 dst_ip;
    __u16 src_port;
    __u16 dst_port;
};

struct flow_stats {
    __u64 bytes_acked;
    __u64 last_ack_ts;
    __u32 srtt_us;
};

struct flow_ctrl {
    __u32 rwnd;
    __u32 ack_delay_us;
};

#endif
