#include "genome.hpp"

enum class MutationLevel {
    LOW,
    HIGH,
};

class Mutation {
    public:
        double value_low;
        double value_high;
        Mutation(double value_low, double value_high);
        double get_mutation_value();
        bool should_mutate(MutationLevel);
};
