# Compiler and flags
CXX = g++
CXXFLAGS = -O2 -std=c++14

# Path to Eigen
EIGEN_PATH = ./eigen

# Source files
SRCS = main.cpp NeuralNetwork.cpp WeightUtils.cpp
OBJS = $(SRCS:.cpp=.o)
TARGET = neural_net

# Build target
all: $(TARGET)

# Link object files
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -I$(EIGEN_PATH) -o $@ $^

# Compile each .cpp file into .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -I$(EIGEN_PATH) -c $< -o $@

# Clean build
clean:
	rm -f $(OBJS) $(TARGET)
