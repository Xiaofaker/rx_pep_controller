#include "bandwidth_model.h"

double estimate_bw(struct flow_snapshot *f)
{
    double dt = (f->now_ts - f->last_ts) / 1e9;
    if (dt <= 0)
        return f->bw_est;

    double rate =
        (f->bytes_acked - f->last_bytes) * 8.0 / dt;

    f->bw_est = 0.8 * f->bw_est + 0.2 * rate;
    return f->bw_est;
}
