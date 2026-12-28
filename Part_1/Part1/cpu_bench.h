#pragma once
#include <cstdint>

extern "C" {
    uint64_t bench_nop_loop(uint32_t iterations);
    uint64_t bench_add_reg(uint32_t iterations);
    uint64_t bench_add_mem_read(uint32_t iterations);
    uint64_t bench_add_mem_rmw(uint32_t iterations);
}
