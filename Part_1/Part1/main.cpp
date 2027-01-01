#include <windows.h>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <limits>
#include "main.h"


struct CpuInfoResult {
    char vendor[13];
    char brand[49];
    const char* name;           
    bool tsc;
    unsigned long long hz;
};

struct CpuBenchResult {
    double netCycles[3];
    double netNs[3];
};

struct MemBenchResult {
    double seqCycles, rndCycles;    
    double seqNs, rndNs;            
    double seqMs, rndMs;            
};

static const char* const ADD_NAMES[3] = {
    "ADD EAX, EBX (Reg-Reg)",
    "ADD EAX, [memVar] (Mem Read)",
    "ADD [memVar], EAX (Mem RMW)"
};

static void runCpuInfo(CpuInfoResult& r)
{
    get_vendor(r.vendor);
    get_brand(r.brand);

    r.name = r.brand;
    while (*r.name == ' ') ++r.name;
    r.tsc = has_tsc() != 0;
    r.hz = 0;

    printf("==== Part 1: CPU Information ====\n");
    printf("Vendor        : %s\n", r.vendor);
    printf("Brand         : %s\n", r.name);

    if (!r.tsc) {
        printf("TSC supported : No\n");
        return;
    }
    printf("TSC supported : Yes\n");
    printf("Measuring frequency (1 second)...\n");

    unsigned long long hz = measure_tsc();
    r.hz = hz;
    printf("Frequency     : %llu Hz = %.2f MHz = %.3f GHz\n", hz, hz / 1e6, hz / 1e9);
}

typedef uint64_t(*BenchFn)(uint32_t);

static uint64_t runBestOf(BenchFn fn, uint32_t iterations, int trials)
{
    fn(iterations / 10);
    uint64_t best = fn(iterations);
    for (int i = 1; i < trials; ++i) {
        uint64_t current = fn(iterations);
        if (current < best) best = current;
    }
    return best;
}

static CpuBenchResult runCpuBench()
{
    const uint32_t N = 10000000;
    const int TRIALS = 5;
    printf("Running Part 2 (ADD Instruction Benchmark), please wait...\n");

    DWORD_PTR oldMask = SetThreadAffinityMask(GetCurrentThread(), 1);
    double hz = static_cast<double>(measure_tsc());

    uint64_t nop_cycles = runBestOf(bench_nop_loop, N, TRIALS);
    uint64_t reg_cycles = runBestOf(bench_add_reg, N, TRIALS);
    uint64_t mem_read_cycles = runBestOf(bench_add_mem_read, N, TRIALS);
    uint64_t mem_rmw_cycles = runBestOf(bench_add_mem_rmw, N, TRIALS);

    if (oldMask) SetThreadAffinityMask(GetCurrentThread(), oldMask);

    double nop_avg = static_cast<double>(nop_cycles) / N;

    printf("\n==== Part 2: CPU Instruction Benchmark (N = %u, best of %d) ====\n", N, TRIALS);
    printf("Estimated TSC Freq : %.3f GHz\n", hz / 1e9);
    printf("Baseline NOP Loop  : %llu cycles (%.4f cycles/iter | %.4f ns/iter)\n\n",
        static_cast<unsigned long long>(nop_cycles), nop_avg, (nop_avg / hz) * 1e9);

    printf("%-28s | %12s | %14s | %12s\n",
        "Instruction", "Total Cycles", "Net Cycles/op", "Net Time(ns)");
    printf("----------------------------------------------------------------------------\n");

    uint64_t totals[3] = { reg_cycles, mem_read_cycles, mem_rmw_cycles };

    CpuBenchResult result;
    for (int i = 0; i < 3; ++i) {
        double net_cycles = (static_cast<double>(totals[i]) - static_cast<double>(nop_cycles)) / N;
        double net_ns = (net_cycles / hz) * 1e9;
        printf("%-28s | %12llu | %14.4f | %12.4f\n",
            ADD_NAMES[i],
            static_cast<unsigned long long>(totals[i]),
            net_cycles,
            net_ns);
        result.netCycles[i] = net_cycles;
        result.netNs[i] = net_ns;
    }
    return result;
}


