#include "species.hpp"
#include <gtest/gtest.h>
#include <memory>

using namespace std;

class SpeciesTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Common setup code for all tests
    }

    void TearDown() override {
        // Common cleanup code for all tests
    }
};

// Constructor and Basic Operations Tests
TEST_F(SpeciesTest, ConstructorWithValidId) {
    Species species("test_species");
    EXPECT_EQ(species.speciesId, "test_species");
    EXPECT_TRUE(species.members.empty());
    EXPECT_EQ(species.spawnCount, 0);
}

TEST_F(SpeciesTest, AddGenome) {
    Species species("test_species");
    Genome genome(1, {}, {}, 0);  // Create a basic genome
    species.addGenome(genome);
    EXPECT_EQ(species.members.size(), 1);
    EXPECT_EQ(species.members[0].genomeId, 1);
}

TEST_F(SpeciesTest, TrimMembers) {
    Species species("test_species");
    
    // Add some genomes
    Genome activeGenome(1, {}, {}, 0);
    activeGenome.isActive = true;
    Genome inactiveGenome(2, {}, {}, 0);
    inactiveGenome.isActive = false;
    inactiveGenome.fitness = 1.0;  // Add fitness to make it part of the pool
    
    species.addGenome(activeGenome);
    species.addGenome(inactiveGenome);
    
    // Trim members
    species.trimMembers();
    
    // Should keep both active members and pool members
    EXPECT_EQ(species.members.size(), 2);
    // Verify both members are still present
    EXPECT_TRUE(any_of(species.members.begin(), species.members.end(),
        [](const Genome& g) { return g.genomeId == 1; }));
    EXPECT_TRUE(any_of(species.members.begin(), species.members.end(),
        [](const Genome& g) { return g.genomeId == 2; }));
}

// Member Access Tests
TEST_F(SpeciesTest, GetAliveMembers) {
    Species species("test_species");
    
    // Add some genomes
    Genome activeGenome(1, {}, {}, 0);
    activeGenome.isActive = true;
    Genome inactiveGenome(2, {}, {}, 0);
    inactiveGenome.isActive = false;
    
    species.addGenome(activeGenome);
    species.addGenome(inactiveGenome);
    
    auto aliveMembers = species.getAliveMembers();
    EXPECT_EQ(aliveMembers.size(), 1);
    EXPECT_EQ(aliveMembers[0]->genomeId, 1);
}

TEST_F(SpeciesTest, GetDeadMembers) {
    Species species("test_species");
    
    // Add some genomes
    Genome activeGenome(1, {}, {}, 0);
    activeGenome.isActive = true;
    Genome inactiveGenome(2, {}, {}, 0);
    inactiveGenome.isActive = false;
    
    species.addGenome(activeGenome);
    species.addGenome(inactiveGenome);
    
    auto deadMembers = species.getDeadMembers();
    EXPECT_EQ(deadMembers.size(), 1);
    EXPECT_EQ(deadMembers[0]->genomeId, 2);
}

TEST_F(SpeciesTest, GetPoolMembers) {
    Species species("test_species");
    
    // Add some genomes with different fitness values
    Genome genome1(1, {}, {}, 0);
    genome1.isActive = false;
    genome1.fitness = 0.5;
    
    Genome genome2(2, {}, {}, 0);
    genome2.isActive = false;
    genome2.fitness = 1.0;
    
    Genome genome3(3, {}, {}, 0);
    genome3.isActive = false;
    genome3.fitness = 0.3;
    
    species.addGenome(genome1);
    species.addGenome(genome2);
    species.addGenome(genome3);
    
    auto poolMembers = species.getPoolMembers();
    EXPECT_EQ(poolMembers.size(), 3);
    // Should be sorted by fitness in descending order
    EXPECT_EQ(poolMembers[0]->genomeId, 2);  // Highest fitness
    EXPECT_EQ(poolMembers[1]->genomeId, 1);
    EXPECT_EQ(poolMembers[2]->genomeId, 3);  // Lowest fitness
}

// Spawning Operations Tests
TEST_F(SpeciesTest, SpawnEliteWithLeader) {
    Species species("test_species");
    Innovations innovations;
    
    // Add a genome with high fitness
    Genome genome(1, {}, {}, 0);
    genome.isActive = false;
    genome.fitness = 1.0;
    species.addGenome(genome);
    
    auto elite = species.spawnElite(innovations);
    EXPECT_TRUE(elite.has_value());
}

TEST_F(SpeciesTest, SpawnEliteWithoutLeader) {
    Species species("test_species");
    Innovations innovations;
    
    // Add only inactive genomes
    Genome genome(1, {}, {}, 0);
    genome.isActive = true;
    species.addGenome(genome);
    
    auto elite = species.spawnElite(innovations);
    EXPECT_FALSE(elite.has_value());
}

TEST_F(SpeciesTest, SpawnMateRandomMating) {
    Species species("test_species");
    Innovations innovations;
    
    // Add some genomes to the pool
    Genome genome1(1, {}, {}, 0);
    genome1.isActive = false;
    genome1.fitness = 0.5;
    
    Genome genome2(2, {}, {}, 0);
    genome2.isActive = false;
    genome2.fitness = 1.0;
    
    species.addGenome(genome1);
    species.addGenome(genome2);
    
    auto mate = species.spawnMate(innovations);
    EXPECT_TRUE(mate.has_value());
    // Generation should be max of parents + 1
    EXPECT_EQ(mate->generation, 1);
}

