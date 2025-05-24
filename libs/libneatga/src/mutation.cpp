#include <random>
#include "mutation.hpp"

Mutation::Mutation(const double value_low, const double value_high)
    : value_low(value_low), 
      value_high(value_high) {}

double Mutation::getValue(MutationLevel level) const {
    return (level == MutationLevel::LOW) ? value_low : value_high;
}

bool Mutation::shouldMutate(MutationLevel level) const {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    return dist(gen) < getValue(level);
}
