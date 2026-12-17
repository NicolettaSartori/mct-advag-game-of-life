//
// Created by silve on 16/12/2026.
//

#ifndef CONWAYSGAMEOFLIFE_GRIDSTATE_H
#define CONWAYSGAMEOFLIFE_GRIDSTATE_H


#include <vector>
#include <cstdint>

/// Row-major grid state loaded from or saved to a binary state file.
struct GridState {
    std::uint32_t width = 0;
    std::uint32_t height = 0;
    std::uint32_t num_states = 2;
    std::vector<std::uint8_t> cells; // width * height, row-major (0 = dead, 1 = alive)
};


#endif //CONWAYSGAMEOFLIFE_GRIDSTATE_H
