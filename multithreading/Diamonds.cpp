#include <iostream>
#include <queue>
#include <string>
#include <vector>
#include <random>
#include <cmath>
#include <thread>

void generateLines(std::queue<std::string>& q,
                   int width, int height, int numShapes) {

    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<int> randomX(0, width - 1);
    std::uniform_int_distribution<int> randomY(0, height - 1);
    std::uniform_int_distribution<int> randomSize(1, 3);
    std::uniform_int_distribution<int> randomSymbol(0, 1);

    // Create an empty grid
    std::vector<std::string> grid(
        height, std::string(width, '-')
    );

    // Generate random shapes
    for (int i = 0; i < numShapes; i++) {
        int cx = randomX(gen);
        int cy = randomY(gen);
        int radius = randomSize(gen);

        char symbol = randomSymbol(gen) ? '#' : '%';

        // Draw a diamond
        for (int dy = -radius; dy <= radius; dy++) {
            int halfWidth = radius - std::abs(dy);

            for (int dx = -halfWidth; dx <= halfWidth; dx++) {
                int x = cx + dx;
                int y = cy + dy;

                if (x >= 0 && x < width &&
                    y >= 0 && y < height) {
                    grid[y][x] = symbol;
                }
            }
        }
    }

    // Insert each line into the queue
    for (const auto& line : grid) {
        q.push(line);
    }

    for (const auto& line : grid) {
        {
            // std::lock_guard<std::mutex> lock(mtx);
            q.push(line);
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        // cv.notify_one();
    }
}

int main() {
    std::queue<std::string> buffer;

    std::thread t(generateLines, std::ref(buffer), 30, 12, 5);

    t.join();
    while (!buffer.empty()) {
        std::cout << buffer.front() << '\n';
        buffer.pop();
    }

}