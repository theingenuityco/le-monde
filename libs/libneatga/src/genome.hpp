#pragma once

#include <unordered_map>
#include <vector>
#include <memory>
#include "innovations.hpp"
#include "link.hpp"
#include "neuron.hpp"
#include "mutation.hpp"

// Forward declarations to resolve circular dependencies
class GenomeBuilder;

/// Unique identifier for a genome
typedef unsigned int GenomeId;

/// Parameters that control the behavior of genomes and their mutations
struct GenomeParams {
    /// Number of input neurons in the network
    const size_t numInputs;
    /// Number of output neurons in the network
    const size_t numOutputs;

    /// Probability of adding a new neuron
    const Mutation probAddNewNeuron;
    /// Probability of mutating a neuron's activation function
    const Mutation probActivationMut;
    /// Probability of adding a new link
    const Mutation probAddNewLink;
    /// Probability of disabling a link
    const Mutation probDisableLink;
    /// Probability for a loop link
    const Mutation probAddLoopLink;
    /// Probability of adding a direct link
    const Mutation probAddDirectLink;
    /// Probability of mutating a link's weight
    const Mutation probWeightMut;
    /// Probability of replacing a link's weight
    const Mutation probWeightReplaced;

    /// Default activation function
    const double defaultActivationCurve;

    /// Range of possible weight values
    const double wRange;
    /// Standard deviation for weight shifts during mutation
    const double weightShiftDeviation;
    /// Standard deviation for activation function shifts during mutation
    const double activationShiftDeviation;

    /// Coefficient for excess genes in compatibility calculation
    const double coeffExcess;
    /// Coefficient for disjoint genes in compatibility calculation
    const double coeffDisjoint;
    /// Coefficient for matched genes in compatibility calculation
    const double coeffMatched;
    /// Threshold for species compatibility
    const double speciesBoundary;

    /// Number of attempts to find a suitable link for splitting
    const size_t numTriesFindLink;
    /// Probability of swapping genes during crossover
    const double geneSwapRate;
    /// Whether to prevent feedback connections
    const bool noFeedback;
    /// Whether to prevent chaining of hidden neurons
    const bool preventChaining;
    /// Threshold for chaining prevention
    const size_t chainThreshold;
};



/// The Genome class encodes the neurons and links that make up a Neural Network.
/// It provides the functionality to mutate itself, make a copy of itself and all its
/// neurons and links, and it has a method to be combined with another genome (crossover).
/// It also supports compatibility scoring for speciation.
class Genome {
public:
    /// NEAT parameters that control mutation rates, network structure, and evolution settings
    static const GenomeParams& genomeParams;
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

    /// Returns a blank GenomeBuilder for constructing a new genome
    /// @param params The NEAT parameters to use for the new genome
    /// @return A new GenomeBuilder instance
    static GenomeBuilder builder();
    
    /// Returns the innovation IDs of all enabled links in the genome
    /// @return Vector of innovation IDs for enabled links
    std::vector<InnovationId> getEnabledInnovs() const;

    /// Creates a new Genome from the given parameters, neurons, links, and generation
    /// @param genomeId The unique identifier for this genome
    /// @param neurons The collection of neurons in the network
    /// @param links The collection of links in the network
    /// @param generation The generation number this genome belongs to
    Genome(
        GenomeId genomeId,
        const std::unordered_map<NeuronId, Neuron>& neurons,
        const std::unordered_map<InnovationId, Link>& links,
        size_t generation
    );

    /// Returns a GenomeBuilder initialized with a copy of this genome's neurons and links
    /// @return A new GenomeBuilder with this genome's state
    GenomeBuilder cloneBuilder() const;

    /// Perform a NEAT crossover with another genome. Most neurons and links will be inherited
    /// from the more fit genome, but if a neuron or link exists in both genomes, there is a chance
    /// that the version from the less fit parent is inherited
    /// @param mate The genome to perform crossover with
    /// @return A new GenomeBuilder containing the result of the crossover
    GenomeBuilder crossover(const Genome& mate) const;

    /// Calculates how similar this genome is to another genome according to the NEAT compatibility formula.
    /// This is used for speciation
    /// @param other The genome to compare with
    /// @return A compatibility score between 0 and 1, where 0 means identical and 1 means completely different
    float getCompatibilityScore(const Genome& other) const;

    /// Compares two genomes for equality based on their IDs
    /// @param other The genome to compare with
    /// @return true if the genomes have the same ID, false otherwise
    bool operator==(const Genome& other) const { return genomeId == other.genomeId; }

    /// Compares two genomes based on their fitness scores
    /// @param other The genome to compare with
    /// @return true if this genome's fitness is less than the other's, false otherwise
    bool operator<(const Genome& other) const { return fitness < other.fitness; }
};


/// The GenomeBuilder class is used to incrementally construct a Genome by adding neurons and links,
/// setting its ID and generation, and performing mutations before finalizing the Genome instance.
/// It acts as a builder pattern for assembling the genome's structure and properties.
class GenomeBuilder {
public:
    /// NEAT parameters that control mutation rates, network structure, and evolution settings
    static const GenomeParams& genomeParams;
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

    /// Attempts to create a new valid link between two neurons, if possible
    /// @param innovations The innovations database to track new links
    void addNewLink(Innovations& innovations);
    /// Attempts to create a loop link (self-connection) for a valid neuron
    /// @param innovations The innovations database to track new links
    void addLoopLink(Innovations* innovations);
    /// Attempts to create a direct connection from an input/bias neuron to an output neuron
    /// @param innovations The innovations database to track new links
    void addDirectLink(Innovations* innovations);
    /// Randomly disables an enabled link in the builder
    void disableLink();
    /// Attempts to split an existing link by inserting a new neuron and two new links
    /// @param innovations The innovations database to track new neurons and links
    void addNewNeuron(Innovations* innovations);
    /// Mutates the weights of the links in the builder according to mutation rates
    /// @param mutationLevel The level of mutation to apply (LOW or HIGH)
    void mutateWeights(const MutationLevel* mutationLevel);
    /// Mutates the activation response of the neurons in the builder
    /// @param mutationLevel The level of mutation to apply (LOW or HIGH)
    void mutateActivationResponse(const MutationLevel* mutationLevel);

    /// Creates a new GenomeBuilder with the given parameters
    /// @param params The NEAT parameters to use for this genome
    GenomeBuilder();
    
    /// Sets the genome ID for the builder
    /// @param genomeId The unique identifier to set
    /// @return Reference to this builder for method chaining
    GenomeBuilder& setGenomeId(GenomeId genomeId);
    
    /// Sets the generation for the builder
    /// @param generation The generation number to set
    /// @return Reference to this builder for method chaining
    GenomeBuilder& setGeneration(size_t generation);
    
    /// Adds a neuron to the builder
    /// @param neuron The neuron to add
    /// @return Reference to this builder for method chaining
    GenomeBuilder& addNeuron(const Neuron& neuron);
    
    /// Adds a link to the builder
    /// @param link The link to add
    /// @return Reference to this builder for method chaining
    GenomeBuilder& addLink(const Link& link);
    
    /// Mutates the genome under construction according to the mutation rates and parameters
    /// @param mutationLevel The level of mutation to apply (LOW or HIGH)
    /// @param innovations The innovations database to track new neurons and links
    /// @return Reference to this builder for method chaining
    GenomeBuilder& mutate(const MutationLevel* mutationLevel, Innovations* innovations);
    
    /// Finalizes and builds the Genome from the builder's current state
    /// @return A new Genome instance with the current builder state
    Genome* build();
};
