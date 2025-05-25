#include <gtest/gtest.h>
#include "genetic_algo.hpp"
#include <iostream>

class GeneticAlgorithmTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Common setup code for all tests
    }

    void TearDown() override {
        // Common cleanup code for all tests
    }
};

// Constructor Tests
TEST_F(GeneticAlgorithmTest, ConstructorInitialization) {
    GeneticAlgorithm ga(2, 1);  // 2 inputs, 1 output
    
    EXPECT_EQ(ga.numInputs, 2);
    EXPECT_EQ(ga.numOutputs, 1);
    EXPECT_EQ(ga.currGenomeId, 0);
    EXPECT_EQ(ga.allTimeBestGenome, nullptr);
    EXPECT_TRUE(ga.currSpecies.empty());
}

TEST_F(GeneticAlgorithmTest, ConstructorWithDifferentSizes) {
    GeneticAlgorithm ga(5, 3);  // 5 inputs, 3 outputs
    
    EXPECT_EQ(ga.numInputs, 5);
    EXPECT_EQ(ga.numOutputs, 3);
    EXPECT_EQ(ga.currGenomeId, 0);
    EXPECT_EQ(ga.allTimeBestGenome, nullptr);
    EXPECT_TRUE(ga.currSpecies.empty());
}

// Base Genome Creation Tests
TEST_F(GeneticAlgorithmTest, CreateBaseGenome) {
    std::cout << "Starting CreateBaseGenome test..." << std::endl;
    
    GeneticAlgorithm ga(2, 1);
    std::cout << "Created GeneticAlgorithm instance" << std::endl;
    
    Genome* genome = ga.createBaseGenome();
    std::cout << "Created base genome" << std::endl;
    
    ASSERT_NE(genome, nullptr);
    std::cout << "Genome is not null" << std::endl;
    
    EXPECT_EQ(genome->generation, 1);
    EXPECT_EQ(genome->genomeId, 1);
    EXPECT_TRUE(genome->isActive);
    std::cout << "Basic genome properties verified" << std::endl;
    
    // Check neuron count (inputs + bias + outputs)
    EXPECT_EQ(genome->neurons.size(), 4);  // 2 inputs + 1 bias + 1 output
    std::cout << "Neuron count verified" << std::endl;
    
    // Check initial links - should be min(numInitialLinks, possible_connections)
    const size_t possibleConnections = 3;  // 3 inputs (including bias) × 1 output
    const size_t expectedLinks = std::min(GeneticAlgorithm::gaParams.numInitialLinks, possibleConnections);
    EXPECT_EQ(genome->links.size(), expectedLinks);
    std::cout << "Link count verified: " << genome->links.size() << " links created" << std::endl;
    
    // Verify species creation
    EXPECT_FALSE(ga.currSpecies.empty());
    std::cout << "Species creation verified" << std::endl;

    std::cout << "Test completed successfully" << std::endl;
}

TEST_F(GeneticAlgorithmTest, CreateBaseGenomeWithDifferentConfigurations) {
    GeneticAlgorithm ga(3, 2);
    Genome* genome = ga.createBaseGenome();
    
    ASSERT_NE(genome, nullptr);
    EXPECT_EQ(genome->generation, 1);
    EXPECT_EQ(genome->genomeId, 1);
    
    // Check neuron count (inputs + bias + outputs)
    EXPECT_EQ(genome->neurons.size(), 6);  // 3 inputs + 1 bias + 2 outputs
    
    // Check initial links - should be min(numInitialLinks, possible_connections)
    const size_t possibleConnections = 8;  // 4 inputs (including bias) × 2 outputs
    const size_t expectedLinks = std::min(GeneticAlgorithm::gaParams.numInitialLinks, possibleConnections);
    EXPECT_EQ(genome->links.size(), expectedLinks);
    
}

// Add new test for link creation limits
TEST_F(GeneticAlgorithmTest, CreateBaseGenomeWithLimitedConnections) {
    GeneticAlgorithm ga(1, 1);  // Minimal network: 1 input + 1 bias + 1 output
    Genome* genome = ga.createBaseGenome();
    
    ASSERT_NE(genome, nullptr);
    
    // Check neuron count
    EXPECT_EQ(genome->neurons.size(), 3);  // 1 input + 1 bias + 1 output
    
    // Check initial links - should be limited by possible connections
    const size_t possibleConnections = 2;  // 2 inputs (including bias) × 1 output
    const size_t expectedLinks = std::min(GeneticAlgorithm::gaParams.numInitialLinks, possibleConnections);
    EXPECT_EQ(genome->links.size(), expectedLinks);
    
}

// Genome Acquisition Tests
TEST_F(GeneticAlgorithmTest, AcquireBaseGenome) {
    GeneticAlgorithm ga(2, 1);
    Genome* genome = ga.acquireGenome();
    
    ASSERT_NE(genome, nullptr);
    EXPECT_EQ(genome->generation, 1);
    EXPECT_EQ(genome->genomeId, 1);
    EXPECT_TRUE(genome->isActive);
    
}

TEST_F(GeneticAlgorithmTest, AcquireMultipleBaseGenomes) {
    GeneticAlgorithm ga(2, 1);
    std::vector<Genome*> genomes;
    
    // Acquire multiple base genomes
    for (size_t i = 0; i < 3; i++) {
        Genome* genome = ga.acquireGenome();
        ASSERT_NE(genome, nullptr);
        EXPECT_EQ(genome->generation, 1);
        EXPECT_EQ(genome->genomeId, i + 1);
        genomes.push_back(genome);
    }
    
}

// Genome Release Tests
TEST_F(GeneticAlgorithmTest, ReleaseGenome) {
    GeneticAlgorithm ga(2, 1);
    Genome* genome = ga.acquireGenome();
    
    ASSERT_NE(genome, nullptr);
    EXPECT_TRUE(genome->isActive);
    
    ga.releaseGenome(genome);
    EXPECT_FALSE(genome->isActive);

}

