//
// Created by silve on 16/12/2026.
//

#ifndef CONWAYSGAMEOFLIFE_GOLSIMULATOR_H
#define CONWAYSGAMEOFLIFE_GOLSIMULATOR_H
#include "GridState.h"

class GolSimulator {
    private:
        GridState grid1;
        GridState grid2;
        bool active1;

        void switchActive();
        void processRow(const GridState &active, GridState &next, int lastLine, int currLine, int nextLine);
        void setState(const GridState &active, GridState &next, uint8_t sum, int i);

    public:
        GolSimulator(GridState grid);
        // ~GolSimulator();

        void nextStateBasicNoWrap();

        void nextStateBasic();


        GridState& getActive();
        GridState& getNext();

        void nextStateSWARNoWrap();

        void test();

        void nextStateO1();

        void processRowO1(const GridState &active, GridState &next, int lastLine, int currLine, int nextLine);
};


#endif //CONWAYSGAMEOFLIFE_GOLSIMULATOR_H
