#include "core/FireSimulator.h"

#include <stdexcept>

FireSimulator::FireSimulator(Grid* gridValue){
    
    if(gridValue == nullptr){
        
        throw std::invalid_argument(" FireSimulator requires a valid grid pointer.");
    
    }
    
    grid = gridValue;

}

int FireSimulator::fuelScore(const Cell& target) const{
    
    std::string fuel = target.getFuelType();

    if(fuel == "forest"){
        return 4;
    }
    if(fuel == "shrub"){
        return 3;
    }
    if(fuel == "grass" || fuel == "grassland"){
        return 2;
    
    }
    
    return -100;

}

bool FireSimulator::isDownwind(int dx , int dy) const{
    
    std::string direction = grid->getWindDirection();

    if(direction == "E"){
        
        return dx > 0 && dy == 0;
    
    }
    
    if(direction == "W"){
       
        return dx < 0 && dy == 0;
    }
    
    if(direction == "S"){
       
        return dy > 0 && dx == 0;
    
    }
    
    if(direction == "N"){
        
        return dy < 0 && dx == 0;
    }
    
    if(direction == "NE"){
        
        return dx > 0 || dy < 0;
    }
    
    if(direction == "NW"){
       
        return dx < 0 || dy < 0;
    
    }
    
    if(direction == "SE"){
        return dx > 0 || dy > 0;
    }
    if(direction == "SW"){
        return dx < 0 || dy > 0;
    }

    return false;
}

int FireSimulator::spreadScore(const Cell& source , const Cell& target) const{
    if(!target.isBurnable()){
       
        return -100;
    
    }

    int dx = target.getX() - source.getX();
    
    int dy = target.getY() - source.getY();

    int score = fuelScore(target);

    if(isDownwind(dx, dy)){
       
        score += (grid->getWindSpeed() >= 10) ? 2 : 1;
    }

    if(target.getElevation() > source.getElevation()){
        score += 1;
    }

    return score;
}

void FireSimulator::spreadOneStep(){
    spreadUsingBFS();
}

void FireSimulator::spreadUsingBFS(){
    Queue<Coordinate> fireQueue;

    for(int y = 0; y < grid->getHeight(); y++){
        
            for(int x = 0; x < grid->getWidth(); x++){
                
                if(grid->getCell(x, y).isBurning()){
                    
                    fireQueue.enqueue(Coordinate(x, y));
            
                }
        
            }
    
        }

    int currentFireCount = fireQueue.size();

    for(int i = 0 ; i < currentFireCount ; i++){
        
        Coordinate current = fireQueue.dequeue();
        Cell& source = grid->getCell(current.x, current.y);

        TerrainGraph::NeighborNode* neighbor = grid->getNeighbors(current.x, current.y);
         while(neighbor != nullptr){
            
            Cell& target = neighbor->cell->cell;

            if(spreadScore(source, target) >= 4){
            
                target.ignite();
            }

            neighbor = neighbor->next;
        
        }

        source.advanceBurning();
    }


}
