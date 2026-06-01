CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude

TARGET = wildfire_sim
TEST_TARGET = test_runner

CORE_SRC = \
	src/core/Cell.cpp \
	src/core/Grid.cpp \
	src/core/FireSimulator.cpp \
	src/core/Coordinate.cpp \
	src/core/Firefighter.cpp \
	src/data_structures/TerrainGraph.cpp \
	src/utils/FileReader.cpp

APP_SRC = src/main.cpp $(CORE_SRC)
TEST_SRC = tests/test_main.cpp $(CORE_SRC)

all:
	
	$(CXX) $(CXXFLAGS) $(APP_SRC) -o $(TARGET)

run: all
	
	./$(TARGET)

test:
	$(CXX) $(CXXFLAGS) $(TEST_SRC) -o $(TEST_TARGET)
	
	./$(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET) *.o frontend/state.json

deps:
	@echo "No external dependencies required. "

docs:
	@if command -v doxygen >/dev/null 2>&1; then doxygen Doxyfile; else echo " Doxygen is not installed ; skipping docs generation. "; fi

submit: clean
	zip -9 -r GroupXX_09.zip . -x "*.git*" "*.vscode*" "*.exe" "*.o" "build/*" "bin/*" "node_modules/*" "__pycache__/*"

.PHONY: all run test clean deps docs submit
