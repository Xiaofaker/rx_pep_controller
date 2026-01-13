# rx-pep-controller

A receiver-side, PEP-independent control system for GEO satellite networks.

## Key Features
- No modification to PEP or satellite system
- Receiver-side only deployment
- ACK-driven bandwidth inference
- TCP receive window shaping
- ACK pacing (ACK thinning)
- eBPF + userspace control loop

## Requirements
- Linux kernel >= 5.10
- clang / llvm
- libbpf
- iperf3
- tc (iproute2)

## Build
```bash
make
Run
bash
复制代码
sudo ./scripts/setup.sh
sudo ./userspace/controller
Experiments
bash
复制代码
sudo ./scripts/geo_emulator.sh eth0
sudo ./scripts/run_iperf.sh <server-ip>
makefile
复制代码

---

# 二、Makefile

```makefile
CLANG ?= clang
BPFTOOL ?= bpftool
CC ?= gcc

CFLAGS = -O2 -Wall
BPF_CFLAGS = -O2 -g -target bpf

BPF_OBJS = \
    ebpf/flow_monitor.bpf.o \
    ebpf/rwnd_shaper.bpf.o \
    ebpf/ack_pacer.bpf.o

USER_OBJS = \
    userspace/main.o \
    userspace/ebpf_loader.o \
    userspace/flow_table.o \
    userspace/bandwidth_model.o \
    userspace/controller.o

all: $(BPF_OBJS) controller

ebpf/%.bpf.o: ebpf/%.bpf.c
	$(CLANG) $(BPF_CFLAGS) -c $< -o $@

controller: $(USER_OBJS)
	$(CC) $(CFLAGS) -o userspace/controller $^

clean:
	rm -f ebpf/*.o userspace/*.o userspace/controller