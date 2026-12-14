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

// Optional custom hard-coded example
std::vector<MatrixXd> customWeights() {
    MatrixXd w1(4, 3);
    w1 << 0.1, 0.2, 0.3,
          0.4, 0.5, 0.6,
          0.7, 0.8, 0.9,
          1.0, 1.1, 1.2;

    MatrixXd w2(2, 4);
    w2 << 0.1, 0.2, 0.3, 0.4,
          0.5, 0.6, 0.7, 0.8;

    return {w1, w2};
}

std::vector<VectorXd> customBiases() {
    VectorXd b1(4); b1 << 0.1, 0.1, 0.1, 0.1;
    VectorXd b2(2); b2 << 0.2, 0.2;
    return {b1, b2};
}
