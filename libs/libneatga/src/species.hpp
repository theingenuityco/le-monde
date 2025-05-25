#pragma once

#include <string>
#include <vector>
#include <memory>
#include <random>
#include "genome.hpp"
#include "innovations.hpp"
#include "mutation.hpp"

// Unique identifier for the species, is a string of the form "{generation}_{genome_id}"
using SpeciesId = std::string;

/// Parameters to configure the species behavior
struct SpeciesParams {
    /// Maximum size of the pool of members new members are spawned from
    const size_t poolSizeMax;
    
    /// Whether to use the leader as the species representative
    const bool useLeaderAsRep;
    
    /// Whether to use random mating for genome reproduction
    const bool useRandomMating;

    /// Number of generations a species can go without improvement before it is considered stale
    const size_t gensNoImprovement;
    
    /// Number of generations a species can go without improvement before its mutation rate is increased
    const size_t gensHighMutation;
    
    /// Bonus factor applied to fitness for young species
    const double bonusYouth;
    
    /// Penalty factor applied to fitness for old species
    const double penaltyOld;
    
    /// Age threshold at which old species are penalized
    const size_t ageOld;
};

/// A Species represents a group of similar genomes in the NEAT algorithm.
/// Species are used to group structurally similar networks together, enabling
/// fitness sharing where the fitness of individual members contributes to the
/// fitness of the entire species. This in turn determines how many new members
/// the species will spawn in the next generation.
class Species {
public:
    static const SpeciesParams& speciesParams;
    std::string speciesId;
    std::vector<Genome> members;
    size_t spawnCount;

    /// Creates a new Species instance
    /// @param speciesId The unique identifier for this species
    Species(const std::string speciesId);
    
    /// Adds a genome to the species
    /// @param genome The genome to add
    /// @return Pointer to the added genome
    Genome* addGenome(const Genome genome);

    /// Removes excess members from the species based on fitness
    void trimMembers();

    /// Gets all active members in the species
    /// @return Vector of pointers to active genomes
    std::vector<const Genome*> getAliveMembers() const;

    /// Gets all inactive members in the species
    /// @return Vector of pointers to inactive genomes
    std::vector<const Genome*> getDeadMembers() const;

    /// Gets all members that can be used for spawning new genomes
    /// @return Vector of pointers to genomes in the breeding pool
    std::vector<const Genome*> getPoolMembers() const;

    /// Creates a new genome by cloning the best member
    /// @param innovations Reference to the innovations tracker
    /// @return Optional GenomeBuilder for the elite spawn
    std::optional<GenomeBuilder> spawnElite(Innovations& innovations) const;

    /// Creates a new genome by mating two members
    /// @param innovations Reference to the innovations tracker
    /// @return Optional GenomeBuilder for the mate spawn
    std::optional<GenomeBuilder> spawnMate(Innovations& innovations);

    /// Creates a new genome by cloning and mutating a member
    /// @param innovations Reference to the innovations tracker
    /// @return Optional GenomeBuilder for the asexual spawn
    std::optional<GenomeBuilder> spawnAsex(Innovations& innovations);

    /// Gets the best performing genome in the species
    /// @return Pointer to the leading genome
    const Genome* getLeader() const;

    /// Gets the representative genome for the species
    /// @return Pointer to the representative genome
    const Genome* getRep() const;

    /// Gets the best fitness ever achieved by any member
    /// @return The highest fitness value
    double getBestEverFitness() const;

    /// Gets the age of the species in generations
    /// @return Number of generations the species has existed
    size_t getAge() const;

    /// Gets the number of generations without improvement
    /// @return Number of generations since last fitness improvement
    size_t getNumGensNoImprovement() const;

    /// Gets the current mutation rate for the species
    /// @return Current mutation level
    MutationLevel getMutationRate() const;

    /// Checks if the species should be removed
    /// @return True if the species should be obliterated
    bool canObliterate() const;
    
    /// Calculates the average fitness of all members
    /// @return Average fitness value
    double getAvgFitness() const;

    /// Calculates the age-adjusted average fitness
    /// @return Adjusted average fitness value
    double getAvgAdjustedFitness() const;
};
