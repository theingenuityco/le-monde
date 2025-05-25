#include <random>
#include <algorithm>
#include <cmath>
#include <iostream>
#include "genetic_algo.hpp"
#include "raylib.hpp"

using namespace std;
using namespace raylib;

// Helper function to generate a random float between 0 and 1
float randomFloat() {
    static random_device rd;
    static mt19937 gen(rd());
    static uniform_real_distribution<float> dis(0.0f, 1.0f);
    return dis(gen);
}

// Helper function to generate a random gaussian number
float gaussian(float mean, float stddev) {
    static random_device rd;
    static mt19937 gen(rd());
    static normal_distribution<float> dis(mean, stddev);
    return dis(gen);
}

const GaParams GeneticAlgorithm::gaParams = {
    .numBaseGenomes = 1000,
    .defaultCurve = 1.0,
    .numInitialLinks = 3,
    .wRange = 1.0,
    .probAsex = 0.25,
    .speciesBoundary = 1.3
};

GeneticAlgorithm::GeneticAlgorithm(size_t numInputs, size_t numOutputs) 
    : numInputs(numInputs),
      numOutputs(numOutputs),
      innovations(),
      currGenomeId(0),
      // NEED logic for alltime best
      allTimeBestGenome(nullptr)
{
    std::cout << "GeneticAlgorithm constructor called" << std::endl;
    std::cout << "numInputs: " << numInputs << std::endl;
    std::cout << "numOutputs: " << numOutputs << std::endl;

}

Genome* GeneticAlgorithm::createBaseGenome() {
    std::cout << "Starting createBaseGenome..." << std::endl;
    bool madeBias = false;
    NeuronId initialNeuronId;
    unordered_map<NeuronId, Neuron> inputNeurons;
    unordered_map<NeuronId, Neuron> outputNeurons;

    std::cout << "Creating input neurons and bias neuron..." << std::endl;
    // Generate input neurons and bias neuron
    Vector2 inputPos{0.0f, 0.0f};
    float diff = 1.0f / numInputs;
    
    for (size_t i = 0; i < numInputs + 1; i++) {
        std::cout << "Creating neuron " << i << " of " << numInputs + 1 << std::endl;
        Vector2 newPos = inputPos;
        NeuronType neuronType = INPUT;
        
        if (!madeBias) {
            neuronType = BIAS;
            madeBias = true;
            std::cout << "Created bias neuron" << std::endl;
        }

        initialNeuronId = innovations.storeNeuron(neuronType);
        Neuron newNeuron(
            initialNeuronId,
            neuronType,
            newPos,
            gaParams.defaultCurve,
            false
        );
        inputNeurons[initialNeuronId] = newNeuron;
        inputPos.y += diff;
    }
    std::cout << "Finished creating input neurons. Count: " << inputNeurons.size() << std::endl;

    std::cout << "Creating output neurons..." << std::endl;
    // Generate output neurons
    float initialOutputY = 0.5f - (numOutputs * diff) / 2.0f;
    Vector2 outputPos{1.0f, initialOutputY};
    
    for (size_t i = 0; i < numOutputs; i++) {
        std::cout << "Creating output neuron " << i << " of " << numOutputs << std::endl;
        Vector2 newPos = outputPos;
        initialNeuronId = innovations.storeNeuron(OUTPUT);
        Neuron newNeuron(
            initialNeuronId,
            OUTPUT,
            newPos,
            gaParams.defaultCurve,
            false
        );
        outputNeurons[initialNeuronId] = newNeuron;
        outputPos.y += diff;
    }
    std::cout << "Finished creating output neurons. Count: " << outputNeurons.size() << std::endl;

    // Merge input and output neurons
    std::cout << "Merging neurons..." << std::endl;
    unordered_map<NeuronId, Neuron> neurons;
    neurons.insert(inputNeurons.begin(), inputNeurons.end());
    neurons.insert(outputNeurons.begin(), outputNeurons.end());
    std::cout << "Total neurons after merge: " << neurons.size() << std::endl;

    // Calculate possible links and collect valid pairs in one pass
    vector<NeuronPair> validPairs;
    validPairs.reserve(inputNeurons.size() * outputNeurons.size());  // Pre-allocate space
    
    for (const auto& [fromId, fromNeuron] : inputNeurons) {
        for (const auto& [toId, toNeuron] : outputNeurons) {
            validPairs.push_back(NeuronPair{fromId, toId});
        }
    }
    
    const size_t maxPossibleLinks = validPairs.size();
    const size_t targetLinks = std::min(gaParams.numInitialLinks, maxPossibleLinks);
    
    if (targetLinks < gaParams.numInitialLinks) {
        std::cout << "WARNING: Requested " << gaParams.numInitialLinks 
                  << " links but only " << maxPossibleLinks 
                  << " are possible. Adjusting to " << targetLinks << " links." << std::endl;
    }

    // Create initial links
    std::cout << "Creating initial links..." << std::endl;
    unordered_map<InnovationId, Link> links;
    links.reserve(targetLinks);  // Pre-allocate space for expected number of links
    
    // Shuffle and create links in one pass
    if (!validPairs.empty()) {
        random_device rd;
        mt19937 gen(rd());
        shuffle(validPairs.begin(), validPairs.end(), gen);
        
        for (size_t i = 0; i < targetLinks; ++i) {
            const auto& pair = validPairs[i];
            InnovationId innovId = innovations.checkOrAddLink(pair);
            
            links.emplace(innovId, Link(
                innovId,
                pair.fromNeuronId,
                pair.toNeuronId,
                gaussian(0.0f, gaParams.wRange),
                false,
                false
            ));
        }
    }
    
    if (links.size() < targetLinks) {
        std::cout << "WARNING: Could only create " << links.size() << " out of " 
                  << targetLinks << " requested links" << std::endl;
    }

    currGenomeId++;
    std::cout << "Creating genome with ID: " << currGenomeId << std::endl;
    Genome* genome = new Genome(currGenomeId, neurons, links, 1);
    genome->isActive = true;  // Set isActive to true for base genomes
    
    std::cout << "Finding species for genome..." << std::endl;
    Species* species = findSpecies(genome);
    Genome* addedGenome = species->addGenome(*genome);
    std::cout << "Genome added to species" << std::endl;
    
    std::cout << "createBaseGenome completed successfully" << std::endl;
    return addedGenome;
}

