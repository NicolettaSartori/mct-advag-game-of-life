//
// Created by silve on 16/12/2026.
//

#include "GolSimulator.h"

#include <cstdint>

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

