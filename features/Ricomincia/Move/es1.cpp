#include <vector>
#include <utility>

std::vector<int> v1 = {1, 2, 3, 4, 5};

std::vector<int> v2 = std::move(v1);