#!/usr/bin/env python3
"""
P13 Offline Oracle Placement Script
Computes per-residency future write counts over a ChampSim/DPC-4 LLC trace
to establish the theoretical upper bound (Oracle Gap) for 2/16 SRAM ways.
"""
import csv
from collections import defaultdict

NUM_SETS = 64
TOTAL_WAYS = 16
SRAM_WAYS = 2

def compute_oracle_decisions(trace_csv_path: str):
    with open(trace_csv_path, newline="") as f:
        events = list(csv.DictReader(f))

    by_set = defaultdict(list)
    for idx, row in enumerate(events):
        line_addr = int(row["addr"], 16) >> 6
        set_idx = line_addr % NUM_SETS
        tag = line_addr // NUM_SETS
        by_set[set_idx].append((idx, tag, row["op"].upper() == "W"))

    future_writes = [0] * len(events)
    for set_idx, seq in by_set.items():
        for pos, (idx, target_tag, _) in enumerate(seq):
            writes = 0
            distinct_others = set()
            for _, tag_j, is_write_j in seq[pos + 1:]:
                if tag_j == target_tag:
                    if is_write_j:
                        writes += 1
                else:
                    distinct_others.add(tag_j)
                    if len(distinct_others) >= TOTAL_WAYS:
                        break
            future_writes[idx] = writes
    return future_writes
