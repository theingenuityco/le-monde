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

/// Unique identifier for a genome in the NEAT algorithm
typedef unsigned int GenomeId;

/// Parameters that control the behavior of genomes and their mutations in the NEAT algorithm
struct GenomeParams {
    /// Number of input neurons in the network
    const size_t numInputs;
    /// Number of output neurons in the network
    const size_t numOutputs;

    /// Probability of adding a new neuron through link splitting
    const Mutation probAddNewNeuron;
    /// Probability of mutating a neuron's activation function curve
    const Mutation probActivationMut;
    /// Probability of adding a new connection between existing neurons
    const Mutation probAddNewLink;
    /// Probability of disabling an existing connection
    const Mutation probDisableLink;
    /// Probability of adding a self-connection (loop) to a neuron
    const Mutation probAddLoopLink;
    /// Probability of adding a direct connection from input to output
    const Mutation probAddDirectLink;
    /// Probability of slightly modifying a connection's weight
    const Mutation probWeightMut;
    /// Probability of completely replacing a connection's weight
    const Mutation probWeightReplaced;

    /// Default curve value for neuron activation functions
    const double defaultActivationCurve;

    /// Maximum absolute value for connection weights
    const double wRange;
    /// Standard deviation for weight mutations
    const double weightShiftDeviation;
    /// Standard deviation for activation function curve mutations
    const double activationShiftDeviation;

    /// Weight for excess genes in compatibility calculation
    const double coeffExcess;
    /// Weight for disjoint genes in compatibility calculation
    const double coeffDisjoint;
    /// Weight for matching genes in compatibility calculation
    const double coeffMatched;
    /// Threshold for determining if genomes belong to the same species
    const double speciesBoundary;

    /// Maximum attempts to find a valid link for neuron addition
    const size_t numTriesFindLink;
    /// Probability of inheriting genes from less fit parent during crossover
    const double geneSwapRate;
    /// Whether to prevent recurrent connections in the network
    const bool noFeedback;
    /// Whether to prevent long chains of hidden neurons
    const bool preventChaining;
    /// Maximum allowed length of hidden neuron chains
    const size_t chainThreshold;
};

/// Represents a neural network topology in the NEAT algorithm.
/// The Genome class encodes the structure of a neural network through its neurons and connections.
/// It provides functionality for:
/// - Mutating the network structure and weights
/// - Creating copies of the network
/// - Combining with other networks through crossover
/// - Calculating compatibility for speciation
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
    
    /// Returns the innovation IDs of all enabled links in the genome
    /// @return Vector of innovation IDs for enabled links
    std::vector<InnovationId> getEnabledInnovs() const;

    /// Creates a new Genome from the given parameters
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

    /// Creates a builder initialized with a copy of this genome's state
    /// @return A new GenomeBuilder containing this genome's neurons and links
    GenomeBuilder cloneBuilder() const;

    /// Performs NEAT crossover with another genome to create a new network
    /// @param mate The genome to perform crossover with
    /// @return A new GenomeBuilder containing the result of the crossover
    GenomeBuilder crossover(const Genome& mate) const;

    /// Calculates the compatibility score between this genome and another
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

/// Builder class for incrementally constructing Genome instances.
/// Provides methods for:
/// - Adding neurons and connections
/// - Setting genome properties
/// - Performing mutations
/// - Building the final Genome instance
class GenomeBuilder {
public:
    /// NEAT parameters that control mutation rates, network structure, and evolution settings
    static const GenomeParams& genomeParams;
    /// Unique identifier for the genome being built
    GenomeId genomeId;
    /// Collection of neurons in the network, mapped by their unique IDs
    std::unordered_map<NeuronId, Neuron> neurons;
    /// Connections between neurons, mapped by their innovation IDs
    std::unordered_map<InnovationId, Link> links;
    /// The generation number this genome belongs to
    size_t generation;
    /// Whether this genome is currently active in the population
    bool isActive;
    /// Performance score of the genome, used for selection and crossover
    float fitness;

    /// Attempts to create a new valid connection between two neurons
    /// @param innovations The innovations database to track new connections
    void addNewLink(Innovations& innovations);
    /// Attempts to create a self-connection for a valid neuron
    /// @param innovations The innovations database to track new connections
    void addLoopLink(Innovations* innovations);
    /// Attempts to create a direct connection from input/bias to output
    /// @param innovations The innovations database to track new connections
    void addDirectLink(Innovations* innovations);
    /// Randomly disables an enabled connection in the network
    void disableLink();
    /// Attempts to split an existing connection by inserting a new neuron
    /// @param innovations The innovations database to track new neurons and connections
    void addNewNeuron(Innovations* innovations);
    /// Mutates the weights of the connections according to mutation rates
    /// @param mutationLevel The level of mutation to apply (LOW or HIGH)
    void mutateWeights(const MutationLevel* mutationLevel);
    /// Mutates the activation response curves of the neurons
    /// @param mutationLevel The level of mutation to apply (LOW or HIGH)
    void mutateActivationResponse(const MutationLevel* mutationLevel);

    /// Creates a new empty GenomeBuilder
    GenomeBuilder();
    
    /// Sets the genome ID for the builder
    /// @param genomeId The unique identifier to set
    /// @return Reference to this builder for method chaining
    GenomeBuilder& setGenomeId(GenomeId genomeId);
    
    /// Sets the generation for the builder
    /// @param generation The generation number to set
    /// @return Reference to this builder for method chaining
    GenomeBuilder& setGeneration(size_t generation);
    
    /// Adds a neuron to the network
    /// @param neuron The neuron to add
    /// @return Reference to this builder for method chaining
    GenomeBuilder& addNeuron(const Neuron& neuron);
    
    /// Adds a connection to the network
    /// @param link The connection to add
    /// @return Reference to this builder for method chaining
    GenomeBuilder& addLink(const Link& link);
    
    /// Applies mutations to the network according to the mutation rates
    /// @param mutationLevel The level of mutation to apply (LOW or HIGH)
    /// @param innovations The innovations database to track new neurons and connections
    /// @return Reference to this builder for method chaining
    GenomeBuilder& mutate(const MutationLevel* mutationLevel, Innovations* innovations);
    
    /// Creates a new Genome instance from the current builder state
    /// @return A new Genome instance with the current network structure
    Genome* build();
};
