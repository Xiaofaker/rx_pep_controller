#!/bin/bash
IFACE=$1
while true; do
    tc qdisc change dev $IFACE root netem delay 300ms rate 20mbit
    sleep 20
    tc qdisc change dev $IFACE root netem delay 300ms rate 50mbit
    sleep 20
done
