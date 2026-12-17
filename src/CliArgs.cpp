#include "CliArgs.hpp"

#include <charconv>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string_view>
#include <system_error>

namespace {

[[nodiscard]] std::uint64_t parse_uint64(std::string_view value, std::string_view flag) {
    if (value.empty()) {
        throw std::invalid_argument("Empty value for " + std::string(flag));
    }
    std::uint64_t parsed = 0;
    const char* begin = value.data();
    const char* end = begin + value.size();
    const auto [ptr, ec] = std::from_chars(begin, end, parsed);
    if (ec != std::errc{} || ptr != end) {
        throw std::invalid_argument("Invalid unsigned integer for " + std::string(flag) + ": " + std::string(value));
    }
    return parsed;
}

} // namespace

CliConfig parse_args(int argc, char* argv[]) {
    CliConfig cfg;
    std::optional<RunMode> mode;
    bool has_steps = false;

    auto next_value = [&](int& i, std::string_view flag) -> std::string_view {
        if (i + 1 >= argc) {
            throw std::invalid_argument("Missing value for " + std::string(flag));
        }
        return argv[++i];
    };

    for (int i = 1; i < argc; ++i) {
        const std::string_view arg = argv[i];
        if (arg == "--mode") {
            const std::string_view val = next_value(i, arg);
            if (val == "perf") {
                mode = RunMode::Perf;
            } else if (val == "visual") {
                mode = RunMode::Visual;
            } else {
                throw std::invalid_argument("Invalid --mode (expected 'perf' or 'visual'): " + std::string(val));
            }
        } else if (arg == "--input") {
            cfg.input = next_value(i, arg);
        } else if (arg == "--output") {
            cfg.output = next_value(i, arg);
        } else if (arg == "--steps") {
            cfg.steps = parse_uint64(next_value(i, arg), arg);
            has_steps = true;
        } else if (arg == "--fps") {
            const std::uint64_t fps = parse_uint64(next_value(i, arg), arg);
            if (fps == 0 || fps > (std::numeric_limits<std::uint32_t>::max)()) {
                throw std::invalid_argument("--fps must be between 1 and " +
                                            std::to_string((std::numeric_limits<std::uint32_t>::max)()));
            }
            cfg.fps = static_cast<std::uint32_t>(fps);
        } else if (arg == "--wrap") {
            cfg.wrap = true;
        } else {
            throw std::invalid_argument("Unknown argument: " + std::string(arg));
        }
    }

    if (!mode) {
        throw std::invalid_argument("Missing required --mode (perf|visual)");
    }
    if (cfg.input.empty()) {
        throw std::invalid_argument("Missing required --input");
    }
    cfg.mode = *mode;

    if (cfg.mode == RunMode::Perf) {
        if (!has_steps) {
            throw std::invalid_argument("Missing required --steps for perf mode");
        }
        if (cfg.output.empty()) {
            throw std::invalid_argument("Missing required --output for perf mode");
        }
    }

    return cfg;
}

std::string usage_string(const char* program_name) {
    const std::string prog = (program_name && program_name[0] != '\0') ? program_name : "ConwaysGameOfLife";
    return "Usage:\n"
           "  " + prog + " --mode perf --input <state.bin> --steps <N> --output <result.bin> [--wrap]\n"
           "  " + prog + " --mode visual [--fps <N>] [--wrap] --input <state.bin>\n";
}
