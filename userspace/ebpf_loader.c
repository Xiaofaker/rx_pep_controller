#include "ebpf_loader.h"
#include <stdio.h>
#include <stdlib.h>

int ebpf_load_all(void)
{
    system("bpftool prog loadall ebpf /sys/fs/bpf/rxpep");
    system("tc qdisc add dev lo clsact 2>/dev/null");
    system("tc filter add dev lo ingress bpf da obj ebpf/ack_pacer.bpf.o sec tc");
    return 0;
}

int ebpf_sync_ctrl(void)
{
    /* Placeholder: update BPF maps via bpftool or libbpf */
    return 0;
}
