#include "vmlinux.h"
#include <bpf/bpf_helpers.h>
#include "common.h"

char LICENSE[] SEC("license") = "GPL";

struct {
    __uint(type, BPF_MAP_TYPE_HASH);
    __uint(max_entries, MAX_FLOWS);
    __type(key, struct flow_id);
    __type(value, struct flow_stats);
} flow_stats_map SEC(".maps");

SEC("tracepoint/tcp/tcp_ack")
int tp_tcp_ack(struct trace_event_raw_tcp_event_sk *ctx)
{
    struct sock *sk = (struct sock *)ctx->skaddr;
    struct flow_id id = {};
    struct flow_stats zero = {};
    struct flow_stats *st;

    bpf_probe_read_kernel(&id.src_ip, 4,
        &sk->__sk_common.skc_rcv_saddr);
    bpf_probe_read_kernel(&id.dst_ip, 4,
        &sk->__sk_common.skc_daddr);
    bpf_probe_read_kernel(&id.src_port, 2,
        &sk->__sk_common.skc_num);
    bpf_probe_read_kernel(&id.dst_port, 2,
        &sk->__sk_common.skc_dport);

    st = bpf_map_lookup_elem(&flow_stats_map, &id);
    if (!st) {
        bpf_map_update_elem(&flow_stats_map, &id, &zero, BPF_ANY);
        return 0;
    }

    st->bytes_acked += ctx->bytes_acked;
    st->last_ack_ts = bpf_ktime_get_ns();
    st->srtt_us = ctx->srtt_us;
    return 0;
}
