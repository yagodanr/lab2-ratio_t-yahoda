#include "benchmark_logger.h"
#include "ratio_t.h"

#include <atomic>
#include <chrono>
#include <cstddef>
#include <iostream>

inline std::chrono::high_resolution_clock::time_point
GetCurrentTimeFenced()
{
    std::atomic_thread_fence(std::memory_order_seq_cst);

    const auto time =
        std::chrono::high_resolution_clock::now();

    std::atomic_thread_fence(std::memory_order_seq_cst);

    return time;
}


template <typename Function>
long long Benchmark(Function function, std::size_t iterations)
{
    const auto start = GetCurrentTimeFenced();

    for (std::size_t i = 0; i < iterations; ++i) {
        function();
    }

    const auto end = GetCurrentTimeFenced();

    return std::chrono::duration_cast<
        std::chrono::nanoseconds>(end - start).count();
}

int main()
{
    constexpr std::size_t kIterations = 1'000'000;
    constexpr std::size_t kRuns = 100;

    BenchmarkLogger logger("ratio_multiplication.csv");

    std::cout << "Running ratio multiplication benchmark...\n";

#if defined(ENABLE_SIMD) && defined(__SSE4_1__)
    constexpr const char* kImplementation = "simd";
#else
    constexpr const char* kImplementation = "scalar";
#endif
    volatile int32_t result_sink = 0;

    ratio_t lhs(123, 456);
    ratio_t rhs(789, 321);

    for (std::size_t run = 0; run < kRuns; ++run) {
        const long long elapsed = Benchmark(
            [&] {
              ratio_t result = lhs;
              result *= rhs;
              result_sink = result.get_numerator();
            },
            kIterations);

        logger.Log(
            "multiplication",
            kImplementation,
            run,
            kIterations,
            elapsed);
        std::cout << "Run " << run + 1 << '/' << kRuns << ": "
                  << static_cast<double>(elapsed) / kIterations
                  << " ns/call\n";
    }
    static_cast<void>(result_sink);
    std::cout << "Results saved to log/ratio_multiplication.csv\n";
}