TEST_F(GeneticAlgorithmTest, ReleaseGenomeWithFitness) {
    GeneticAlgorithm ga(2, 1);
    Genome* genome = ga.acquireGenome();
    
    ASSERT_NE(genome, nullptr);
    genome->fitness = 100.0;  // Set some fitness
    
    ga.releaseGenome(genome);
    EXPECT_FALSE(genome->isActive);
    
    // Verify species evaluation
    EXPECT_FALSE(ga.currSpecies.empty());
    
}

// Species Management Tests
TEST_F(GeneticAlgorithmTest, FindSpeciesForNewGenome) {
    GeneticAlgorithm ga(2, 1);
    Genome* genome = ga.createBaseGenome();
    
    Species* species = ga.findSpecies(genome);
    ASSERT_NE(species, nullptr);
    EXPECT_FALSE(ga.currSpecies.empty());
    
}

TEST_F(GeneticAlgorithmTest, MakeNewSpecies) {
    GeneticAlgorithm ga(2, 1);
    Genome* genome = ga.createBaseGenome();
    
    Species* newSpecies = ga.makeNewSpecies(genome);
    ASSERT_NE(newSpecies, nullptr);
    EXPECT_FALSE(ga.currSpecies.empty());
    
}
TEST_F(GeneticAlgorithmTest, SpeciesTrimAndObliterate) {
    GeneticAlgorithm ga(2, 1);
    std::vector<Genome*> genomes;
    
    // Create multiple genomes with different fitness values
    for (int i = 0; i < 5; i++) {
        Genome* genome = ga.createBaseGenome();
        genome->fitness = i * 10.0;  // Different fitness values
        genomes.push_back(genome);
    }
    
    // Evaluate all species
    for (auto& species : ga.currSpecies) {
        ga.evaluateSpecies(&species);
    }
    
    // Verify species trimming
    for (auto& species : ga.currSpecies) {
        EXPECT_LE(species.getPoolMembers().size(), 5);
    }
}

// Statistics Tests
TEST_F(GeneticAlgorithmTest, GetTotalSpeciesAvgFitness) {
    GeneticAlgorithm ga(2, 1);
    std::vector<Genome*> genomes;
    
    // Create genomes with known fitness values
    for (int i = 0; i < 3; i++) {
        Genome* genome = ga.createBaseGenome();
        genome->fitness = (i + 1) * 10.0;  // 10, 20, 30
        genomes.push_back(genome);
    }
    
    // Release genomes to update statistics
    for (auto genome : genomes) {
        ga.releaseGenome(genome);
    }

    
    
    double avgFitness = ga.getTotalSpeciesAvgFitness();
    EXPECT_GT(avgFitness, 0.0);
    
}

TEST_F(GeneticAlgorithmTest, GetBestGenome) {
    GeneticAlgorithm ga(2, 1);
    std::vector<Genome*> genomes;
    
    // Create genomes with different fitness values
    for (int i = 0; i < 3; i++) {
        Genome* genome = ga.createBaseGenome();
        genome->fitness = (i + 1) * 10.0;  // 10, 20, 30
        genomes.push_back(genome);
    }
    
    // Release genomes to update statistics
    for (auto genome : genomes) {
        ga.releaseGenome(genome);
    }
    
    Genome* bestGenome = ga.getCurrBestGenome();
    ASSERT_NE(bestGenome, nullptr);
    EXPECT_EQ(bestGenome->fitness, 30.0);  // Should be the highest fitness
    
}

TEST_F(GeneticAlgorithmTest, GetBestSpecies) {
    GeneticAlgorithm ga(2, 1);
    std::vector<Genome*> genomes;
    
    // Create genomes with different fitness values
    for (int i = 0; i < 3; i++) {
        Genome* genome = ga.createBaseGenome();
        genome->fitness = (i + 1) * 10.0;  // 10, 20, 30
        genomes.push_back(genome);
    }
    
    // Release genomes to update statistics
    for (auto genome : genomes) {
        ga.releaseGenome(genome);
    }
    
    Species* bestSpecies = ga.getCurrBestSpecies();
    ASSERT_NE(bestSpecies, nullptr);
    EXPECT_GT(bestSpecies->getAvgFitness(), 0.0);
    
}

TEST_F(GeneticAlgorithmTest, GetAdjustedFitness) {
    GeneticAlgorithm ga(2, 1);
    std::vector<Genome*> genomes;
    
    // Create genomes with different fitness values
    for (int i = 0; i < 3; i++) {
        Genome* genome = ga.acquireGenome();
        genome->fitness = (i + 1) * 10.0;  // 10, 20, 30
        genomes.push_back(genome);
    }
    
    // Release genomes to update statistics
    for (auto genome : genomes) {
        ga.releaseGenome(genome);
    }
    
    double adjustedFitness = ga.getTotalAdjustedSpeciesAvgFitness();
    EXPECT_GT(adjustedFitness, 0.0);
    
}

TEST_F(GeneticAlgorithmTest, GetPopulationFitness) {
    GeneticAlgorithm ga(2, 1);
    std::vector<Genome*> genomes;
    
    // Create genomes with different fitness values
    for (int i = 0; i < 3; i++) {
        Genome* genome = ga.acquireGenome();
        genome->fitness = (i + 1) * 10.0;  // 10, 20, 30
        genomes.push_back(genome);
    }
    
    // Release genomes to update statistics
    for (auto genome : genomes) {
        ga.releaseGenome(genome);
    }
    
    double populationFitness = ga.getAvgPopulationFitness();
    EXPECT_GT(populationFitness, 0.0);
    
}
