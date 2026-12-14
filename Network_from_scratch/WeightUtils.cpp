#include "WeightUtils.h"
#include <random>

using namespace std;
using namespace Eigen;

std::vector<MatrixXd> initWeights(const vector<int>& layers) {
    vector<MatrixXd> weights;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::normal_distribution<> dist(0, 1);

    for (size_t i = 1; i < layers.size(); ++i) {
        MatrixXd w(layers[i], layers[i - 1]);
        w = MatrixXd::NullaryExpr(w.rows(), w.cols(), [&]() { return dist(gen); });
        weights.push_back(w);
    }
    return weights;
}

std::vector<VectorXd> initBiases(const vector<int>& layers) {
    vector<VectorXd> biases;
    for (size_t i = 1; i < layers.size(); ++i) {
        VectorXd b = VectorXd::Zero(layers[i]);
        biases.push_back(b);
    }
    return biases;
}
