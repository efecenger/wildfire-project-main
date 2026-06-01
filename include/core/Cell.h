#ifndef CELL_H
#define CELL_H
#include <string>

enum class CellState{

    Unburned,
    Burning,
    BurnedOut,
    Firebreak
};

class Cell{

private:
    
    int x;
    int y;
    std::string fuelType;
    int elevation;
    CellState state;
    int burnAge;

public:
    
    Cell();
    Cell(int xValue, int yValue, std::string fuel, int elevationValue);

    void ignite();
    void extinguish();
    void markFirebreak();
    void advanceBurning();

    bool isBurning() const;
    bool isBurnedOut() const;
    bool isFirebreak() const;
    bool isBurnable() const;

    int getX() const;
    int getY() const;
    int getElevation() const;
    int getBurnAge() const;
    
    std::string getFuelType() const;
    std::string getStateName() const;

    void setTerrain(std::string fuel, int elevationValue);
    void printInfo() const;
};

#endif
