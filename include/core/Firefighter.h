#ifndef FIREFIGHTER_H
#define FIREFIGHTER_H

#include "core/Grid.h"

class Firefighter{
private:
    
    int x;
    int y;

public:
    
    Firefighter();
    Firefighter(int startX, int startY);
    void suppress(Grid* grid);
    void createFirebreak(Grid* grid);
    void move(int newX, int newY);
    int getX() const;
    int getY() const;
    void printPosition() const;


};

#endif
