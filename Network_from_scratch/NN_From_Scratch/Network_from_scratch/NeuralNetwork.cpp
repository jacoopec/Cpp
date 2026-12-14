#include "NeuralNetwork.h"

using namespace Eigen;

NeuralNetwork::NeuralNetwork(const std::vector<int>& layerSizes,
                             const std::vector<MatrixXd>& initWeights,
                             const std::vector<VectorXd>& initBiases)
    : layers(layerSizes), weights(initWeights), biases(initBiases) {}

VectorXd NeuralNetwork::relu(const VectorXd& x) {
    return x.cwiseMax(0.0);
}

Eigen::VectorXd NeuralNetwork::forward(const Eigen::VectorXd& input) {
    lastActivations.clear();
    lastZs.clear();

    Eigen::VectorXd a = input;
    lastActivations.push_back(a); // input is first activation

    for (size_t i = 0; i < weights.size(); ++i) {
        Eigen::VectorXd z = weights[i] * a + biases[i];
        lastZs.push_back(z);

        if (i != weights.size() - 1) {
            a = relu(z);
        } else {
            a = z;  // linear output
        }

        lastActivations.push_back(a);
    }

    return lastActivations.back(); // final output
}

void NeuralNetwork::trainSample(const Eigen::VectorXd& input,
                                 const Eigen::VectorXd& target,
                                 double learningRate) {
    Eigen::VectorXd output = forward(input); // caches activations and zs

    std::vector<Eigen::VectorXd> delta(weights.size());

    // -------- Output Layer Delta (Loss Derivative * Activation Derivative) --------
    Eigen::VectorXd dLoss = output - target;
    delta.back() = dLoss; // no activation at output layer (linear)

    // -------- Hidden Layers Backpropagation --------
    for (int l = static_cast<int>(weights.size()) - 2; l >= 0; --l) {
        Eigen::VectorXd dRelu = lastZs[l].unaryExpr([](double z) { return z > 0 ? 1.0 : 0.0; });
        delta[l] = (weights[l + 1].transpose() * delta[l + 1]).cwiseProduct(dRelu);
    }

    // -------- Gradient Descent Step --------
    for (size_t l = 0; l < weights.size(); ++l) {
        Eigen::MatrixXd dW = delta[l] * lastActivations[l].transpose();
        Eigen::VectorXd dB = delta[l];

        weights[l] -= learningRate * dW;
        biases[l] -= learningRate * dB;
    }
}


