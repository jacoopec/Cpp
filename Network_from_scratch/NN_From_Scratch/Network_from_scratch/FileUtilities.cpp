
#include <fstream>
#include <sstream>
#include <iostream>

#include "eigen/Eigen/Dense"


void loadTrainingData(const std::string& filename,
                      int inputSize,
                      int outputSize,
                      std::vector<Eigen::VectorXd>& inputs,
                      std::vector<Eigen::VectorXd>& targets) {
    std::ifstream file(filename);
    std::string line;

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::vector<double> values;
        double value;
        while (ss >> value)
            values.push_back(value);

        if (values.size() != inputSize + outputSize) {
            std::cerr << "Invalid row size: " << line << std::endl;
            continue;
        }

        Eigen::VectorXd input(inputSize);
        Eigen::VectorXd target(outputSize);
        for (int i = 0; i < inputSize; ++i)
            input[i] = values[i];
        for (int i = 0; i < outputSize; ++i)
            target[i] = values[inputSize + i];

        inputs.push_back(input);
        targets.push_back(target);
    }
}
