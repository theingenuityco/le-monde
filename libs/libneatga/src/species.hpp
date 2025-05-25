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

// Parameters to configure the species behavior
struct SpeciesParams {
    // -- SPAWN PARAMETERS --
    const size_t poolSizeMax;       // Maximum size of the pool of members new members are spawned from
    const bool useLeaderAsRep;      // Whether to use the leader as the species representative
    const bool useRandomMating;     // Whether to use random mating

    // -- GENERATION THRESHOLDS --
    const size_t gensNoImprovement; // Number of generations a species can go without improvement before it is considered stale
    const size_t gensHighMutation;  // Number of generations a species can go without improvement before its mutation rate is increased
    
    // -- AGE BASED FITNESS MODIFIERS --
    const double bonusYouth;        // Bonus factor for young species
    const double penaltyOld;        // Penalty factor for old species
    const size_t ageOld;            // Age threshold at which old species are penalized
};
// struct SpeciesParams {
//     // -- SPAWN PARAMETERS --
//     const size_t poolSizeMax = 32;        // Maximum size of the pool of members new members are spawned from
//     const bool useLeaderAsRep = false;      // Whether to use the leader as the species representative
//     const bool useRandomMating = true;      // Whether to use random mating

//     // -- GENERATION THRESHOLDS --
//     const size_t gensNoImprovement = 8;  // Number of generations a species can go without improvement before it is considered stale
//     const size_t gensHighMutation = 4;   // Number of generations a species can go without improvement before its mutation rate is increased
    
//     // -- AGE BASED FITNESS MODIFIERS --
//     const double bonusYouth = 1.3;          // Bonus factor for young species
//     const double penaltyOld = 0.8;          // Penalty factor for old species
//     const size_t ageOld = 7;             // Age threshold at which old species are penalized
// };

// A Species represents a group of similar genomes in the NEAT algorithm.
// Species are used to group structurally similar networks together, enabling
// fitness sharing where the fitness of individual members contributes to the
// fitness of the entire species. This in turn determines how many new members
// the species will spawn in the next generation.
class Species {
public:
    static const SpeciesParams& speciesParams;
    std::string speciesId;
    std::vector<Genome> members;
    size_t spawnCount;

    Species(const std::string speciesId);
    
    Genome* addGenome(const Genome genome);
    void trimMembers();
    std::vector<const Genome*> getAliveMembers() const;
    std::vector<const Genome*> getDeadMembers() const;
    std::vector<const Genome*> getPoolMembers() const;
    std::optional<GenomeBuilder> spawnElite(Innovations& innovations) const;
    std::optional<GenomeBuilder> spawnMate(Innovations& innovations);
    std::optional<GenomeBuilder> spawnAsex(Innovations& innovations);

    const Genome* getLeader() const;
    const Genome* getRep() const;
    double getBestEverFitness() const;

    size_t getAge() const;
    size_t getNumGensNoImprovement() const;
    MutationLevel getMutationRate() const;
    bool canObliterate() const;
    
    double getAvgFitness() const;
    double getAvgAdjustedFitness() const;
};

