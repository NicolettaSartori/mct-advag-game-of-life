#include "StateIO.hpp"

#include <array>
#include <cstddef>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>

namespace StateIO {
namespace {

constexpr std::size_t kHeaderSize = sizeof(StateHeader);
constexpr std::uint32_t kExpectedNumStates = 2;

[[nodiscard]] std::uint32_t read_u32_le(const std::uint8_t* data) noexcept {
    return static_cast<std::uint32_t>(data[0]) |
           (static_cast<std::uint32_t>(data[1]) << 8U) |
           (static_cast<std::uint32_t>(data[2]) << 16U) |
           (static_cast<std::uint32_t>(data[3]) << 24U);
}

void write_u32_le(std::uint8_t* out, std::uint32_t value) noexcept {
    out[0] = static_cast<std::uint8_t>(value & 0xFFU);
    out[1] = static_cast<std::uint8_t>((value >> 8U) & 0xFFU);
    out[2] = static_cast<std::uint8_t>((value >> 16U) & 0xFFU);
    out[3] = static_cast<std::uint8_t>((value >> 24U) & 0xFFU);
}

[[nodiscard]] std::uint64_t checked_cell_count(std::uint32_t width, std::uint32_t height) {
    if (width == 0 || height == 0) {
        throw std::invalid_argument("Grid dimensions must be non-zero");
    }
    const std::uint64_t count = static_cast<std::uint64_t>(width) * height;
    if (count > static_cast<std::uint64_t>((std::numeric_limits<std::size_t>::max)()) ||
        count > static_cast<std::uint64_t>((std::numeric_limits<std::streamsize>::max)())) {
        throw std::overflow_error("Grid byte size exceeds addressable limits");
    }
    return count;
}

} // namespace

GridState load_state(const std::filesystem::path& filepath) {
    std::ifstream file(filepath, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Failed to open state file for reading: " + filepath.string());
    }

    std::array<std::uint8_t, kHeaderSize> header_bytes{};
    file.read(reinterpret_cast<char*>(header_bytes.data()), static_cast<std::streamsize>(header_bytes.size()));
    if (!file || file.gcount() != static_cast<std::streamsize>(kHeaderSize)) {
        throw std::runtime_error("Failed to read 16-byte header from state file: " + filepath.string());
    }

    const std::uint32_t width = read_u32_le(header_bytes.data());
    const std::uint32_t height = read_u32_le(header_bytes.data() + 4);
    const std::uint32_t num_states = read_u32_le(header_bytes.data() + 8);
    // reserved at bytes [12..15] is ignored on load.

    if (width == 0 || height == 0) {
        throw std::runtime_error("Invalid zero grid dimension in state file: " + filepath.string());
    }
    if (num_states != kExpectedNumStates) {
        throw std::runtime_error("Unsupported num_states (" + std::to_string(num_states) +
                                 ") in state file: " + filepath.string());
    }

    const std::uint64_t expected_cells = checked_cell_count(width, height);
    std::vector<std::uint8_t> cells(static_cast<std::size_t>(expected_cells));

    file.read(reinterpret_cast<char*>(cells.data()), static_cast<std::streamsize>(expected_cells));
    if (file.gcount() != static_cast<std::streamsize>(expected_cells)) {
        throw std::runtime_error("Unexpected EOF while reading cell data from state file: " + filepath.string());
    }

    if (file.peek() != std::ifstream::traits_type::eof()) {
        throw std::runtime_error("Unexpected trailing bytes in state file: " + filepath.string());
    }

    return GridState{
        .width = width,
        .height = height,
        .num_states = num_states,
        .cells = std::move(cells),
    };
}

void save_state(const std::filesystem::path& filepath, const GridState& state) {
    save_state(filepath, state.width, state.height, state.cells, state.num_states);
}

void save_state(const std::filesystem::path& filepath,
                std::uint32_t width,
                std::uint32_t height,
                std::span<const std::uint8_t> cells,
                std::uint32_t num_states) {
    const std::uint64_t expected_cells = checked_cell_count(width, height);
    if (num_states != kExpectedNumStates) {
        throw std::invalid_argument("Unsupported num_states (" + std::to_string(num_states) +
                                    "); expected " + std::to_string(kExpectedNumStates));
    }
    if (cells.size() != expected_cells) {
        throw std::invalid_argument("Cell buffer size (" + std::to_string(cells.size()) +
                                    ") does not match width * height (" + std::to_string(expected_cells) + ")");
    }

    std::ofstream file(filepath, std::ios::binary | std::ios::trunc);
    if (!file) {
        throw std::runtime_error("Failed to open state file for writing: " + filepath.string());
    }

    std::array<std::uint8_t, kHeaderSize> header_bytes{};
    write_u32_le(header_bytes.data(), width);
    write_u32_le(header_bytes.data() + 4, height);
    write_u32_le(header_bytes.data() + 8, num_states);
    write_u32_le(header_bytes.data() + 12, 0U); // reserved = 0

    file.write(reinterpret_cast<const char*>(header_bytes.data()), static_cast<std::streamsize>(header_bytes.size()));
    file.write(reinterpret_cast<const char*>(cells.data()), static_cast<std::streamsize>(cells.size()));

    if (!file.good()) {
        throw std::runtime_error("Failed while writing state file: " + filepath.string());
    }
}

} // namespace gol
