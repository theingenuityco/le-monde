#pragma once

/// Represents the intensity level of mutations in the NEAT algorithm.
/// LOW: Used for minor mutations that make small adjustments
/// HIGH: Used for major mutations that can significantly change the network
enum class MutationLevel {
    LOW,
    HIGH,
};

/// The Mutation class manages mutation probabilities and values for the NEAT algorithm.
/// It provides different mutation values and probabilities based on the mutation level,
/// allowing for both minor adjustments (LOW) and major changes (HIGH) to the neural network.
class Mutation {
    public:
        /// The mutation value used for low-intensity mutations
        const double value_low;
        /// The mutation value used for high-intensity mutations
        const double value_high;

        /// Creates a new Mutation instance with specified values for both mutation levels
        /// @param value_low The mutation value for low-intensity mutations
        /// @param value_high The mutation value for high-intensity mutations
        Mutation(const double value_low, const double value_high);

        /// Returns the appropriate mutation value based on the specified mutation level
        /// @param level The mutation level (LOW or HIGH) to get the value for
        /// @return The mutation value corresponding to the specified level
        double getValue(MutationLevel level) const;

        /// Determines whether a mutation should occur based on the mutation level
        /// @param level The mutation level to check
        /// @return true if a mutation should occur, false otherwise
        bool shouldMutate(MutationLevel level) const;
};
