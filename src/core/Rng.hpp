#pragma once

#include <random>
#include <vector>

// 可复现的随机数封装：同一 seed 产生同一序列，便于测试与平衡模拟。
class Rng {
public:
    explicit Rng(unsigned int seed = 0);
    unsigned int seed() const;

    int range(int lo, int hi);       // 闭区间 [lo, hi]
    bool chance(double probability); // probability ∈ [0,1]

    template <typename T>
    const T& pick(const std::vector<T>& values) {
        return values[static_cast<std::size_t>(range(0, static_cast<int>(values.size()) - 1))];
    }

    void shuffle(std::vector<int>& values);

private:
    std::mt19937 engine_;
    unsigned int seed_;
};
