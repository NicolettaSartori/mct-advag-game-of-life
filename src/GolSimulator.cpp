//
// Created by silve on 16/12/2026.
//

#include "GolSimulator.h"

#include <cstdint>
#include <cstring>
#include <stdexcept>

namespace {

inline std::uint64_t load8(const std::uint8_t* ptr) noexcept {
    std::uint64_t value;
    std::memcpy(&value, ptr, sizeof(value));
    return value;
}

inline void store8(std::uint8_t* ptr, std::uint64_t value) noexcept {
    std::memcpy(ptr, &value, sizeof(value));
}

} // namespace

void GolSimulator::switchActive() {
    active1 = !active1;
}

GolSimulator::GolSimulator(GridState grid): grid1(grid) {
    grid2.cells.resize(grid.cells.size());
    grid2.height = grid.height;
    grid2.width = grid.width;
    grid2.num_states = grid.num_states;

    active1 = true;
}

void GolSimulator::nextStateBasicNoWrap() {
    const GridState &active = getActive();
    GridState &next = getNext();
    int x = 0;

    int currLine = 0;
    int lastLine = -static_cast<int>(active.width);
    int nextLine = static_cast<int>(active.width);

    //first element
    //0x
    //xx
    uint8_t sum = active.cells[x+1] +
        active.cells[x + nextLine] + active.cells[x + nextLine+1];
    setState(active, next, sum, x+currLine);

    // first line
    // x0x
    // xxx
    for (x = 1; x < active.width-1; x++) {
        sum = active.cells[x-1] + active.cells[x+1] +
            active.cells[x + nextLine-1] + active.cells[x + nextLine] + active.cells[x + nextLine+1];
        setState(active, next, sum, x+currLine);
    }

    // last element
    // 0x
    // xx
    sum = active.cells[x-1] +
        active.cells[x+nextLine-1] + active.cells[x+nextLine];
    setState(active, next, sum, x+currLine);

    // lines 1 to height-2
    for (int y = 1; y < active.height-1; y++) {
        x = 0;
        currLine += static_cast<int>(active.width);
        lastLine += static_cast<int>(active.width);
        nextLine += static_cast<int>(active.width);

        // first element
        // xx
        // 0x
        // xx
        sum = active.cells[x + lastLine] + active.cells[x+1 + lastLine] +
            active.cells[x+1 + currLine] +
            active.cells[x + nextLine] + active.cells[x+1 + nextLine];
        setState(active, next, sum, x+currLine);

        // avg lines
        // xxx
        // x0x
        // xxx
        for (x = 1; x < active.width-1; x++) {
            sum = active.cells[x-1 + lastLine] + active.cells[x + lastLine] + active.cells[x+1 + lastLine] +
                active.cells[x-1 + currLine] + active.cells[x+1 + currLine] +
                active.cells[x-1 + nextLine] + active.cells[x + nextLine] + active.cells[x+1 + nextLine];
            setState(active, next, sum, x+currLine);
        }

        // last element
        // xx
        // x0
        // xx
        sum = active.cells[x-1 + lastLine] + active.cells[x + lastLine] +
            active.cells[x-1 + currLine] +
            active.cells[x-1 + nextLine] + active.cells[x + nextLine];
        setState(active, next, sum, x+currLine);
    }

    x = 0;
    currLine += static_cast<int>(active.width);
    lastLine += static_cast<int>(active.width);
    nextLine += static_cast<int>(active.width);

    //last line
    // first element
    // xx
    // 0x
    sum = active.cells[x + lastLine] + active.cells[x+1 + lastLine] +
        active.cells[x+1 + currLine];
    setState(active, next, sum, x+currLine);

    // avg lines
    // xxx
    // x0x
    for (x = 1; x < active.width-1; x++) {
        sum = active.cells[x-1 + lastLine] + active.cells[x + lastLine] + active.cells[x+1 + lastLine] +
            active.cells[x-1 + currLine] + active.cells[x+1 + currLine];
        setState(active, next, sum, x+currLine);
    }

    // last element
    // xx
    // x0
    sum = active.cells[x-1 + lastLine] + active.cells[x + lastLine] +
        active.cells[x-1 + currLine];
    setState(active, next, sum, x+currLine);

    switchActive();
}

