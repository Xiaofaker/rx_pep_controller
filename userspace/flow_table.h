#pragma once
#include <stdint.h>

struct flow_snapshot {
    uint64_t bytes_acked;
    uint64_t last_bytes;
    uint64_t now_ts;
    uint64_t last_ts;
    double   bw_est;
    uint32_t srtt_us;
    int      has_target;
    double   target_rate;
    struct {
        uint32_t rwnd;
        uint32_t ack_delay_us;
    } ctrl;
};

void flow_table_update(void);
