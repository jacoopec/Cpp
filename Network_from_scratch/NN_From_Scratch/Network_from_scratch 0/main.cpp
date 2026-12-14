#include <iostream>
#include <vector>
#include "NeuralNetwork.h"

#include "eigen/Eigen/Dense"

int main() {
    std::vector<int> layers = {3, 4, 2};  // 3 input → 4 hidden → 2 output

    // Initialize weights and biases
    Eigen::MatrixXd w1(4, 3);
    w1 << 0.1, 0.2, 0.3,
          0.4, 0.5, 0.6,
          0.7, 0.8, 0.9,
          1.0, 1.1, 1.2;

    Eigen::MatrixXd w2(2, 4);
    w2 << 0.1, 0.2, 0.3, 0.4,
          0.5, 0.6, 0.7, 0.8;

    Eigen::VectorXd b1(4); b1 << 0.1, 0.1, 0.1, 0.1;
    Eigen::VectorXd b2(2); b2 << 0.2, 0.2;

    std::vector<Eigen::MatrixXd> weights = {w1, w2};
    std::vector<Eigen::VectorXd> biases = {b1, b2};

    NeuralNetwork net(layers, weights, biases);

    Eigen::VectorXd input(3); input << 1.0, 2.0, 3.0;

    Eigen::VectorXd output = net.forward(input);
    std::cout << "Output:\n" << output << std::endl;

    return 0;
}
