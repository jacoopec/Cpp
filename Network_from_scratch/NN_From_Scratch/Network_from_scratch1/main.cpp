#include <iostream>
#include <vector>
#include "NeuralNetwork.h"
#include "FileUtilities.h"

#include "eigen/Eigen/Dense"
#include "NeuralNetwork.h"
#include "WeightUtils.h"
#include <iostream>

using namespace Eigen;
using namespace std;

int main() {
    vector<int> layers = {3, 4, 2};

    // Random weights and biases
    auto weights = initWeights(layers);
    auto biases = initBiases(layers);


    // Creating the network 
    NeuralNetwork net(layers, weights, biases);

    std::vector<Eigen::VectorXd> inputData, targetData;
    loadTrainingData("train_data.txt", layers[0], layers.back(), inputData, targetData);

    // Train loop
    for (int epoch = 0; epoch < 1000; ++epoch) {
        for (size_t i = 0; i < inputData.size(); ++i) {
            net.trainSample(inputData[i], targetData[i], 0.01);
        }
    }

    //Providing input to the network
    VectorXd input(3); input << 1.0, 2.0, 3.0;

    //Printing results
    VectorXd output = net.forward(input);
    cout << "Output:\n" << output << endl;

    return 0;
}
