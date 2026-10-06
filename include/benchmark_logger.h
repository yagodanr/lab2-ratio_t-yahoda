//
// Created by yagodanr on 10/6/26.
//
#pragma once

#ifndef RATIO_T_BENCHMARK_LOGGER_H
#define RATIO_T_BENCHMARK_LOGGER_H


#include <cstddef>
#include <fstream>
#include <string>


class BenchmarkLogger {
public:
    explicit BenchmarkLogger(const std::string& filename);

    void Log(
        const std::string& test,
        const std::string& implementation,
        std::size_t run,
        std::size_t iterations,
        long long total_ns);

private:
    std::ofstream file_;

    static void EnsureLogDirectory();
};

#endif //RATIO_T_BENCHMARK_LOGGER_H
