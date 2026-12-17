#pragma once

#include <cstdint>
#include <filesystem>
#include <string>

/// Execution mode selected via CLI `--mode`.
enum class RunMode {
    Perf,
    Visual,
};

/// Parsed command-line configuration for Conway's Game of Life.
struct CliConfig {
    RunMode mode = RunMode::Visual;
    std::filesystem::path input;
    std::filesystem::path output;
    std::uint64_t steps = 0;
    std::uint32_t fps = 60;
    bool wrap = false;
};

/// Parses and validates command-line arguments; throws std::invalid_argument on error.
[[nodiscard]] CliConfig parse_args(int argc, char* argv[]);

/// Returns formatted CLI usage instructions for perf and visual modes.
[[nodiscard]] std::string usage_string(const char* program_name);
