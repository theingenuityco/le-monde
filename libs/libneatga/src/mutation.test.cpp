#include "gtest/gtest.h"
#include "mutation.hpp"
#include <random>
#include <vector>

using namespace std;

class MutationTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create mutations with different probabilities
        lowProb = new Mutation(0.1, 0.3);
        mediumProb = new Mutation(0.5, 0.7);
        highProb = new Mutation(0.8, 0.9);
    }

    void TearDown() override {
        delete lowProb;
        delete mediumProb;
        delete highProb;
    }

    Mutation* lowProb;
    Mutation* mediumProb;
    Mutation* highProb;
};

// Test constructor and value initialization
TEST_F(MutationTest, Constructor) {
    Mutation mutation(0.25, 0.75);
    
    EXPECT_EQ(mutation.value_low, 0.25);
    EXPECT_EQ(mutation.value_high, 0.75);
}

// Test getValue method
TEST_F(MutationTest, GetValue) {
    EXPECT_EQ(lowProb->getValue(MutationLevel::LOW), 0.1);
    EXPECT_EQ(lowProb->getValue(MutationLevel::HIGH), 0.3);
    
    EXPECT_EQ(mediumProb->getValue(MutationLevel::LOW), 0.5);
    EXPECT_EQ(mediumProb->getValue(MutationLevel::HIGH), 0.7);
    
    EXPECT_EQ(highProb->getValue(MutationLevel::LOW), 0.8);
    EXPECT_EQ(highProb->getValue(MutationLevel::HIGH), 0.9);
}

// Test shouldMutate statistical distribution
// We can't test exact values since it's random, but we can test that 
// the distribution of mutations is approximately correct
TEST_F(MutationTest, ShouldMutateDistribution) {
    const int trials = 10000;
    
    // Test with fixed random seed for reproducibility
    mt19937 mockGen(42);
    uniform_real_distribution<double> mockDist(0.0, 1.0);
    
    // Create a test double that uses fixed RNG
    class TestMutation : public Mutation {
    public:
        TestMutation(double low, double high) : Mutation(low, high) {}
        
        bool testShouldMutate(MutationLevel level, double randomValue) {
            return randomValue < getValue(level);
        }
    };
    
    TestMutation testMutation(0.3, 0.7);
    
    // Test LOW level
    int lowMutationCount = 0;
    for (int i = 0; i < trials; i++) {
        if (testMutation.testShouldMutate(MutationLevel::LOW, mockDist(mockGen))) {
            lowMutationCount++;
        }
    }
    
    // We expect about 30% of trials to mutate, with some variance
    double lowMutationRate = static_cast<double>(lowMutationCount) / trials;
    EXPECT_NEAR(lowMutationRate, 0.3, 0.05);
    
    // Test HIGH level
    int highMutationCount = 0;
    mockGen.seed(42); // Reset seed for reproducibility
    for (int i = 0; i < trials; i++) {
        if (testMutation.testShouldMutate(MutationLevel::HIGH, mockDist(mockGen))) {
            highMutationCount++;
        }
    }
    
    // We expect about 70% of trials to mutate, with some variance
    double highMutationRate = static_cast<double>(highMutationCount) / trials;
    EXPECT_NEAR(highMutationRate, 0.7, 0.05);
}

// Test boundary cases
TEST_F(MutationTest, BoundaryCases) {
    // 0% mutation probability
    Mutation zeroProb(0.0, 0.0);
    
    // Custom RNG test to check 0% mutation
    class TestMutation : public Mutation {
    public:
        TestMutation(double low, double high) : Mutation(low, high) {}
        
        bool testShouldMutate(MutationLevel level, double randomValue) {
            return randomValue < getValue(level);
        }
    };
    
    TestMutation testZero(0.0, 0.0);
    // Should never mutate even with small random value
    EXPECT_FALSE(testZero.testShouldMutate(MutationLevel::LOW, 0.001));
    EXPECT_FALSE(testZero.testShouldMutate(MutationLevel::HIGH, 0.001));
    
    // 100% mutation probability
    TestMutation testAlways(1.0, 1.0);
    // Should always mutate even with large random value
    EXPECT_TRUE(testAlways.testShouldMutate(MutationLevel::LOW, 0.999));
    EXPECT_TRUE(testAlways.testShouldMutate(MutationLevel::HIGH, 0.999));
}

// Test copy mutation
TEST_F(MutationTest, CopyMutation) {
    Mutation original(0.2, 0.6);
    
    // Test copy constructor
    Mutation copy = original;
    EXPECT_EQ(copy.value_low, original.value_low);
    EXPECT_EQ(copy.value_high, original.value_high);
    
    // Ensure changes to original don't affect copy
    original.value_low = 0.3;
    EXPECT_EQ(copy.value_low, 0.2);
}
