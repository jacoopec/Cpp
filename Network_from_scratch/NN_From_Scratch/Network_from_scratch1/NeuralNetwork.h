#ifndef NEURALNETWORK_H
#define NEURALNETWORK_H

#include <vector>
#include "eigen/Eigen/Dense"

class NeuralNetwork {
public:
    std::vector<Eigen::MatrixXd> weights;
    std::vector<Eigen::VectorXd> biases;
    std::vector<int> layers;
    std::vector<Eigen::VectorXd> lastActivations;
    std::vector<Eigen::VectorXd> lastZs; 
    void trainSample(const Eigen::VectorXd& input,
                                 const Eigen::VectorXd& target,
                                 double learningRate);


    NeuralNetwork(const std::vector<int>& layerSizes,
                  const std::vector<Eigen::MatrixXd>& initWeights,
                  const std::vector<Eigen::VectorXd>& initBiases);

    Eigen::VectorXd forward(const Eigen::VectorXd& input);

private:
    Eigen::VectorXd relu(const Eigen::VectorXd& x);
};

#endif
