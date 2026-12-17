#include <iostream>
#include <memory>
#include <utility>

class DetectionStrategy {
public:
    virtual void detect() = 0;

    virtual ~DetectionStrategy() = default;
};

class ThresholdDetection : public DetectionStrategy {
public:
    void detect() override {
        std::cout << "Threshold detection\n";
    }
};

class EdgeDetection : public DetectionStrategy {
public:
    void detect() override {
        std::cout << "Edge detection\n";
    }
};

class ContourDetection : public DetectionStrategy {
public:
    void detect() override {
        std::cout << "Contour detection\n";
    }
};

class ImageProcessor {
private:
    std::unique_ptr<DetectionStrategy> strategy;

public:
    ImageProcessor(
        std::unique_ptr<DetectionStrategy> s
    ) : strategy(std::move(s)) {}

    void setStrategy(
        std::unique_ptr<DetectionStrategy> s
    ) {
        strategy = std::move(s);
    }

    void process() {
        if (strategy)
            strategy->detect();
    }
};



int main() {
    ImageProcessor processor(
        std::make_unique<ThresholdDetection>()
    );

    processor.process();

    processor.setStrategy(
        std::make_unique<EdgeDetection>()
    );

    processor.process();

    processor.setStrategy(
        std::make_unique<ContourDetection>()
    );

    processor.process();
}