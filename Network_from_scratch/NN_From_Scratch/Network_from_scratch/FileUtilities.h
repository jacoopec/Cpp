#include <iostream>
#include "eigen/Eigen/Dense"

std::vector<Eigen::VectorXd> loadTrainingData(const std::string& filename,int inputSize, int outputSize,  std::vector<Eigen::VectorXd>& inputs, std::vector<Eigen::VectorXd>& targets);