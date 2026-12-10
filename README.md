# hybrid-llc-p13

# P13 | Fill-Time Placement in a Hybrid SRAM and NVM Last-Level Cache

**Track:** C. NVM Last-Level Cache (NVSim)  
**Tags:** `ChampSim` · `hybrid LLC` · `write-reuse prediction` · `NVSim` · `DPC-4`  
**Target Venues:** ICCD · DATE · Journal of Systems Architecture

---

## Problem Statement
A hybrid Last-Level Cache (LLC) keeps a small SRAM region for write-hot cache lines and a large Non-Volatile Memory (NVM) region for the rest. Deciding where a cache line goes at **fill time** determines both access latency (IPC) and NVM write endurance (wear).

## Research Gap
Prior work proposed hybrid caches (Wu et al., ISCA 2009), dead-write prediction (DASCA, HPCA 2014), and intra-/inter-set write-variation management (i2WAP, HPCA 2013; Agarwal & Kapoor, IEEE TC 2019). Fill-time placement driven by **prefetch confidence** and **PC-signature write-reuse prediction** on **DPC-4 workloads** is evaluated and compared here against simple baselines and an offline clairvoyant oracle.

## Objectives
1. **Model a hybrid LLC** (e.g., 2 of 16 ways SRAM, 14 ways NVM) with NVSim-derived read/write latencies and write energy (`STT-MRAM`, `SOT-MRAM`, `PCRAM`, `ReRAM`).
2. **Implement three fill-time placement rules** plus baselines:
   - **Unmanaged Hybrid** (global LRU baseline)
   - **Rule 1 — Static Split:** Demand writes route to SRAM; reads and prefetches pin to NVM.
   - **Rule 2 — PC-Signature Write-Reuse Predictor:** SHiP-inspired 3-bit Signature History Counter Table (SHCT) trained on write hits and dead-write evictions.
   - **Rule 3 — Prefetch-Confidence Routing:** Routes high-confidence streaming prefetches directly to NVM with low insertion priority while reserving SRAM for write-hot demand lines.
   - **Conditional Migration:** Migrates NVM lines to SRAM on repeated writes only when estimated cycle savings exceed migration overhead (`nvmRead + sramWrite`).
   - **Offline Oracle:** Clairvoyant pass computing future write counts per residency window to measure the **Oracle Gap**.
3. **Report IPC, NVM write count, and a lifetime proxy** across DPC-4-style workloads against the unmanaged hybrid baseline and the offline oracle.

---

## Repository Structure
```text
hybrid-llc-p13/
├── index.html                  # Interactive P13 Web Workbench & Simulator
├── styles.css                  # Dark-mode research card & dashboard styling
├── src/
│   ├── data.js                 # P13 spec, NVSim presets, DPC-4 workload generators, DOIs
│   ├── simulator.js            # 16-way hybrid LLC engine, 5 policies, oracle, migration
│   ├── charts.js               # SVG Pareto, way-wear, and lifetime proxy charts
│   ├── exporters.js            # Generators for ChampSim, NVSim, Oracle, and CSV
│   └── app.js                  # Interactive UI controller
├── champsim/
│   └── hybrid_llc_placement.cc # ChampSim fill-time placement & migration hook
├── configs/
│   └── hybrid_llc_nvsim.cfg    # NVSim-derived hybrid LLC timing & energy parameters
├── scripts/
│   └── offline_oracle.py       # Offline clairvoyant future-write oracle script
└── results/
    └── results_p13.csv         # Exported benchmark metrics (IPC, NVM writes, lifetime proxy)
```

---

## Quick Start (Interactive Web Workbench)
No build tools or dependencies are required:
1. Download or clone this repository.
2. Double-click `index.html` (or run `python -m http.server 8765` and visit `http://localhost:8765`).
3. Use the tabs or bottom-right menu to switch between:
   - **P13 Specification** (project spec, DOI links, interactive `W1`–`W7-8` milestone tracker)
   - **Interactive Simulator** (16-way set visualizer showing per-line `tech_bit`, step-by-step trace controls, custom trace input)
   - **IPC & Oracle Benchmarks** (IPC vs. NVM Writes Pareto chart, 5-policy table, 5-workload DPC-4 sweep)
   - **GitHub & NVSim Artifacts** (export `hybrid_llc_placement.cc`, `hybrid_llc_nvsim.cfg`, `offline_oracle.py`, `results_p13.csv`)

---

## Lifetime-Proxy Assumptions
- **Uniform Cell Endurance:** All NVM cells within the bank share the nominal NVSim technology endurance ceiling (e.g., `1e12` for STT-MRAM, `1e8` for PCRAM).
- **Wear Proportional to NVM Line Writes:** Every fill write, hit write, or migration write into an NVM way consumes one wear unit (read-disturb and silent-store compression are excluded).
- **Intra-Set & Way Wear Weighting ($\alpha$):** Effective wear is modeled as $\alpha \cdot \text{MaxWayWrites} + (1 - \alpha) \cdot \text{AvgWayWrites}$ (default $\alpha = 0.70$), capturing worst-case way bottlenecking per i2WAP.
- **No Post-Fault Sparing:** Normalized to `Unmanaged Hybrid = 1.00x` without hardware ECC sparing or page-level remapping.

---

## Tools & External Repositories
- **ChampSim (DPC-4 fork):** https://github.com/CMU-SAFARI/ChampSim
- **DPC-4 Repository:** https://github.com/CMU-SAFARI/DPC4
- **NVSim:** https://github.com/SEAL-UCSB/NVSim

## References
1. Wu et al. (2009). *Hybrid cache architecture with disparate memory technologies*. ISCA. DOI: https://doi.org/10.1145/1555815.1555761
2. Ahn et al. (2014). *DASCA: Dead Write Prediction Assisted STT-RAM Cache Architecture*. HPCA. DOI: https://doi.org/10.1109/HPCA.2014.6835944
3. Wu et al. (2011). *SHiP: Signature-based Hit Predictor for High Performance Caching*. MICRO. DOI: https://doi.org/10.1145/2155620.2155671
4. Wang et al. (2013). *i2WAP: Improving non-volatile cache lifetime by reducing inter- and intra-set write variations*. HPCA. DOI: https://doi.org/10.1109/HPCA.2013.6522322
5. Agarwal & Kapoor (2019). *Improving the Lifetime of Non-Volatile Cache by Write Restriction*. IEEE TC. DOI: https://doi.org/10.1109/TC.2019.2892424
6. Prenat et al. (2016). *Ultra-Fast and High-Reliability SOT-MRAM: From Cache Replacement to Normally-Off Computing*. IEEE TMSCS. DOI: https://doi.org/10.1109/TMSCS.2015.2509963
7. Dong et al. (2012). *NVSim: A Circuit-Level Performance, Energy, and Area Model for Emerging Nonvolatile Memory*. IEEE TCAD. DOI: https://doi.org/10.1109/TCAD.2012.2185930
