#include "core/Grid.h"

#include <fstream>
#include <iostream>
#include <stdexcept>

Grid::Grid(int widthValue, int heightValue) : terrain(widthValue, heightValue){
    
    windDirection = "NONE";
    windSpeed = 0;

}

Cell& Grid::getCell(int x, int y){
    
    return terrain.getCell(x, y);

}

const Cell& Grid::getCell(int x, int y) const{

    return terrain.getCell(x, y);
}

TerrainGraph::NeighborNode* Grid::getNeighbors(int x , int y) const{

    return terrain.getNeighbors(x, y);
}

bool Grid::inBounds(int x, int y) const{

    return terrain.inBounds(x, y);

}

int Grid::getWidth() const{

    return terrain.getWidth();

}

int Grid::getHeight() const{
    return terrain.getHeight();
}

void Grid::setCellTerrain(int x, int y, std::string fuel, int elevation){
    
    if(!inBounds(x , y)){
        
        throw std::out_of_range("Cannot set terrain outside grid bounds.");
    
    }
    
    terrain.getCell(x , y).setTerrain(fuel, elevation);

}

void Grid::setWind(std::string direction , int speed){

    windDirection = direction;
    
    windSpeed = speed;

}

std::string Grid::getWindDirection() const{
    return windDirection;

}

int Grid::getWindSpeed() const{
    return windSpeed;

}

TerrainGraph& Grid::getTerrainGraph(){
    return terrain;
}

const TerrainGraph& Grid::getTerrainGraph() const{
    return terrain;
}

void Grid::printGrid() const{
    for(int y = 0; y < getHeight(); y++){
        
        for(int x = 0; x < getWidth(); x++){
            
            const Cell& cell = getCell(x, y);

            if(cell.isBurning()){
                
                std::cout << "B ";
            } 
            
            else if(cell.isBurnedOut()){
                std::cout << "X ";
            } 
            
            else if(cell.isFirebreak()){
                std::cout << "F ";
            } 
            
            else if(cell.getFuelType() == "rock"){
                std::cout << "R ";
            } 
            
            else if(cell.getFuelType() == "forest"){
                std::cout << "T ";
            } 
            
            else{
               
                std::cout << ". ";
            
            }
        
        }
        
        std::cout << std::endl;
    
    }
}

void Grid::writeStateJson(const std::string& filePath) const{
    std::ofstream out(filePath);

    if(!out.is_open()){
        
        throw std::runtime_error("Could not write frontend state file: " + filePath);
    
    }

    out << "{\n";
    out << "  \"width\": " << getWidth() << ",\n";
    out << "  \"height\": " << getHeight() << ",\n";
    out << "  \"wind\": { \"direction\": \"" << windDirection
        << "\", \"speed\": " << windSpeed << " },\n";
    out << "  \"cells\": [\n";

    bool first = true;
    
    TerrainGraph::CellNode* current = terrain.getHead();
    
    while (current != nullptr){
        
        const Cell& cell = current->cell;

        if(!first){
            
            out << ",\n";
        
        }

        out << "    { \"x\": " << cell.getX()
            << ", \"y\": " << cell.getY()
            << ", \"fuel\": \"" << cell.getFuelType()
            << "\", \"elevation\": " << cell.getElevation()
            << ", \"state\": \"" << cell.getStateName() << "\" }";

        first = false;
        
        current = current->next;
    
    }

    out << "\n  ]\n";
    out << "}\n";


}
