#pragma once

#include "constants.hpp"
#include "genetic_algo.hpp"
#include <memory>
#include <unordered_map>

class GAManager {
public:
  // Delete copy constructor and assignment operator
  GAManager(const GAManager &) = delete;
  GAManager &operator=(const GAManager &) = delete;

  // Get the singleton instance
  static GAManager &getInstance() {
    static GAManager instance;
    return instance;
  }

  // Add a new GA for a family
  void addFamily(Constants::Family family, size_t numInputs, size_t numOutputs);

  // Remove a family's GA
  void removeFamily(Constants::Family family);

  // Check if a family exists
  bool hasFamily(Constants::Family family) const;

  // Get the GA for a family
  GeneticAlgorithm *getGA(Constants::Family family);

  // Release a genome back to its family's GA
  void releaseGenome(Constants::Family family, Genome *genome);

  // Clean up all GAs
  void cleanup();

private:
  // Private constructor for singleton
  GAManager() = default;
  ~GAManager();

  // Map of family to its genetic algorithm
  std::unordered_map<Constants::Family, std::unique_ptr<GeneticAlgorithm>>
      ga_map;
};