#include "data_structures/TerrainGraph.h"

#include <stdexcept>

TerrainGraph::NeighborNode::NeighborNode(CellNode* cellValue){
    cell = cellValue;
    next = nullptr;

}

TerrainGraph::CellNode::CellNode(const Cell& cellValue) : cell(cellValue){

    neighbors = nullptr;
    next = nullptr;

}

TerrainGraph::TerrainGraph(){
    
    width = 0;
    height = 0;
    head = nullptr;

}

TerrainGraph::TerrainGraph(int widthValue , int heightValue){
    width = 0;
    height = 0;
    
    head = nullptr;
    initialize(widthValue, heightValue);
}

TerrainGraph::~TerrainGraph(){
    clear();
}

void TerrainGraph::clear(){
    
    CellNode* current = head;

    while(current != nullptr){
        NeighborNode* neighbor = current->neighbors;
        
        while(neighbor != nullptr){
            
            NeighborNode* tempNeighbor = neighbor;
            neighbor = neighbor->next;
            
            delete tempNeighbor;
        }

        CellNode* tempCell = current;
        current = current->next;
        delete tempCell;
    
    }

    head = nullptr;
    width = 0;
    height = 0;
}

void TerrainGraph::initialize(int widthValue, int heightValue){
    clear();

    if (widthValue <= 0 || heightValue <= 0){
      
        throw std::invalid_argument("terrain dimensions must be positive.");
    
    }

    width = widthValue;
    height = heightValue;

    for(int y = 0 ; y < height ; y++){
        
        for(int x = 0 ; x < width ; x++) {
            
            addCell(Cell(x , y ,  "grassland", 100));
        
        }
    
    }

    buildCardinalNeighbors();

}

void TerrainGraph::addCell(const Cell& cell){
    CellNode* newNode = new CellNode(cell);

    if(head == nullptr){
      
        head = newNode;
        return;
    }

    CellNode* current = head;
    while(current->next != nullptr){
        current = current->next;
    }

    current->next = newNode;
}

void TerrainGraph::addNeighbor(CellNode* from, CellNode* to){
    if(from == nullptr || to == nullptr){
      
        return;
    
    }

    NeighborNode* newNeighbor = new NeighborNode(to);

    if(from->neighbors == nullptr){
        from->neighbors = newNeighbor;
        
        return;
    
    }

    NeighborNode* current = from->neighbors;
    while(current->next != nullptr){
       
        current = current->next;
    
    }

    current->next = newNeighbor;

}

void TerrainGraph::buildCardinalNeighbors(){
    for(int y = 0; y < height; y++){
        
        for(int x = 0; x < width; x++){
            CellNode* current = findNode(x , y);

            addNeighbor(current, findNode(x + 1, y));
            addNeighbor(current, findNode(x - 1, y));
            addNeighbor(current, findNode(x, y + 1));
            addNeighbor(current, findNode(x, y - 1));
        }
    }
}

bool TerrainGraph::inBounds(int x , int y) const{
    return x >= 0 && x < width && y >= 0 && y < height;
}

TerrainGraph::CellNode* TerrainGraph::findNode(int x, int y) const{
    if (!inBounds(x, y)){
        
        return nullptr;
    
    }

    CellNode* current = head;
    while(current != nullptr){
        if(current->cell.getX() == x && current->cell.getY() == y){
            
            return current;
        
        }
        
        current = current->next;
    
    }

    return nullptr;
}

TerrainGraph::NeighborNode* TerrainGraph::getNeighbors(int x , int y) const{
    CellNode* node = findNode(x, y);
    if(node == nullptr){
        return nullptr;
    }
    return node->neighbors;
}

Cell& TerrainGraph::getCell(int x, int y){
    CellNode* node = findNode(x, y);
    if (node == nullptr) {
        throw std::out_of_range("Cell coordinate is outside the terrain.");
    }
    return node->cell;
}

const Cell& TerrainGraph::getCell(int x, int y) const{
    CellNode* node = findNode(x, y);
    if(node == nullptr){
      
        throw std::out_of_range("Cell coordinate is outside the terrain.");
    
    }
    
    return node->cell;

}

int TerrainGraph::getWidth() const{
    return width;

}

int TerrainGraph::getHeight() const{
    return height;
}

TerrainGraph::CellNode* TerrainGraph::getHead() const{
    return head;
}