Genome* GeneticAlgorithm::createUpgradedGenome() {
    // Pick a random species
    size_t speciesIndex = rand() % currSpecies.size();
    Species* species = &currSpecies[speciesIndex];
    
    currGenomeId++;
    Genome* babyGenome = nullptr;

    // Create new genome through asexual or sexual reproduction
    if (species->getPoolMembers().size() < 2 || randomFloat() < gaParams.probAsex) {
        auto babyBuilder = species->spawnAsex(innovations);
        if (babyBuilder) {
            babyGenome = babyBuilder->build();
        }
    } else {
        auto babyBuilder = species->spawnMate(innovations);
        if (babyBuilder) {
            babyGenome = babyBuilder->build();
        }
    }

    if (!babyGenome) {
        return nullptr;
    }

    // Find appropriate species for the new genome
    Species* babySpecies = species;
    Genome* newBabyGenomePtr = nullptr;
    if (babyGenome->getCompatibilityScore(*species->getRep()) > gaParams.speciesBoundary) {
        Species* foundSpecies = findSpecies(babyGenome);
        newBabyGenomePtr = foundSpecies->addGenome(*babyGenome);
        babySpecies = foundSpecies;
        evaluateSpecies(foundSpecies);
    } else {
        newBabyGenomePtr = babySpecies->addGenome(*babyGenome);
    }

    return newBabyGenomePtr;
}


