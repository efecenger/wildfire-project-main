#include "core/Coordinate.h"
#include "core/FireSimulator.h"
#include "core/Firefighter.h"
#include "core/Grid.h"
#include "utils/FileReader.h"

#include <iostream>
#include <stdexcept>
#include <string>

namespace{

int extractInt(const std::string& text, const std::string& key , int fallback){
    
    std::size_t keyPosition = text.find(key);
    
    if(keyPosition == std::string::npos){
        
        return fallback;
    }

    std::size_t colon = text.find(':', keyPosition);
    
    if(colon == std::string::npos){
        
        return fallback;
    
    }

    std::size_t start = text.find_first_of("-0123456789", colon + 1);
    
    if(start == std::string::npos){
        
        return fallback;
    
    }

    std::size_t end = text.find_first_not_of("0123456789", start + 1);
    
    return std::stoi(text.substr(start, end - start));
}

std::string extractString(const std::string& text ,const std::string& key , 
    const std::string& fallback) {
    
        std::size_t keyPosition = text.find(key);
    if(keyPosition == std::string::npos){
      
        return fallback;
    
    }

    std::size_t colon = text.find(':' , keyPosition);
    
    if(colon == std::string::npos){
      
        return fallback;
    }

    std::size_t firstQuote = text.find('"', colon + 1);
    
    if(firstQuote == std::string::npos){
       
        return fallback;
    
    }

    std::size_t secondQuote = text.find('"', firstQuote + 1);
    if(secondQuote == std::string::npos){
      
        return fallback;
    
    }

    return text.substr(firstQuote + 1, secondQuote - firstQuote - 1);

}

std::string objectSlice(const std::string& text , std::size_t objectStart){
    std::size_t objectEnd = text.find('}', objectStart);
    if(objectStart == std::string::npos || objectEnd == std::string::npos){
      
      
        return "";
    
    }
    
    return text.substr(objectStart, objectEnd - objectStart + 1);

}

void applyTerrainCells(const std::string& input, Grid& grid){
    
    std::size_t cellsKey = input.find("\"cells\"");
    
    if(cellsKey == std::string::npos){
        
        return;
    
    }

    std::size_t arrayStart = input.find('[', cellsKey);
    std::size_t arrayEnd = input.find(']', arrayStart);
    if(arrayStart == std::string::npos || arrayEnd == std::string::npos){
      
        return;
    
    }

    std::size_t cursor = arrayStart;
    while(cursor < arrayEnd){
        
        std::size_t objectStart = input.find('{', cursor);
        
        if(objectStart == std::string::npos || objectStart > arrayEnd){
            break;
        }

        std::string object = objectSlice(input, objectStart);
        int x = extractInt(object, "\"x\"", -1);
        int y = extractInt(object, "\"y\"", -1);
        int elevation = extractInt(object, "\"elevation\"", 100);
        std::string fuel = extractString(object, "\"fuel\"", "grassland");

        if (grid.inBounds( x , y)){
            
            grid.setCellTerrain(x, y, fuel, elevation);
        
        }

        cursor = objectStart + object.size();
    }
}

Coordinate extractFireOrigin(const std::string& input){
    std::size_t originKey = input.find("\"fire_origin\"");
    if(originKey == std::string::npos){
        
        return Coordinate(3, 2);
    
    }

    std::size_t objectStart = input.find('{', originKey);
    std::string object = objectSlice(input, objectStart);

    return Coordinate(
        
        extractInt(object, "\"x\"", 3),
        extractInt(object, "\"y\"", 2)
    
    );
}

}  

int main(int argc, char* argv[]){
    std::string inputFile = "data/input_sample.json";
    
    if(argc > 1){
        
        inputFile = argv[1];
    
    }

    try{
       
        std::string content = FileReader::readFile(inputFile);
        if(content == "FILE_ERROR"){
            
            throw std::runtime_error("Input file could not be opened: " + inputFile);
        
        }

        int width = extractInt(content, "\"width\"", 8);
        int height = extractInt(content, "\"height\"", 6);

        Grid grid(width , height);
        applyTerrainCells(content, grid);

        std::string windDirection = extractString(content, "\"direction\"", "E");
        
        int windSpeed = extractInt(content, "\"speed\"", 15);
        
        grid.setWind(windDirection, windSpeed);

        Coordinate fireOrigin = extractFireOrigin(content);
        if(grid.inBounds(fireOrigin.x, fireOrigin.y)){
            grid.getCell(fireOrigin.x, fireOrigin.y).ignite();
        }

        Firefighter firebreakCrew(5, 2);
        if(grid.inBounds(firebreakCrew.getX() , firebreakCrew.getY())){
        
            firebreakCrew.createFirebreak(&grid);
                
        }

        FireSimulator simulator(&grid);

        std::cout << "Initial wildfire Map:\n";
        grid.printGrid();

        for(int step =1 ; step <= 3 ; step++){
            simulator.spreadOneStep();
            
            std::cout << "\nAfter step " << step << ":\n";
            
            grid.printGrid();
        
        }

        
        Firefighter groundCrew(4, 1);
        
        
        if(grid.inBounds(groundCrew.getX(), groundCrew.getY())){
            groundCrew.suppress(&grid);
        }

        std::cout << "\nAfter direct suppression at (4, 1):\n";
        
        grid.printGrid();

        grid.writeStateJson("frontend/state.json");
        
        std::cout << "\nFrontend state written to frontend/state.json\n";
        
        return 0;
    }catch(const std::exception& error){
        std::cerr << "Error: " << error.what() << std::endl;
    
        return 1;
    
    }


}
