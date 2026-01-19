#include <chrono>
#include <iostream>
#include <string>

class BenchScope {
public:
    BenchScope(const std::string& label)
        : label_(label),
          start_(std::chrono::high_resolution_clock::now()) {}

    ~BenchScope() {
        using namespace std::chrono;
        auto end = high_resolution_clock::now();
        auto duration_us = duration_cast<microseconds>(end - start_).count();

        std::cout << "[BENCH] " << label_ << " took ";

        if (duration_us < 1000) {
            // less than 1 ms
            std::cout << duration_us << " µs\n";
        } else if (duration_us < 1'000'000) {
            // less than 1 second
            double ms = duration_us / 1000.0;
            std::cout << ms << " ms\n";
        } else if (duration_us < 60'000'000) {
            // less than 1 minute
            double sec = duration_us / 1'000'000.0;
            std::cout << sec << " s\n";
        } else {
            // 1 minute or more
            double min = duration_us / 60'000'000.0;
            std::cout << min << " min\n";
        }
    }

private:
    std::string label_;
    std::chrono::high_resolution_clock::time_point start_;
};
