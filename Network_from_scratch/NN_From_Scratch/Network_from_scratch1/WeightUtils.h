#ifndef WEIGHTUTILS_H
#define WEIGHTUTILS_H

#include <vector>

#include "eigen/Eigen/Dense"

// Random initialization of weights and biases based on layer sizes
std::vector<Eigen::MatrixXd> initWeights(const std::vector<int>& layers);
std::vector<Eigen::VectorXd> initBiases(const std::vector<int>& layers);

// Optional: custom weight/bias for demo/testing
std::vector<Eigen::MatrixXd> customWeights();
std::vector<Eigen::VectorXd> customBiases();

#endif
