#include "controller.h"

void compute_ctrl(struct flow_snapshot *f)
{
    double target = f->has_target ?
        f->target_rate : f->bw_est;

    if (f->srtt_us > 600000)
        target *= 0.85;

    f->ctrl.rwnd =
        (uint32_t)(target * f->srtt_us / 8.0);

    if (f->ctrl.rwnd < 4096)
        f->ctrl.rwnd = 4096;

    f->ctrl.ack_delay_us =
        (uint32_t)(1500.0 * 8 * 1e6 / target);
}
