#include "core/Cell.h"
#include "core/Coordinate.h"
#include "core/FireSimulator.h"
#include "core/Firefighter.h"
#include "core/Grid.h"
#include "data_structures/LinkedList.h"
#include "data_structures/Queue.h"
#include "data_structures/TerrainGraph.h"
#include <cassert>
#include <iostream>

void test_queue_enqueue_dequeue(){
    Queue<int> queue;

    assert(queue.isEmpty());
    queue.enqueue(10);
    queue.enqueue(20);
    queue.enqueue(30);
    assert(queue.size() == 3);
    assert(queue.dequeue() == 10);
    assert(queue.dequeue() == 20);
    assert(queue.dequeue() == 30);
    assert(queue.isEmpty());

    std::cout << "test_queue_enqueue_dequeue PASSED\n";



}

void test_linked_list_basic_storage(){
    
    LinkedList<int> list;

    assert(list.isEmpty());
    list.push_back(5);
    list.push_back(8);

    assert(list.size() == 2);
    assert(list.get(0) == 5);
    assert(list.get(1) == 8);

    std::cout << "test_linked_list_basic_storage PASSED\n";
}

void test_cell_rock_and_firebreak_block_fire(){
    
    Cell rock(0, 0, "rock", 100);
    rock.ignite();
    assert(!rock.isBurning());

    Cell grass(1, 0, "grassland", 100);
    grass.markFirebreak();
    grass.ignite();
    assert(!grass.isBurning());
    assert(grass.isFirebreak());

    std::cout << "test_cell_rock_and_firebreak_block_fire PASSED\n";
}

void test_terrain_graph_neighbors(){
    TerrainGraph graph(3, 3);

    int centerNeighborCount = 0;
    TerrainGraph::NeighborNode* neighbor = graph.getNeighbors(1 , 1);
    while(neighbor != nullptr){
        
        centerNeighborCount++;
        neighbor = neighbor->next;
    }

    int cornerNeighborCount = 0;
    neighbor = graph.getNeighbors(0, 0);
    while(neighbor != nullptr){
        
        cornerNeighborCount++;
        neighbor = neighbor->next;
    
    }

    assert(centerNeighborCount == 4);
    assert(cornerNeighborCount == 2);

    std::cout << "test_terrain_graph_neighbors PASSED\n";
}

void test_fire_spread_with_wind(){
    Grid grid(4, 3);
    grid.setWind("E", 15);
    grid.setCellTerrain(1, 1, "forest", 100);
    grid.setCellTerrain(2, 1, "grassland", 100);
    grid.getCell(1, 1).ignite();

    FireSimulator simulator(&grid);
    simulator.spreadOneStep();

    assert(grid.getCell(2, 1).isBurning());

    std::cout << "test_fire_spread_with_wind PASSED\n";
}

void test_firefighter_suppression(){
    Grid grid(3, 3);
    grid.getCell(1, 1).ignite();

    Firefighter firefighter(1, 1);
    firefighter.suppress(&grid);

    assert(!grid.getCell(1, 1).isBurning());

    std::cout << "test_firefighter_suppression PASSED\n";
}

int main(){
    
    test_queue_enqueue_dequeue();
    test_linked_list_basic_storage();
    test_cell_rock_and_firebreak_block_fire();
    test_terrain_graph_neighbors();
    test_fire_spread_with_wind();
    test_firefighter_suppression();

    std::cout << "SUMMARY: 6/6 tests passed\n";
    
    return 0;


}
