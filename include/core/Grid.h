#ifndef GRID_H
#define GRID_H

#include "core/Cell.h"
#include "data_structures/TerrainGraph.h"
#include <string>


class Grid{

private:
    
    TerrainGraph terrain;
    std::string windDirection;
    int windSpeed;

public:
    
    Grid(int widthValue, int heightValue);

    Cell& getCell(int x, int y);
    const Cell& getCell(int x, int y) const;
    TerrainGraph::NeighborNode* getNeighbors(int x, int y) const;

    bool inBounds(int x, int y) const;
    
    int getWidth() const;
    
    int getHeight() const;
    
    void setCellTerrain(int x, int y, std::string fuel, int elevation);
    
    void setWind(std::string direction, int speed);
    
    std::string getWindDirection() const;
    
    int getWindSpeed() const;

    TerrainGraph& getTerrainGraph();
    
    const TerrainGraph& getTerrainGraph() const;
    
    void printGrid() const;
    
    void writeStateJson(const std::string& filePath) const;
};

#endif
