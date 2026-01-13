#!/bin/bash
tc qdisc del dev lo clsact 2>/dev/null
rm -rf /sys/fs/bpf/rxpep
