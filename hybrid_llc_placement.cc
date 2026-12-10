// P13 Hybrid SRAM+NVM LLC Fill-Time Placement Policy for ChampSim (DPC-4)
// Config: 16 ways (2 SRAM + 14 NVM), STT-MRAM (NVSim 22nm)
// Per-line technology bit: tech_bit = 1 (SRAM), 0 (NVM)

#include "cache.h"
#include <array>
#include <cstdint>

namespace hybrid_llc_p13 {

constexpr uint32_t TOTAL_WAYS = 16;
constexpr uint32_t SRAM_WAYS  = 2;
constexpr uint32_t SHCT_SIZE  = 256;
constexpr uint8_t  SHCT_MAX   = 7;
constexpr uint8_t  SHCT_THRES = 4;
constexpr float    PF_CONF_TH = 0.65f;
constexpr uint32_t MIG_THRES  = 2;

// NVSim-derived latencies (cycles)
constexpr uint32_t SRAM_READ_LAT  = 12;
constexpr uint32_t SRAM_WRITE_LAT = 12;
constexpr uint32_t NVM_READ_LAT   = 18;
constexpr uint32_t NVM_WRITE_LAT  = 42;

enum class PlacementRule { UNMANAGED, STATIC_SPLIT, PC_WRITE_REUSE, PREFETCH_CONF };

struct LineMeta {
  bool     tech_bit = false; // true = SRAM, false = NVM
  uint32_t pc_sig = 0;
  uint32_t write_count = 0;
  uint32_t nvm_write_hits = 0;
  bool     is_prefetch = false;
};

static std::array<uint8_t, SHCT_SIZE> shct; // Initialized to SHCT_MAX / 2

inline uint32_t hash_pc(uint64_t pc) {
  uint64_t x = pc ^ (pc >> 16);
  return static_cast<uint32_t>((x * 0x45d9f3bULL) & (SHCT_SIZE - 1));
}

bool route_fill_to_sram(PlacementRule rule, uint64_t pc, bool is_write,
                        bool is_prefetch, float pf_conf) {
  const uint32_t sig = hash_pc(pc);
  const uint8_t conf = shct[sig];

  switch (rule) {
    case PlacementRule::STATIC_SPLIT:
      return is_write && !is_prefetch;
    case PlacementRule::PC_WRITE_REUSE:
      return conf >= SHCT_THRES;
    case PlacementRule::PREFETCH_CONF:
      if (is_prefetch && pf_conf >= PF_CONF_TH && conf < SHCT_THRES + 1)
        return false; // Bypass SRAM for high-confidence streaming prefetches
      return conf >= SHCT_THRES;
    case PlacementRule::UNMANAGED:
    default:
      return false; // Global LRU decides victim regardless of tech_bit
  }
}

void on_llc_write_hit(LineMeta& line) {
  line.write_count++;
  if (shct[line.pc_sig] < SHCT_MAX) shct[line.pc_sig]++;

  if (!line.tech_bit) {
    line.nvm_write_hits++;
    if (line.nvm_write_hits >= MIG_THRES) {
      const float mig_cost = static_cast<float>(NVM_READ_LAT + SRAM_WRITE_LAT);
      const float est_rem_writes = (static_cast<float>(shct[line.pc_sig]) / SHCT_MAX) * 3.5f;
      const float saved_cycles = static_cast<float>(NVM_WRITE_LAT - SRAM_WRITE_LAT) * est_rem_writes;
      if (saved_cycles > mig_cost) {
        // Trigger measured migration from NVM way -> SRAM LRU victim
      }
    }
  }
}

void on_llc_evict(const LineMeta& victim) {
  if (victim.write_count == 0 && shct[victim.pc_sig] > 0) {
    shct[victim.pc_sig]--; // Dead-write / zero write-reuse penalty
  }
}

} // namespace hybrid_llc_p13
