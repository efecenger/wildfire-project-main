#ifndef TERRAIN_GRAPH_H
#define TERRAIN_GRAPH_H

#include "core/Cell.h"

class TerrainGraph{

    public:
    
    struct CellNode;

    struct NeighborNode {
        CellNode* cell;
        NeighborNode* next;

        explicit NeighborNode(CellNode* cellValue);
    
    };

    struct CellNode {
        
        Cell cell;
        
        NeighborNode* neighbors;
        
        CellNode* next;

        explicit CellNode(const Cell& cellValue);
    
    };

private:
    
    int width;
    int height;
    
    CellNode* head;

    void addCell(const Cell& cell);
    
    void addNeighbor(CellNode* from, CellNode* to);
    
    void buildCardinalNeighbors();
    void clear();

public:
    
    TerrainGraph();
    TerrainGraph(int widthValue, int heightValue);
    ~TerrainGraph();

    TerrainGraph(const TerrainGraph& other) = delete;
    
    TerrainGraph& operator=(const TerrainGraph& other) = delete;

    void initialize(int widthValue, int heightValue);
    
    bool inBounds(int x, int y) const;

    CellNode* findNode(int x, int y) const;
    NeighborNode* getNeighbors(int x, int y) const;
    Cell& getCell(int x, int y);
    const Cell& getCell(int x, int y) const;

    int getWidth() const;
    
    int getHeight() const;
    
    CellNode* getHead() const;

};

#endif
