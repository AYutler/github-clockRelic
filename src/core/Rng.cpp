#include "Rng.hpp"

#include <algorithm>
#include <chrono>

Rng::Rng(unsigned int seed) : engine_(seed), seed_(seed) {
    if (seed == 0) {
        std::random_device rd;
        seed_ = static_cast<unsigned int>(rd()) ^
                static_cast<unsigned int>(
                    std::chrono::high_resolution_clock::now().time_since_epoch().count());
        engine_.seed(seed_);
    }
}

unsigned int Rng::seed() const {
    return seed_;
}

int Rng::range(int lo, int hi) {
    if (hi <= lo) {
        return lo;
    }
    std::uniform_int_distribution<int> dist(lo, hi);
    return dist(engine_);
}

bool Rng::chance(double probability) {
    if (probability <= 0.0) {
        return false;
    }
    if (probability >= 1.0) {
        return true;
    }
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    return dist(engine_) < probability;
}

void Rng::shuffle(std::vector<int>& values) {
    std::shuffle(values.begin(), values.end(), engine_);
}
