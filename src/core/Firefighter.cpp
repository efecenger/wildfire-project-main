#include "core/Firefighter.h"

#include <iostream>
#include <stdexcept>

Firefighter::Firefighter(){
    
    x = 0;
    y = 0;

}

Firefighter::Firefighter(int startX , int startY){
    
    x = startX;
    y = startY;

}

void Firefighter::suppress(Grid* grid){
    if(grid == nullptr || !grid->inBounds(x, y)){
        
        throw std::out_of_range("Firefighter suppression target is outside the grid.");
    
    }
    
    grid->getCell(x, y).extinguish();

}

void Firefighter::createFirebreak(Grid* grid){
    if(grid == nullptr || !grid->inBounds(x, y)){
        
        throw std::out_of_range("Firebreak target is outside the grid.");
    
    }
    
    grid->getCell(x, y).markFirebreak();

}

void Firefighter::move(int newX, int newY){
    x = newX;
    y = newY;
}

int Firefighter::getX() const{
    return x;
}

int Firefighter::getY() const{
    return y;
}

void Firefighter::printPosition() const{
    std::cout << "Firefighter at (" << x << ", " << y << ")" << std::endl;


}
