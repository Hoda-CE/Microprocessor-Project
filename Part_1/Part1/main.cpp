#include <windows.h>
#include <intrin.h>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <limits>

extern "C" unsigned long long seq_access_test(void);
extern "C" unsigned long long rand_access_test(void);
static const double MEM_COUNT = 16777216.0;  


static double estimateTscHz()
{
    LARGE_INTEGER f, a, b;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&a);
    unsigned long long t1 = __rdtsc();
    Sleep(1000);
    unsigned long long t2 = __rdtsc();
    QueryPerformanceCounter(&b);
    return (t2 - t1) / (double(b.QuadPart - a.QuadPart) / f.QuadPart);
}

static void runCpuInfo()
{
    printf("Part 1 is not connected yet.\n");    // TODO: call cpu_info.asm
}

static void runCpuBench()
{
    printf("Part 2 is not connected yet.\n");    // TODO: call cpu_bench.asm
}

static void runMemoryBench()
{
    printf("Running memory benchmark, please wait...\n");

    DWORD_PTR oldMask = SetThreadAffinityMask(GetCurrentThread(), 1);
    double hz = estimateTscHz();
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