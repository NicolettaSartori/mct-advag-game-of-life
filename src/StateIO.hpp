#pragma once

#include <cstdint>
#include <filesystem>
#include <span>
#include "GridState.h"

namespace StateIO {

/// Fixed 16-byte binary header for Conway's Game of Life state files.
struct StateHeader {
    std::uint32_t width = 0;
    std::uint32_t height = 0;
    std::uint32_t num_states = 2; // always 2 for GoL
    std::uint32_t reserved = 0;   // write as 0
};
static_assert(sizeof(StateHeader) == 16, "StateHeader must be 16 bytes");

/// Loads a binary state file and validates its 16-byte header and cell payload.
[[nodiscard]] GridState load_state(const std::filesystem::path& filepath);

/// Writes a GridState to a binary state file with a 16-byte header.
void save_state(const std::filesystem::path& filepath, const GridState& state);

/// Writes a row-major cell span to a binary state file with a 16-byte header.
void save_state(const std::filesystem::path& filepath,
                std::uint32_t width,
                std::uint32_t height,
                std::span<const std::uint8_t> cells,
                std::uint32_t num_states = 2);

} // namespace gol
