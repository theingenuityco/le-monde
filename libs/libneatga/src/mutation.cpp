#include <random>
#include "mutation.hpp"

Mutation::Mutation(double value_low, double value_high) {
    this->value_low = value_low;
    this->value_high = value_high;
}

double Mutation::get_value(MutationLevel level) {
    return (level == MutationLevel::LOW) ? value_low : value_high;
}

bool Mutation::should_mutate(MutationLevel level) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    return dist(gen) < get_value(level);
}
