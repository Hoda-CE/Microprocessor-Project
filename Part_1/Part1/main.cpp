#include <windows.h>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <limits>
#include "main.h"


static void runCpuInfo()
{
    char vendor[13];
    char brand[49];
    get_vendor(vendor);
    get_brand(brand);

    const char* name = brand;
    while (*name == ' ') ++name;            

    printf("==== Part 1: CPU Information ====\n");
    printf("Vendor        : %s\n", vendor);
    printf("Brand         : %s\n", name);

    if (!has_tsc()) {
        printf("TSC supported : No\n");
        return;
    }
    printf("TSC supported : Yes\n");
    printf("Measuring frequency (1 second)...\n");

    unsigned long long hz = measure_tsc();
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

static void runCpuBench()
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

    const char* names[3] = {
        "ADD EAX, EBX (Reg-Reg)",
        "ADD EAX, [memVar] (Mem Read)",
        "ADD [memVar], EAX (Mem RMW)"
    };
    uint64_t totals[3] = { reg_cycles, mem_read_cycles, mem_rmw_cycles };

    for (int i = 0; i < 3; ++i) {
        double net_cycles = (static_cast<double>(totals[i]) - static_cast<double>(nop_cycles)) / N;
        double net_ns = (net_cycles / hz) * 1e9;
        printf("%-28s | %12llu | %14.4f | %12.4f\n",
            names[i],
            static_cast<unsigned long long>(totals[i]),
            net_cycles,
            net_ns);
    }
}


static void runMemoryBench()
{
    printf("\n ==== Part3 : Running memory benchmark, please wait... ====\n");

    DWORD_PTR oldMask = SetThreadAffinityMask(GetCurrentThread(), 1);
    double hz = static_cast<double>(measure_tsc());
    double seq = seq_access_test() / MEM_COUNT;
    double rnd = rand_access_test() / MEM_COUNT;
    if (oldMask) SetThreadAffinityMask(GetCurrentThread(), oldMask);

    printf("\n%-12s %15s %12s\n", "Pattern", "Cycles/access", "ns/access");
    printf("%-12s %15.2f %12.2f\n", "Sequential", seq, seq / hz * 1e9);
    printf("%-12s %15.2f %12.2f\n", "Random", rnd, rnd / hz * 1e9);
    printf("\nRandom / Sequential = %.1fx\n", rnd / seq);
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
        case 1: runCpuInfo(); break;
        case 2: runCpuBench(); break;
        case 3: runMemoryBench(); break;
        default: printf("Invalid choice.\n");
        }
        waitForEnter();
    }


    return 0;
}