//with wrapping:
void GolSimulator::nextStateBasic() {
    const GridState &active = getActive();
    GridState &next = getNext();

    const int w = static_cast<int>(active.width);
    const int h = static_cast<int>(active.height);

    int currLine = 0;
    int lastLine = w * (h - 1);
    int nextLine = w;

    // first line
    processRow(active, next, lastLine, currLine, nextLine);

    // lines 1 to height-2
    lastLine = -w;
    for (int y = 1; y < h - 1; y++) {
        currLine += w;
        lastLine += w;
        nextLine += w;
        processRow(active, next, lastLine, currLine, nextLine);
    }

    // last line
    currLine += w;
    lastLine += w;
    nextLine = 0;
    processRow(active, next, lastLine, currLine, nextLine);

    switchActive();
}

inline void GolSimulator::processRow(const GridState &active, GridState &next, const int lastLine, const int currLine, const int nextLine) {
    const int w = static_cast<int>(active.width);

    // first element: left edge wraps to w - 1
    uint8_t sum = active.cells[w - 1 + lastLine] + active.cells[lastLine] + active.cells[1 + lastLine] +
        active.cells[w - 1 + currLine] + active.cells[1 + currLine] +
        active.cells[w - 1 + nextLine] + active.cells[nextLine] + active.cells[1 + nextLine];
    setState(active, next, sum, currLine);

    // middle elements
    for (int x = 1; x < w - 1; x++) {
        sum = active.cells[x - 1 + lastLine] + active.cells[x + lastLine] + active.cells[x + 1 + lastLine] +
            active.cells[x - 1 + currLine] + active.cells[x + 1 + currLine] +
            active.cells[x - 1 + nextLine] + active.cells[x + nextLine] + active.cells[x + 1 + nextLine];
        setState(active, next, sum, x + currLine);
    }

    // last element: right edge wraps to 0
    const int lastX = w - 1;
    sum = active.cells[lastX - 1 + lastLine] + active.cells[lastX + lastLine] + active.cells[lastLine] +
        active.cells[lastX - 1 + currLine] + active.cells[currLine] +
        active.cells[lastX - 1 + nextLine] + active.cells[lastX + nextLine] + active.cells[nextLine];
    setState(active, next, sum, lastX + currLine);
}

inline void GolSimulator::setState(const GridState& active, GridState& next, const uint8_t sum, const int i) {
    switch (sum) {
        case 2:
            //either this cell is dead and stays dead or is alive and stays alive;
            next.cells[i] =  active.cells[i];
            break;
        case 3:
            //either this cell is alive and stays alive or is dead and becomes alive
            next.cells[i] = true;
            break;
        default:
            // < 2 || > 3 -> cell dies/stays dead
            next.cells[i] = false;
            break;
    }
}

GridState & GolSimulator::getActive() {
    if (active1) {
        return grid1;
    }
    else {
        return grid2;
    }
}

GridState & GolSimulator::getNext() {
    if (active1) {
        return grid2;
    }
    else {
        return grid1;
    }
}

