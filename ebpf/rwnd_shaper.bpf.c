#include "vmlinux.h"
#include <bpf/bpf_helpers.h>
#include "common.h"

char LICENSE[] SEC("license") = "GPL";

struct {
    __uint(type, BPF_MAP_TYPE_HASH);
    __uint(max_entries, MAX_FLOWS);
    __type(key, struct flow_id);
    __type(value, struct flow_ctrl);
} flow_ctrl_map SEC(".maps");

SEC("sockops")
int rwnd_shaper(struct bpf_sock_ops *skops)
{
    if (skops->op != BPF_SOCK_OPS_TCP_RCV_SPACE)
        return 0;

    struct flow_id id = {
        .src_ip = skops->remote_ip4,
        .dst_ip = skops->local_ip4,
        .src_port = skops->remote_port,
        .dst_port = skops->local_port,
    };

    struct flow_ctrl *ctrl =
        bpf_map_lookup_elem(&flow_ctrl_map, &id);
    if (!ctrl)
        return 0;

    skops->reply = ctrl->rwnd;
    return 1;
}
