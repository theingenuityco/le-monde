#include <random>
#include <algorithm>
#include <cmath>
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

}

Genome* GeneticAlgorithm::createBaseGenome() {
    bool madeBias = false;
    NeuronId initialNeuronId;
    unordered_map<NeuronId, Neuron> inputNeurons;
    unordered_map<NeuronId, Neuron> outputNeurons;

    // Generate input neurons and bias neuron
    Vector2 inputPos{0.0f, 0.0f};
    float diff = 1.0f / numInputs;
    
    for (size_t i = 0; i < numInputs + 1; i++) {
        Vector2 newPos = inputPos;
        NeuronType neuronType = INPUT;
        
        if (!madeBias) {
            neuronType = BIAS;
            madeBias = true;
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

    // Generate output neurons
    float initialOutputY = 0.5f - (numOutputs * diff) / 2.0f;
    Vector2 outputPos{1.0f, initialOutputY};
    
    for (size_t i = 0; i < numOutputs; i++) {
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

    // Merge input and output neurons
    unordered_map<NeuronId, Neuron> neurons;
    neurons.insert(inputNeurons.begin(), inputNeurons.end());
    neurons.insert(outputNeurons.begin(), outputNeurons.end());

    // Create initial links
    unordered_map<InnovationId, Link> links;
    size_t linksAdded = 0;
    
    while (linksAdded < gaParams.numInitialLinks) {
        // Pick random neurons from input and output
        auto fromIt = inputNeurons.begin();
        advance(fromIt, rand() % inputNeurons.size());
        auto toIt = outputNeurons.begin();
        advance(toIt, rand() % outputNeurons.size());

        // Don't add links from bias neurons in first generation
        if (neurons[fromIt->first].neuronType != BIAS) {
            InnovationId innovId = innovations.checkOrAddLink(NeuronPair{fromIt->first, toIt->first});
            
            if (links.find(innovId) == links.end()) {
                links.emplace(innovId, Link(
                    innovId,
                    fromIt->first,
                    toIt->first,
                    gaussian(0.0f, gaParams.wRange),
                    false,
                    false
                ));
                linksAdded++;
            }
        }
    }

    currGenomeId++;
    Genome* genome = new Genome(currGenomeId, neurons, links, 1);
    
    Species* species = findSpecies(genome);
    species->addGenome(*genome);
    
    return genome;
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
    if (babyGenome->getCompatibilityScore(*species->getRep()) > gaParams.speciesBoundary) {
        Species* foundSpecies = findSpecies(babyGenome);
        foundSpecies->addGenome(*babyGenome);
        babySpecies = foundSpecies;
        evaluateSpecies(foundSpecies);
    } else {
        babySpecies->addGenome(*babyGenome);
    }

    return babyGenome;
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
    Species* newSpecies = new Species(newSpeciesId);
    currSpecies.push_back(*newSpecies);
    return newSpecies;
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
    genome->isActive = false;
    
    auto it = find_if(currSpecies.begin(), currSpecies.end(),
        [genome](const unique_ptr<Species>& s) { 
            return s->speciesId == to_string(genome->generation) + "_" + to_string(genome->genomeId);
        });
    
    if (it != currSpecies.end()) {
        evaluateSpecies(&(*it));
    }
}


void GeneticAlgorithm::evaluateSpecies(Species* species) {
    species->trimMembers();

    if (species->canObliterate()) {
        auto it = find_if(currSpecies.begin(), currSpecies.end(),
            [species](const unique_ptr<Species>& s) { return s.get() == species; });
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
    for (auto& species : currSpecies) {
        const Genome* leader = species.getLeader();
        if (leader) {
            if (!currBestGenome || leader->fitness > currBestGenome->fitness) {
                currBestGenome = const_cast<Genome*>(leader);
            }
        }
    }
    return currBestGenome;
}