// Species Properties Tests
TEST_F(SpeciesTest, GetLeader) {
    Species species("test_species");
    
    // Add genomes with different fitness values
    Genome genome1(1, {}, {}, 0);
    genome1.fitness = 0.5;
    genome1.isActive = false;

    Genome genome2(2, {}, {}, 0);
    genome2.fitness = 1.0;
    genome2.isActive = false;

    species.addGenome(genome1);
    species.addGenome(genome2);

    const Genome* leader = species.getLeader();
    EXPECT_NE(leader, nullptr);
    EXPECT_EQ(leader->genomeId, 2);  // Should be the one with highest fitness
}

TEST_F(SpeciesTest, GetBestEverFitness) {
    Species species("test_species");
    
    // Add genomes with different fitness values
    Genome genome1(1, {}, {}, 0);
    genome1.fitness = 0.5;
    
    Genome genome2(2, {}, {}, 0);
    genome2.fitness = 1.0;
    
    species.addGenome(genome1);
    species.addGenome(genome2);
    
    EXPECT_EQ(species.getBestEverFitness(), 1.0);
}

TEST_F(SpeciesTest, GetAge) {
    Species species("test_species");
    
    // Add genomes with different generations
    Genome genome1(1, {}, {}, 1);
    Genome genome2(2, {}, {}, 3);
    Genome genome3(3, {}, {}, 2);
    
    species.addGenome(genome1);
    species.addGenome(genome2);
    species.addGenome(genome3);
    
    EXPECT_EQ(species.getAge(), 3);  // Max generation (3) - Min generation (1) + 1
}

TEST_F(SpeciesTest, GetAvgFitness) {
    Species species("test_species");
    
    // Add genomes with different fitness values
    Genome genome1(1, {}, {}, 0);
    genome1.fitness = 0.5;
    
    Genome genome2(2, {}, {}, 0);
    genome2.fitness = 1.0;
    
    Genome genome3(3, {}, {}, 0);
    genome3.fitness = 1.5;
    
    species.addGenome(genome1);
    species.addGenome(genome2);
    species.addGenome(genome3);
    
    EXPECT_DOUBLE_EQ(species.getAvgFitness(), 1.0);  // (0.5 + 1.0 + 1.5) / 3
}

// Species Lifecycle Tests
TEST_F(SpeciesTest, CanObliterateWithNoAliveMembers) {
    Species species("test_species");
    
    // Add only inactive genomes with old generations
    Genome genome(1, {}, {}, species.speciesParams.gensNoImprovement + 1);
    genome.isActive = false;
    species.addGenome(genome);
    
    EXPECT_TRUE(species.canObliterate());
}

TEST_F(SpeciesTest, CannotObliterateWithAliveMembers) {
    Species species("test_species");
    
    // Add an active genome
    Genome genome(1, {}, {}, 0);
    genome.isActive = true;
    species.addGenome(genome);
    
    EXPECT_FALSE(species.canObliterate());
}

TEST_F(SpeciesTest, GetAdjustedFitnessForYoungSpecies) {
    Species species("test_species");
    
    // Add genomes with different generations
    Genome genome1(1, {}, {}, 1);
    genome1.fitness = 1.0;
    
    Genome genome2(2, {}, {}, 2);
    genome2.fitness = 1.0;
    
    species.addGenome(genome1);
    species.addGenome(genome2);
    
    // Species is young (age < ageOld), should get youth bonus
    EXPECT_DOUBLE_EQ(species.getAvgAdjustedFitness(), 
                    1.0 * species.speciesParams.bonusYouth);
}

TEST_F(SpeciesTest, GetAdjustedFitnessForOldSpecies) {
    Species species("test_species");
    
    // Add genomes with generations that make species old
    Genome genome1(1, {}, {}, 1);
    genome1.fitness = 1.0;
    
    Genome genome2(2, {}, {}, species.speciesParams.ageOld + 2);
    genome2.fitness = 1.0;
    
    species.addGenome(genome1);
    species.addGenome(genome2);
    
    // Species is old (age >= ageOld), should get old penalty
    EXPECT_DOUBLE_EQ(species.getAvgAdjustedFitness(), 
                    1.0 * species.speciesParams.penaltyOld);
}

// Mutation Rate Tests
TEST_F(SpeciesTest, GetMutationRateForStaleSpecies) {
    Species species("test_species");
    
    // Add genomes with generations that make species stale
    Genome genome1(1, {}, {}, 1);
    genome1.fitness = 1.0;
    genome1.isActive = false;
    
    // Add a genome with a much later generation and lower fitness
    // This should make the species stale since the best fitness hasn't improved
    Genome genome2(2, {}, {}, species.speciesParams.gensHighMutation + 5);
    genome2.fitness = 0.5;  // Lower fitness to make it stale
    genome2.isActive = false;
    
    species.addGenome(genome1);
    species.addGenome(genome2);
    
    // Species is stale, should get high mutation rate
    EXPECT_EQ(species.getMutationRate(), MutationLevel::HIGH);
}

TEST_F(SpeciesTest, GetMutationRateForActiveSpecies) {
    Species species("test_species");
    
    // Add genomes with recent generations
    Genome genome1(1, {}, {}, 1);
    genome1.fitness = 1.0;
    
    Genome genome2(2, {}, {}, 2);
    genome2.fitness = 1.0;
    
    species.addGenome(genome1);
    species.addGenome(genome2);
    
    // Species is active, should get low mutation rate
    EXPECT_EQ(species.getMutationRate(), MutationLevel::LOW);
}
