// cpu_bench.h - all connections between main.cpp and the assembly modules
#pragma once
#include <cstdint>

extern "C" {
    // Part 1 - cpu_info.asm
    void get_vendor(char* buf);              
    void get_brand(char* buf);              
    int  has_tsc();                          
    uint64_t measure_tsc();                  

    // Part 2 - cpu_bench.asm
    uint64_t bench_nop_loop(uint32_t iterations);
    uint64_t bench_add_reg(uint32_t iterations);
    uint64_t bench_add_mem_read(uint32_t iterations);
    uint64_t bench_add_mem_rmw(uint32_t iterations);

    // Part 3 - mem_bench.asm (ticks for MEM_COUNT accesses)
    uint64_t seq_access_test();
    uint64_t rand_access_test();
}

const double MEM_COUNT = 16777216.0;         