Species* GeneticAlgorithm::findSpecies(const Genome* genome) {
    Species* foundSpecies = nullptr;
    double compScore = gaParams.speciesBoundary;

    for (auto& species : currSpecies) {
        double tempCompScore = genome->getCompatibilityScore(*species.getRep());
        if (tempCompScore < compScore) {
            compScore = tempCompScore;
            foundSpecies = &species;
        }
    }

    if (!foundSpecies) {
        foundSpecies = makeNewSpecies(genome);
    }

    return foundSpecies;
}

Species* GeneticAlgorithm::makeNewSpecies(const Genome* foundingMember) {
    string newSpeciesId = to_string(foundingMember->generation) + "_" + to_string(foundingMember->genomeId);
    currSpecies.push_back(Species(newSpeciesId));
    return &currSpecies.back();
}

Genome* GeneticAlgorithm::acquireGenome() {
    Genome* genome = nullptr;
    if (currGenomeId <= gaParams.numBaseGenomes) {
        genome = createBaseGenome();
    } else {
        genome = createUpgradedGenome();
    }
    
    if (genome) {
        genome->isActive = true;
    }
    return genome;
}

void GeneticAlgorithm::releaseGenome(Genome* genome) {
    if (!genome) return;
    
    genome->isActive = false;
    
    // Find the species that contains this genome and update its fitness
    for (auto& species : currSpecies) {
        for (auto& member : species.members) {
            if (member.genomeId == genome->genomeId) {
                member.fitness = genome->fitness;  // Update the fitness in the species
                std::cout << "[DEBUG] Releasing genome " << genome->genomeId << " from species " << species.speciesId << std::endl;
                evaluateSpecies(&species);
                return;
            }
        }
    }
}


void GeneticAlgorithm::evaluateSpecies(Species* species) {
    species->trimMembers();

    if (species->canObliterate()) {
        std::cout << "[DEBUG] Obliterating species: " << species->speciesId << std::endl;
        auto it = find_if(currSpecies.begin(), currSpecies.end(),
            [species](const Species& s) { return &s == species; });
        if (it != currSpecies.end()) {
            currSpecies.erase(it);
        }
    }

    const Genome* leader = species->getLeader();
    if (leader) {
        if (!allTimeBestGenome || leader->fitness > allTimeBestGenome->fitness) {
            allTimeBestGenome = const_cast<Genome*>(leader);
        }
    }
}


double GeneticAlgorithm::getTotalSpeciesAvgFitness() {
    double totalSpeciesAvgFitness = 0.0;
    for (auto& species : currSpecies) {
        totalSpeciesAvgFitness += species.getAvgFitness();
    }
    totalSpeciesAvgFitness /= currSpecies.size();
    return totalSpeciesAvgFitness;
}

double GeneticAlgorithm::getTotalAdjustedSpeciesAvgFitness() {
    double totalAdjustedSpeciesAvgFitness = 0.0;
    for (auto& species : currSpecies) {
        totalAdjustedSpeciesAvgFitness += species.getAvgAdjustedFitness();
    }
    totalAdjustedSpeciesAvgFitness /= currSpecies.size();
    return totalAdjustedSpeciesAvgFitness;
}

double GeneticAlgorithm::getAvgPopulationFitness() {
    double totalSpeciesAvgFitness = getTotalSpeciesAvgFitness();
    return totalSpeciesAvgFitness / currSpecies.size();
}

Species* GeneticAlgorithm::getCurrBestSpecies() {
    Species* currBestSpecies = nullptr;
    for (auto& species : currSpecies) {
        if (!currBestSpecies || species.getAvgFitness() > currBestSpecies->getAvgFitness()) {
            currBestSpecies = &species;
        }
    }
    return currBestSpecies;
}

Genome* GeneticAlgorithm::getCurrBestGenome() {
    Genome* currBestGenome = nullptr;
    double bestFitness = -1.0;
    
    for (auto& species : currSpecies) {
        for (auto& member : species.members) {
            if (!member.isActive && member.fitness > bestFitness) {
                bestFitness = member.fitness;
                currBestGenome = &member;
            }
        }
    }
    return currBestGenome;
}

