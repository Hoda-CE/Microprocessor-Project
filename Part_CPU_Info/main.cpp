#include <iostream>

extern "C" void get_vendor(char* buf);
extern "C" void get_brand(char* buf);
extern "C" int has_tsc();
extern "C" unsigned long long measure_tsc();

int main() {
    char vendor[13];
    char brand[49];
    get_vendor(vendor);
    get_brand(brand);
    std::cout << "Vendor: " << vendor << std::endl;
    std::cout << "Brand : " << brand << std::endl;

    if (!has_tsc()) {
        std::cout << "TSC not supported!" << std::endl;
        return 0;
    }
    std::cout << "TSC supported: Yes" << std::endl;
    std::cout << "Measuring (1 second)..." << std::endl;

    unsigned long long hz = measure_tsc();
    std::cout << "Frequency: " << hz << " Hz = "
              << hz / 1e6 << " MHz = "
              << hz / 1e9 << " GHz" << std::endl;
    return 0;
}
