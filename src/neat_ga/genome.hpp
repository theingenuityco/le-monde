#pragma once

#include <unordered_map>
#include <vector>
#include <memory>
#include "innovations.hpp"
#include "link.hpp"
#include "neuron.hpp"

/// Unique identifier for a genome
typedef unsigned int GenomeId;

/// Parameters that control the behavior of genomes and their mutations
struct GenomeParams {
    // Network structure parameters
    size_t numInputs;
    size_t numOutputs;
    size_t numHidden;
    size_t maxNeurons;
    size_t maxLinks;

    // Mutation rates
    double probAddLink;
    double probWeightMut;
    double probWeightReplaced;
    double probActivationMut;

    // Weight and activation parameters
    double weightRange;
    double weightShiftDeviation;
    double activationShiftDeviation;

    // Coefficients for compatibility calculation
    double coeffExcess;      // Coefficient for excess genes
    double coeffDisjoint;    // Coefficient for disjoint genes
    double coeffWeight;      // Coefficient for weight differences

    // Number of attempts to find a suitable link for splitting
    size_t numAttempts;
};

/// The GenomeBuilder class is used to incrementally construct a Genome by adding neurons and links,
/// setting its ID and generation, and performing mutations before finalizing the Genome instance.
/// It acts as a builder pattern for assembling the genome's structure and properties.
class GenomeBuilder {
private:
    /// NEAT parameters that control mutation rates, network structure, and evolution settings
    const GenomeParams params;
    /// Unique identifier for the genome, incremented for each new genome created
    GenomeId genomeId;
    /// Collection of neurons in the network, mapped by their unique IDs
    std::unordered_map<NeuronId, Neuron> neurons;
    /// Connections between neurons, mapped by their innovation IDs
    std::unordered_map<InnovationId, Link> links;
    /// The generation number this genome belongs to in the evolutionary process
    size_t generation;
    /// Whether this genome is currently active in the population
    bool isActive;
    /// Performance score of the genome, used for selection and crossover
    float fitness;

    /// Attempts to create a new valid link between two neurons, if possible.
    void createNewLink(Innovations* innovations);
    /// Attempts to create a loop link (self-connection) for a valid neuron.
    void createLoopLink(Innovations* innovations);
    /// Attempts to create a direct connection from an input/bias neuron to an output neuron.
    void createDirectLink(Innovations* innovations);
    /// Randomly disables an enabled link in the builder.
    void disableLink();
    /// Attempts to split an existing link by inserting a new neuron and two new links.
    void createNewNeuron(Innovations* innovations);
    /// Mutates the weights of the links in the builder according to mutation rates.
    void mutateWeights(const MutationRate* mutationRate);
    /// Mutates the activation response of the neurons in the builder.
    void mutateActivationResponse(const MutationRate* mutationRate);

public:
    /// Creates a new GenomeBuilder with the given parameters.
    GenomeBuilder(const Params* params);
    
    /// Sets the genome ID for the builder.
    GenomeBuilder& setGenomeId(GenomeId genomeId);
    
    /// Sets the generation for the builder.
    GenomeBuilder& setGeneration(size_t generation);
    
    /// Adds a neuron to the builder.
    GenomeBuilder& addNeuron(const Neuron& neuron);
    
    /// Adds a link to the builder.
    GenomeBuilder& addLink(const Link& link);
    
    /// Mutates the genome under construction according to the mutation rates and parameters.
    GenomeBuilder& mutate(const MutationRate* mutationRate, Innovations* innovations);
    
    /// Finalizes and builds the Genome from the builder's current state.
    Genome build();
};

/// The Genome class encodes the neurons and links that make up a Neural Network.
/// It provides the functionality to mutate itself, make a copy of itself and all its
/// neurons and links, and it has a method to be combined with another genome (crossover).
/// It also supports compatibility scoring for speciation.
class Genome {
private:
    /// NEAT parameters that control mutation rates, network structure, and evolution settings
    const Params* params;
    /// Unique identifier for the genome, incremented for each new genome created
    GenomeId genomeId;
    /// Collection of neurons in the network, mapped by their unique IDs
    std::unordered_map<NeuronId, Neuron> neurons;
    /// Connections between neurons, mapped by their innovation IDs
    std::unordered_map<InnovationId, Link> links;
    /// The generation number this genome belongs to in the evolutionary process
    size_t generation;
    /// Performance score of the genome, used for selection and crossover
    float fitness;
    /// Whether this genome is currently active in the population
    bool isActive;

    /// Returns a blank GenomeBuilder for constructing a new genome.
    static GenomeBuilder builder(const Params* params);
    
    /// Returns the innovation IDs of all enabled links in the genome.
    std::vector<InnovationId> getEnabledInnovs() const;

public:
    /// Creates a new Genome from the given parameters, neurons, links, and generation.
    Genome(
        const Params* params,
        GenomeId genomeId,
        const std::unordered_map<NeuronId, Neuron>& neurons,
        const std::unordered_map<InnovationId, Link>& links,
        size_t generation
    );

    /// Returns a GenomeBuilder initialized with a copy of this genome's neurons and links.
    GenomeBuilder cloneBuilder() const;

    /// Perform a NEAT crossover with another genome. Most neurons and links will be inherited
    /// from the more fit genome, but if a neuron or link exists in both genomes, there is a chance
    /// that the version from the less fit parent is inherited.
    GenomeBuilder crossover(const Genome& mate) const;

    /// Calculates how similar this genome is to another genome according to the NEAT compatibility formula.
    /// This is used for speciation.
    float getCompatibilityScore(const Genome& other) const;

    // Getters
    GenomeId getId() const { return genomeId; }
    size_t getGeneration() const { return generation; }
    float getFitness() const { return fitness; }
    bool isActive() const { return isActive; }
    const std::unordered_map<NeuronId, Neuron>& getNeurons() const { return neurons; }
    const std::unordered_map<InnovationId, Link>& getLinks() const { return links; }

    // Setters
    void setFitness(float fitness) { this->fitness = fitness; }
    void setActive(bool active) { this->isActive = active; }

    // Comparison operators
    bool operator==(const Genome& other) const { return genomeId == other.genomeId; }
    bool operator<(const Genome& other) const { return fitness < other.fitness; }
};
