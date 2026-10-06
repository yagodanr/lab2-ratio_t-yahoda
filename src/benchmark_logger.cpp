
#include "benchmark_logger.h"

#include <filesystem>
#include <stdexcept>


void BenchmarkLogger::EnsureLogDirectory()
{
    std::filesystem::create_directories("log");
}


BenchmarkLogger::BenchmarkLogger(const std::string& filename)
{
    EnsureLogDirectory();

    const std::filesystem::path path =
        std::filesystem::path("log") / filename;

    const bool file_exists = std::filesystem::exists(path);

    file_.open(path, std::ios::app);

    if (!file_) {
        throw std::runtime_error(
            "Failed to open benchmark log file: " + path.string());
    }

    if (!file_exists) {
        file_
            << "test,"
            << "implementation,"
            << "run,"
            << "iterations,"
            << "total_ns,"
            << "ns_per_call\n";
    }
}


void BenchmarkLogger::Log(
    const std::string& test,
    const std::string& implementation,
    std::size_t run,
    std::size_t iterations,
    long long total_ns)
{
    const double ns_per_call =
        static_cast<double>(total_ns) /
        static_cast<double>(iterations);

    file_
        << test << ','
        << implementation << ','
        << run << ','
        << iterations << ','
        << total_ns << ','
        << ns_per_call
        << '\n';

    file_.flush();
}