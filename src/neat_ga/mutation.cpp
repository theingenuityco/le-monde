#include <mutation.hpp>


Mutation::Mutation(double value_low, double value_high) {
    this->value_low = value_low;
    this->value_high = value_high;
}

double Mutation::get_mutation_value() {
    return rand() * (value_high - value_low) + value_low;
}

bool Mutation::should_mutate(MutationLevel level) {
    return rand() < level;
}