#ifndef FIRESIMULATOR_H
#define FIRESIMULATOR_H

#include "core/Coordinate.h"
#include "core/Grid.h"
#include "data_structures/Queue.h"

class FireSimulator{

private:
    
    Grid* grid;

    int fuelScore(const Cell& target) const;
    bool isDownwind(int dx, int dy) const;
    int spreadScore(const Cell& source, const Cell& target) const;

public:
    
    explicit FireSimulator(Grid* gridValue);
    void spreadOneStep();
    void spreadUsingBFS();

};

#endif
