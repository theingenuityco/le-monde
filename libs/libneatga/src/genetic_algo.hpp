#pragma once

#include <vector>
#include <memory>
#include "genome.hpp"
#include "species.hpp"
#include "innovations.hpp"

struct GaParams {
    /// Number of base genomes for the genetic algorithm
    size_t numBaseGenomes;

    /// Default curve for the genetic algorithm
    double defaultCurve;

    /// Number of initial links for the genetic algorithm
    size_t numInitialLinks;

    /// Weight range for the genetic algorithm
    double wRange;

    /// Probability of asexual reproduction
    double probAsex;

    /// Species boundary for the genetic algorithm
    double speciesBoundary;
};

/// The GeneticAlgorithm class manages the evolution of neural networks using the NEAT algorithm.
/// It handles the creation of initial genomes, species management, and the evolution process.
class GeneticAlgorithm {
public:
    /// Parameters for the genetic algorithm
    static const GaParams gaParams;

    /// Number of input neurons
    size_t numInputs;

    /// Number of output neurons
    size_t numOutputs;

    /// Innovations for the genetic algorithm
    Innovations innovations;
    
    /// Current genome ID counter
	GenomeId currGenomeId;
	
	/// Current species in the population
	std::vector<Species> currSpecies;

    /// Best performing genome across all generations
    Genome* allTimeBestGenome;

	/// Creates a new genetic algorithm with the specified parameters
	/// @param numInputs Number of input neurons
	/// @param numOutputs Number of output neurons
	GeneticAlgorithm(size_t numInputs, size_t numOutputs);

	/// Creates a base genome with input and output neurons
	/// @return A new base genome
	Genome* createBaseGenome();

	/// Creates an upgraded genome through mutation or crossover
	/// @return A new upgraded genome
	Genome* createUpgradedGenome();

	/// Acquires a new genome for evaluation
	/// @return A pointer to the new genome
	Genome* acquireGenome();

	/// Releases a genome after evaluation
	/// @param genome The genome to release
	void releaseGenome(Genome* genome);

	/// Evaluates a species and updates its fitness metrics
	/// @param species The species to evaluate
	void evaluateSpecies(Species* species);

	/// Finds or creates a species for a given genome
	/// @param genome The genome to find a species for
	/// @return The species the genome belongs to
	Species* findSpecies(const Genome* genome);

	/// Creates a new species with the given genome as its representative
	/// @param foundingMember The genome to use as the species representative
	/// @return The newly created species
	Species* makeNewSpecies(const Genome* foundingMember);

    /// Gets the total average fitness across all species
    double getTotalSpeciesAvgFitness();

    /// Gets the total adjusted average fitness across all species
    double getTotalAdjustedSpeciesAvgFitness();

    /// Gets the average fitness of the entire population
    double getAvgPopulationFitness();

    /// Gets the best performing species in the current generation
    Species* getCurrBestSpecies();

    /// Gets the best performing genome across all generations
    Genome* getCurrBestGenome();

};
