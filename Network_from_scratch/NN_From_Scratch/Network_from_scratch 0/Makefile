# Compiler and flags
CXX = g++
CXXFLAGS = -O2 -std=c++14

# Path to Eigen (edit this to point to your Eigen directory)
EIGEN_PATH = ./

# Source files
SRCS = main.cpp NeuralNetwork.cpp
OBJS = $(SRCS:.cpp=.o)

# Output executable
TARGET = neural_net

# Default rule
all: $(TARGET)

# Link object files
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -I$(EIGEN_PATH) -o $@ $^

# Compile .cpp to .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -I$(EIGEN_PATH) -c $< -o $@

# Clean build files
clean:
	rm -f $(OBJS) $(TARGET)
