#include "../../include/utils/FileReader.h"

#include <fstream>
#include <sstream>

std::string FileReader::readFile(std::string filePath){

    std::ifstream file(filePath);

    if (!file.is_open()){

        return "FILE_ERROR";
    }

    std::stringstream buffer;

    buffer << file.rdbuf();

    file.close();

    return buffer.str();



}