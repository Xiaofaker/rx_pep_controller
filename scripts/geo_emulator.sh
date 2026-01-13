#!/bin/bash
IFACE=$1
tc qdisc del dev $IFACE root 2>/dev/null
tc qdisc add dev $IFACE root netem delay 300ms rate 50mbit
