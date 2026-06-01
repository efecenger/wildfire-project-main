#include "core/Cell.h"

#include <iostream>

Cell::Cell(){
    
    x = 0;
    y = 0;
    
    fuelType = "grassland";
    
    elevation = 0;
    state = CellState::Unburned;
    burnAge = 0;

}

Cell::Cell(int xValue, int yValue, std::string fuel, int elevationValue){
    
    x = xValue;
    y = yValue;
    
    fuelType = fuel;
    
    elevation = elevationValue;
    state = CellState::Unburned;
    burnAge = 0;
}

void Cell::ignite(){
    
    if(isBurnable()){
        
        state = CellState::Burning;
        burnAge = 0;
    
    }
}

void Cell::extinguish(){
    
    if(state == CellState::Burning){
        
        state = CellState::Unburned;
        burnAge = 0;
    
    }

}


void Cell::markFirebreak(){
    
    state = CellState::Firebreak;
    burnAge = 0;

}

void Cell::advanceBurning(){
    
    if(state == CellState::Burning){
        
        burnAge++;
        
        if (burnAge >= 2){
            
            state = CellState::BurnedOut;
        
        }
    
    
    }
}

bool Cell::isBurning() const{
    
    return state == CellState::Burning;

}


bool Cell::isBurnedOut() const{
    
    return state == CellState::BurnedOut;
}

bool Cell::isFirebreak() const{
    return state == CellState::Firebreak;
}

bool Cell::isBurnable() const{
    return fuelType != "rock" &&
           state != CellState::BurnedOut &&
           state != CellState::Firebreak &&
           state != CellState::Burning;
}

int Cell::getX() const{
    return x;
}

int Cell::getY() const{
    return y;
}

int Cell::getElevation() const{
    return elevation;
}

int Cell::getBurnAge() const{
    return burnAge;

}

std::string Cell::getFuelType() const{
    return fuelType;
}

std::string Cell::getStateName() const{
    if(state == CellState::Burning){
        return "burning";
    }
    if(state == CellState::BurnedOut){
        return "burned_out";
    }
    if(state == CellState::Firebreak){
        return "firebreak";
    }
    
    return "unburned";

}

void Cell::setTerrain(std::string fuel, int elevationValue){
    
    fuelType = fuel;
    
    elevation = elevationValue;

}

void Cell::printInfo() const{
    std::cout << "Cell(" << x << ", " << y << ") "
              << "Fuel: " << fuelType << " "
              << "Elevation: " << elevation << " "
              << "State: " << getStateName() << std::endl;


            }