static MemBenchResult runMemoryBench()
{
    printf("\n ==== Part3 : Running memory benchmark, please wait... ====\n");

    DWORD_PTR oldMask = SetThreadAffinityMask(GetCurrentThread(), 1);
    double hz = static_cast<double>(measure_tsc());
    double seq = seq_access_test() / MEM_COUNT;
    double rnd = rand_access_test() / MEM_COUNT;
    if (oldMask) SetThreadAffinityMask(GetCurrentThread(), oldMask);

    MemBenchResult r;
    r.seqCycles = seq;
    r.rndCycles = rnd;
    r.seqNs = seq / hz * 1e9;
    r.rndNs = rnd / hz * 1e9;
    r.seqMs = seq * MEM_COUNT / hz * 1e3;
    r.rndMs = rnd * MEM_COUNT / hz * 1e3;

    printf("\n%-12s %15s %12s %12s\n", "Pattern", "Cycles/access", "ns/access", "Total (ms)");
    printf("%-12s %15.2f %12.2f %12.2f\n", "Sequential", r.seqCycles, r.seqNs, r.seqMs);
    printf("%-12s %15.2f %12.2f %12.2f\n", "Random", r.rndCycles, r.rndNs, r.rndMs);
    printf("\nRandom / Sequential = %.1fx\n", rnd / seq);
    return r;
}

static void runFullAnalysis()
{
    printf("######## Full Analysis Mode ########\n\n");

    CpuInfoResult info;
    runCpuInfo(info);
    if (!info.tsc) {
        printf("\nTSC is not supported: benchmarks skipped.\n");
        return;
    }

    printf("\n");
    CpuBenchResult cpu = runCpuBench();
    printf("\n");
    MemBenchResult mem = runMemoryBench();

    printf("\n====================== SUMMARY REPORT ======================\n");
    printf("[CPU]\n");
    printf("  Vendor        : %s\n", info.vendor);
    printf("  Brand         : %s\n", info.name);
    printf("  TSC supported : Yes\n");
    printf("  TSC frequency : %.3f GHz\n", info.hz / 1e9);

    printf("\n[ADD instruction, loop overhead removed]\n");
    printf("  %-28s | %9s | %9s\n", "Instruction", "Cycles/op", "ns/op");
    for (int i = 0; i < 3; ++i)
        printf("  %-28s | %9.4f | %9.4f\n", ADD_NAMES[i], cpu.netCycles[i], cpu.netNs[i]);

    printf("\n[Memory access, 64 MB array]\n");
    printf("  %-12s | %13s | %9s | %10s\n", "Pattern", "Cycles/access", "ns/access", "Total (ms)");
    printf("  %-12s | %13.2f | %9.2f | %10.2f\n", "Sequential", mem.seqCycles, mem.seqNs, mem.seqMs);
    printf("  %-12s | %13.2f | %9.2f | %10.2f\n", "Random", mem.rndCycles, mem.rndNs, mem.rndMs);

    printf("\n[Comparison]\n");
    printf("  Mem RMW minus Reg-Reg : %.2f cycles/op\n", cpu.netCycles[2] - cpu.netCycles[0]);
    printf("  Random / Sequential   : %.1fx\n", mem.rndCycles / mem.seqCycles);
    printf("  Note: cycles are TSC ticks; a net value near 0 means the ADD\n");
    printf("        overlapped with the loop instructions.\n");
    printf("============================================================\n");
}

static void waitForEnter()
{
    printf("\nPress Enter to return to the menu...");
    fflush(stdout);
    std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
}

int main()
{
    while (true) {
        system("cls");
        printf("==== CPU Analysis Tool ====\n");
        printf("1. CPU information and frequency\n");
        printf("2. ADD instruction benchmark\n");
        printf("3. Memory access benchmark\n");
        printf("4. Full Analysis Mode (run all tests + summary)\n");
        printf("0. Exit\n");
        printf("Choice: ");
        fflush(stdout);

        int choice = -1;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            choice = -1;
        }
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');

        if (choice == 0) break;

        system("cls");
        if ((choice == 2 || choice == 3) && !has_tsc()) {
            printf("TSC is not supported on this CPU.\n");
            waitForEnter();
            continue;
        }
        switch (choice) {
        case 1: { CpuInfoResult info; runCpuInfo(info); break; }
        case 2: runCpuBench(); break;
        case 3: runMemoryBench(); break;
        case 4: runFullAnalysis(); break;
        default: printf("Invalid choice.\n");
        }
        waitForEnter();
    }


    return 0;
}