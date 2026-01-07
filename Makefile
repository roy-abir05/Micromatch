# Compiler Settings
CXX = g++
# Flags:
# -std=c++17: Use modern C++ standard
# -Wall -Wextra: Enable all warnings (catch potential bugs)
# -O3: Maximum Optimization (Crucial for HFT/Performance projects)
# -I include: Look for headers in the 'include' folder
CXXFLAGS = -std=c++17 -Wall -Wextra -O3 -I include

# Source and Object files
SRC = src/main.cpp src/OrderBook.cpp
OBJ = $(SRC:.cpp=.o)

# The Output Binary Name
TARGET = market_engine

# Default Target (what runs when you just type 'make')
all: $(TARGET)

# Link Step: Combine object files into binary
$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

# Compile Step: Turn .cpp into .o
# $< is the source file, $@ is the output file
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean Up: Remove binaries and object files
clean:
	rm -f src/*.o $(TARGET)

bench:
	$(CXX) $(CXXFLAGS) -D BENCHMARK_MODE -o market_benchmark src/main.cpp src/OrderBook.cpp