#include "vmlinux.h"
#include <bpf/bpf_helpers.h>
#include <bpf/bpf_endian.h>
#include "common.h"

char LICENSE[] SEC("license") = "GPL";

struct {
    __uint(type, BPF_MAP_TYPE_HASH);
    __uint(max_entries, MAX_FLOWS);
    __type(key, struct flow_id);
    __type(value, struct flow_ctrl);
} flow_ctrl_map SEC(".maps");

struct {
    __uint(type, BPF_MAP_TYPE_HASH);
    __uint(max_entries, MAX_FLOWS);
    __type(key, struct flow_id);
    __type(value, __u64);
} last_ack_ts_map SEC(".maps");

SEC("tc")
int ack_pacer(struct __sk_buff *skb)
{
    void *data = (void *)(long)skb->data;
    void *end  = (void *)(long)skb->data_end;

    struct ethhdr *eth = data;
    if ((void *)(eth + 1) > end)
        return TC_ACT_OK;

    if (eth->h_proto != bpf_htons(ETH_P_IP))
        return TC_ACT_OK;

    struct iphdr *ip = data + sizeof(*eth);
    if ((void *)(ip + 1) > end || ip->protocol != IPPROTO_TCP)
        return TC_ACT_OK;

    struct tcphdr *tcp = (void *)ip + ip->ihl * 4;
    if ((void *)(tcp + 1) > end)
        return TC_ACT_OK;

    if (!tcp->ack || tcp->syn || tcp->fin || tcp->rst)
        return TC_ACT_OK;

    struct flow_id id = {
        .src_ip = ip->saddr,
        .dst_ip = ip->daddr,
        .src_port = tcp->source,
        .dst_port = tcp->dest,
    };

    struct flow_ctrl *ctrl =
        bpf_map_lookup_elem(&flow_ctrl_map, &id);
    if (!ctrl || ctrl->ack_delay_us == 0)
        return TC_ACT_OK;

    __u64 now = bpf_ktime_get_ns();
    __u64 *last = bpf_map_lookup_elem(&last_ack_ts_map, &id);

    if (!last) {
        bpf_map_update_elem(&last_ack_ts_map, &id, &now, BPF_ANY);
        return TC_ACT_OK;
    }

    if (now < *last + ctrl->ack_delay_us * 1000ULL)
        return TC_ACT_SHOT;

    *last = now;
    return TC_ACT_OK;
}
