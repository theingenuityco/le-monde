#include "ga_manager.hpp"

GAManager::~GAManager() { cleanup(); }

void GAManager::addFamily(Constants::Family family, size_t numInputs,
                          size_t numOutputs) {
  if (hasFamily(family)) {
    return; // Family already exists
  }

  auto ga = std::make_unique<GeneticAlgorithm>(numInputs, numOutputs);
  ga_map[family] = std::move(ga);
}

void GAManager::removeFamily(Constants::Family family) { ga_map.erase(family); }

bool GAManager::hasFamily(Constants::Family family) const {
  return ga_map.find(family) != ga_map.end();
}

GeneticAlgorithm *GAManager::getGA(Constants::Family family) {
  auto it = ga_map.find(family);
  if (it == ga_map.end()) {
    return nullptr;
  }
  return it->second.get();
}

void GAManager::releaseGenome(Constants::Family family, Genome *genome) {
  auto it = ga_map.find(family);
  if (it != ga_map.end()) {
    it->second->releaseGenome(genome);
  }
}

void GAManager::cleanup() { ga_map.clear(); }