void GolSimulator::nextStateSWARNoWrap() {
    const GridState& active = getActive();
    GridState& next = getNext();

    if (active.width == 0 || active.width % 8 != 0) {
        throw std::invalid_argument("nextStateSWARNoWrap requires grid width to be divisible by 8");
    }
    if (active.height < 2) {
        throw std::invalid_argument("nextStateSWARNoWrap requires grid height to be at least 2");
    }

    const int width = static_cast<int>(active.width);
    const int height = static_cast<int>(active.height);

    uint64_t block = 0;
    uint64_t prevBlock = 0;
    uint64_t nextBlock = 0;
    uint64_t sum = 0;

    uint64_t currCenterBits = 0;
    uint64_t nextCenterBits = 0;

    // first row (y = 0, no row above)
    {
        prevBlock = 0;
        const uint8_t* row = &active.cells[0];
        uint8_t* outRow = &next.cells[0];

        currCenterBits = load8(row);
        block = currCenterBits;
        block += load8(row + width);

        for (int x = 0; x + 8 < width; x += 8) {
            nextCenterBits = load8(row + x + 8);
            nextBlock = nextCenterBits;
            nextBlock += load8(row + width + x + 8);

            sum = block + (block << 8) + (block >> 8) - currCenterBits + (prevBlock >> 56) + (nextBlock << 56);

            const uint64_t v = sum | currCenterBits;
            const uint64_t out = (v & (v >> 1) & ~(v >> 2) & ~(v >> 3)) & 0x0101010101010101ULL;
            store8(outRow + x, out);

            prevBlock = block;
            block = nextBlock;
            currCenterBits = nextCenterBits;
        }

        // last block of first row (no block to the right)
        sum = block + (block << 8) + (block >> 8) - currCenterBits + (prevBlock >> 56);
        const uint64_t v = sum | currCenterBits;
        const uint64_t out = (v & (v >> 1) & ~(v >> 2) & ~(v >> 3)) & 0x0101010101010101ULL;
        store8(outRow + width - 8, out);
    }

    // middle rows (1 to height - 2)
    for (int y = 1; y < height - 1; y++) {
        prevBlock = 0;
        const uint8_t* row = &active.cells[y * width];
        uint8_t* outRow = &next.cells[y * width];

        currCenterBits = load8(row);

        //sum of 3 rows
        block = currCenterBits;
        block += load8(row - width);
        block += load8(row + width);

        for (int x = 0; x + 8 < width; x += 8) {
            //add adjacent cols
            //first col would be fine if no wrap
            //last col would be missing their right neighbor

            //to fix, we first calculate the next block and then add its leftmost byte.
            //opposite with the prev block.

            nextCenterBits = load8(row + x + 8);

            nextBlock = nextCenterBits;
            nextBlock += load8(row - width + x + 8);
            nextBlock += load8(row + width + x + 8);

            //only little endian
            sum = block + (block << 8) + (block >> 8) - currCenterBits + (prevBlock >> 56) + (nextBlock << 56);

            //The calculation is a bit of a mess but here goes:
            //
            //functionally this makes any 2 into a 3 if the cell is alive because 10 | 01 == 11
            const uint64_t v = sum | currCenterBits;
            //now we need to check if there is exactly a 3 in there, which is the only state that makes/keeps the cell alive
            //Basically we bitshift every bit to index 0 and then & it together
            //bit 0 and 1 need to be 1, bits 2  and 3 need to be 0
            //shifting also leaves stuff in the upper bits (shifted in from bytes to the left) so we mask that out with binary 0000 0001 in sequence
            const uint64_t out = (v & (v >> 1) & ~(v >> 2) & ~(v >> 3)) & 0x0101010101010101ULL;

            //now we can finally write the current block to next
            store8(outRow + x, out);

            //first iteration done, now we rotate and repeat. Last block per row gets special treatment.

            prevBlock = block;
            block = nextBlock;
            currCenterBits = nextCenterBits;
        }

        // last block of middle row (no block to the right)
        sum = block + (block << 8) + (block >> 8) - currCenterBits + (prevBlock >> 56);
        const uint64_t v = sum | currCenterBits;
        const uint64_t out = (v & (v >> 1) & ~(v >> 2) & ~(v >> 3)) & 0x0101010101010101ULL;
        store8(outRow + width - 8, out);
    }

    // last row (y = height - 1, no row below)
    {
        prevBlock = 0;
        const uint8_t* row = &active.cells[(height - 1) * width];
        uint8_t* outRow = &next.cells[(height - 1) * width];

        currCenterBits = load8(row);
        block = currCenterBits;
        block += load8(row - width);

        for (int x = 0; x + 8 < width; x += 8) {
            nextCenterBits = load8(row + x + 8);
            nextBlock = nextCenterBits;
            nextBlock += load8(row - width + x + 8);

            sum = block + (block << 8) + (block >> 8) - currCenterBits + (prevBlock >> 56) + (nextBlock << 56);

            const uint64_t v = sum | currCenterBits;
            const uint64_t out = (v & (v >> 1) & ~(v >> 2) & ~(v >> 3)) & 0x0101010101010101ULL;
            store8(outRow + x, out);

            prevBlock = block;
            block = nextBlock;
            currCenterBits = nextCenterBits;
        }

        // last block of last row (no block to the right)
        sum = block + (block << 8) + (block >> 8) - currCenterBits + (prevBlock >> 56);
        const uint64_t v = sum | currCenterBits;
        const uint64_t out = (v & (v >> 1) & ~(v >> 2) & ~(v >> 3)) & 0x0101010101010101ULL;
        store8(outRow + width - 8, out);
    }

    switchActive();
}