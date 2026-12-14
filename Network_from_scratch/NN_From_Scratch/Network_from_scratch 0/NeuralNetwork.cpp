#include "NeuralNetwork.h"

using namespace Eigen;

NeuralNetwork::NeuralNetwork(const std::vector<int>& layerSizes,
                             const std::vector<MatrixXd>& initWeights,
                             const std::vector<VectorXd>& initBiases)
    : layers(layerSizes), weights(initWeights), biases(initBiases) {}

VectorXd NeuralNetwork::relu(const VectorXd& x) {
    return x.cwiseMax(0.0);
}

VectorXd NeuralNetwork::forward(const VectorXd& input) {
    VectorXd a = input;
    for (size_t i = 0; i < weights.size(); ++i) {
        a = weights[i] * a + biases[i];
        if (i != weights.size() - 1) // skip ReLU on final layer
            a = relu(a);
    }
    return a;
}
