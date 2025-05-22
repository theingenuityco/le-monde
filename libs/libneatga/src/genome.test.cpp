#include "gtest/gtest.h"
#include "genome.hpp"
#include "innovations.hpp"
#include "mutation.hpp"

using namespace std;

class GenomeTest : public ::testing::Test {
protected:
    GenomeTest() : params{
        .numInputs = 3,
        .numOutputs = 2,
        .numHidden = 0,
        .maxNeurons = 10,
        .maxLinks = 20,
        .probAddNewNeuron = Mutation(0.3, 0.5),
        .probActivationMut = Mutation(0.3, 0.5),
        .probAddNewLink = Mutation(0.3, 0.5),
        .probDisableLink = Mutation(0.3, 0.5),
        .probAddLoopLink = Mutation(0.3, 0.5),
        .probAddDirectLink = Mutation(0.3, 0.5),
        .probWeightMut = Mutation(0.3, 0.5),
        .probWeightReplaced = Mutation(0.3, 0.5),
        .defaultActivationCurve = 1.0,
        .wRange = 1.0,
        .weightShiftDeviation = 0.5,
        .activationShiftDeviation = 0.5,
        .coeffExcess = 1.0,
        .coeffDisjoint = 1.0,
        .coeffWeight = 1.0,
        .coeffMatched = 1.0,
        .speciesBoundary = 0.5,
        .numTriesFindLink = 5,
        .geneSwapRate = 0.5,
        .noFeedback = false,
        .preventChaining = false,
        .chainThreshold = 3
    } {
        // Create innovations tracker
        innovations = new Innovations();
    }

    void SetUp() override {
        // Setup is now handled in constructor
    }

    void TearDown() override {
        delete innovations;
    }
    
    // Helper to create a basic genome with input and output neurons
    Genome* createBasicGenome(GenomeId id = 1, size_t generation = 0) {
        GenomeBuilder builder = Genome::builder(params);
        
        // Add input neurons
        for (size_t i = 0; i < params.numInputs; i++) {
            NeuronId neuronId = innovations->storeNeuron(INPUT);
            Neuron neuron(neuronId, INPUT, {0.0f, static_cast<float>(i)}, params.defaultActivationCurve, false);
            builder.addNeuron(neuron);
        }
        
        // Add bias neuron
        NeuronId biasId = innovations->storeNeuron(BIAS);
        Neuron biasNeuron(biasId, BIAS, {0.0f, static_cast<float>(params.numInputs)}, params.defaultActivationCurve, false);
        builder.addNeuron(biasNeuron);
        
        // Add output neurons
        for (size_t i = 0; i < params.numOutputs; i++) {
            NeuronId neuronId = innovations->storeNeuron(OUTPUT);
            Neuron neuron(neuronId, OUTPUT, {1.0f, static_cast<float>(i)}, params.defaultActivationCurve, false);
            builder.addNeuron(neuron);
        }
        
        return builder.setGenomeId(id).setGeneration(generation).build();
    }

    GenomeParams params;
    Innovations* innovations;
};

// Test basic genome creation
TEST_F(GenomeTest, BasicGenomeCreation) {
    Genome* genome = createBasicGenome(1, 2);
    
    EXPECT_EQ(genome->getId(), 1);
    EXPECT_EQ(genome->getGeneration(), 2);
    EXPECT_EQ(genome->getFitness(), 0.0f);
    EXPECT_EQ(genome->getNeurons().size(), params.numInputs + params.numOutputs + 1); // +1 for bias
    EXPECT_EQ(genome->getLinks().size(), 0);
    
    delete genome;
}

// Test GenomeBuilder operations
TEST_F(GenomeTest, GenomeBuilderOperations) {
    // Create a builder
    GenomeBuilder builder = Genome::builder(params);
    
    // Add a neuron
    NeuronId neuronId = innovations->storeNeuron(INPUT);
    Neuron neuron(neuronId, INPUT, {0.0f, 0.0f}, params.defaultActivationCurve, false);
    builder.addNeuron(neuron);
    
    // Set genome ID and generation
    builder.setGenomeId(1).setGeneration(2);
    
    // Build the genome
    Genome* genome = builder.build();
    
    // Verify the genome properties
    EXPECT_EQ(genome->getId(), 1);
    EXPECT_EQ(genome->getGeneration(), 2);
    EXPECT_EQ(genome->getNeurons().size(), 1);
    EXPECT_EQ(genome->getLinks().size(), 0);
    
    delete genome;
}

// Test genome cloning
TEST_F(GenomeTest, GenomeCloning) {
    // Create a genome with some neurons and links
    Genome* original = createBasicGenome(1, 2);
    
    // Add a link between input and output neurons
    NeuronId inputId = innovations->storeNeuron(INPUT);
    NeuronId outputId = innovations->storeNeuron(OUTPUT);
    InnovationId linkId = innovations->checkOrAddLink(NeuronPair{inputId, outputId});
    Link link(linkId, 0.5f, false, inputId, outputId, false);
    
    GenomeBuilder builder = original->cloneBuilder();
    builder.addLink(link);
    Genome* modified = builder.build();
    
    // Clone the modified genome
    GenomeBuilder cloneBuilder = modified->cloneBuilder();
    Genome* clone = cloneBuilder.build();
    
    // Verify the clone has the same properties
    EXPECT_EQ(clone->getId(), modified->getId());
    EXPECT_EQ(clone->getGeneration(), modified->getGeneration());
    EXPECT_EQ(clone->getNeurons().size(), modified->getNeurons().size());
    EXPECT_EQ(clone->getLinks().size(), modified->getLinks().size());
    
    // Verify the clone has the same neurons
    for (const auto& [id, neuron] : modified->getNeurons()) {
        EXPECT_TRUE(clone->getNeurons().contains(id));
        const Neuron& cloneNeuron = clone->getNeurons().at(id);
        EXPECT_EQ(cloneNeuron.neuronId, neuron.neuronId);
        EXPECT_EQ(cloneNeuron.neuronType, neuron.neuronType);
        EXPECT_EQ(cloneNeuron.activationCurve, neuron.activationCurve);
        EXPECT_EQ(cloneNeuron.isLoopback, neuron.isLoopback);
    }
    
    // Verify the clone has the same links
    for (const auto& [id, link] : modified->getLinks()) {
        EXPECT_TRUE(clone->getLinks().contains(id));
        const Link& cloneLink = clone->getLinks().at(id);
        EXPECT_EQ(cloneLink.innovationId, link.innovationId);
        EXPECT_EQ(cloneLink.weight, link.weight);
        EXPECT_EQ(cloneLink.isFeedback, link.isFeedback);
        EXPECT_EQ(cloneLink.fromNeuronId, link.fromNeuronId);
        EXPECT_EQ(cloneLink.toNeuronId, link.toNeuronId);
        EXPECT_EQ(cloneLink.isEnabled, link.isEnabled);
    }
    
    delete original;
    delete modified;
    delete clone;
}

// Test genome mutation
TEST_F(GenomeTest, GenomeMutation) {
    // Create a basic genome
    Genome* genome = createBasicGenome(1, 2);
    
    // Create a builder for mutation
    GenomeBuilder builder = genome->cloneBuilder();
    
    // Set mutation level to HIGH to ensure mutations occur
    MutationLevel level = MutationLevel::HIGH;
    
    // Mutate the genome
    builder.mutate(&level, innovations);
    
    // Build the mutated genome
    Genome* mutated = builder.build();
    
    // Verify that the genome has been mutated
    // Note: Since mutations are random, we can only verify that the genome structure is valid
    EXPECT_GE(mutated->getNeurons().size(), genome->getNeurons().size());
    EXPECT_GE(mutated->getLinks().size(), genome->getLinks().size());
    
    // Verify that all neurons in the original genome are still present
    for (const auto& [id, neuron] : genome->getNeurons()) {
        EXPECT_TRUE(mutated->getNeurons().contains(id));
    }
    
    // Verify that all links in the original genome are still present
    for (const auto& [id, link] : genome->getLinks()) {
        EXPECT_TRUE(mutated->getLinks().contains(id));
    }
    
    delete genome;
    delete mutated;
}

// Test genome crossover
TEST_F(GenomeTest, GenomeCrossover) {
    // Create two parent genomes
    Genome* parent1 = createBasicGenome(1, 2);
    Genome* parent2 = createBasicGenome(2, 2);
    
    // Get existing neurons from the genomes
    const auto& neurons1 = parent1->getNeurons();
    const auto& neurons2 = parent2->getNeurons();
    
    // Find input and output neurons
    NeuronId inputId1 = 0, outputId1 = 0;
    NeuronId inputId2 = 0, outputId2 = 0;
    
    for (const auto& [id, neuron] : neurons1) {
        if (neuron.neuronType == INPUT) inputId1 = id;
        if (neuron.neuronType == OUTPUT) outputId1 = id;
    }
    
    for (const auto& [id, neuron] : neurons2) {
        if (neuron.neuronType == INPUT) inputId2 = id;
        if (neuron.neuronType == OUTPUT) outputId2 = id;
    }
    
    // Create links between existing neurons
    InnovationId linkId1 = innovations->checkOrAddLink(NeuronPair{inputId1, outputId1});
    Link link1(linkId1, 0.5f, false, inputId1, outputId1, false);
    
    InnovationId linkId2 = innovations->checkOrAddLink(NeuronPair{inputId2, outputId2});
    Link link2(linkId2, 0.7f, false, inputId2, outputId2, false);
    
    // Add links to the genomes
    GenomeBuilder builder1 = parent1->cloneBuilder();
    builder1.addLink(link1);
    Genome* modifiedParent1 = builder1.build();
    
    GenomeBuilder builder2 = parent2->cloneBuilder();
    builder2.addLink(link2);
    Genome* modifiedParent2 = builder2.build();
    
    // Set fitness values to determine which parent is more fit
    modifiedParent1->setFitness(0.8f);
    modifiedParent2->setFitness(0.6f);
    
    // Perform crossover
    GenomeBuilder childBuilder = modifiedParent1->crossover(*modifiedParent2);
    Genome* child = childBuilder.build();
    
    // Verify that the child has inherited properties from both parents
    EXPECT_GE(child->getNeurons().size(), modifiedParent1->getNeurons().size());
    EXPECT_GE(child->getLinks().size(), 0);
    
    // Verify that all neurons from the more fit parent are present
    for (const auto& [id, neuron] : modifiedParent1->getNeurons()) {
        EXPECT_TRUE(child->getNeurons().contains(id));
    }
    
    // Verify that at least one link from the more fit parent is present
    bool hasLinkFromParent1 = false;
    for (const auto& [id, link] : modifiedParent1->getLinks()) {
        if (child->getLinks().contains(id)) {
            hasLinkFromParent1 = true;
            break;
        }
    }
    EXPECT_TRUE(hasLinkFromParent1);
    
    delete parent1;
    delete parent2;
    delete modifiedParent1;
    delete modifiedParent2;
    delete child;
}

// Test genome compatibility scoring
TEST_F(GenomeTest, GenomeCompatibilityScoring) {
    // Create two identical genomes
    Genome* genome1 = createBasicGenome(1, 2);
    Genome* genome2 = createBasicGenome(2, 2);
    
    // Add the same link to both genomes
    NeuronId inputId = innovations->storeNeuron(INPUT);
    NeuronId outputId = innovations->storeNeuron(OUTPUT);
    InnovationId linkId = innovations->checkOrAddLink(NeuronPair{inputId, outputId});
    Link link(linkId, 0.5f, false, inputId, outputId, false);
    
    GenomeBuilder builder1 = genome1->cloneBuilder();
    builder1.addLink(link);
    Genome* modifiedGenome1 = builder1.build();
    
    GenomeBuilder builder2 = genome2->cloneBuilder();
    builder2.addLink(link);
    Genome* modifiedGenome2 = builder2.build();
    
    // Calculate compatibility score
    float score = modifiedGenome1->getCompatibilityScore(*modifiedGenome2);
    
    // Identical genomes should have a very low compatibility score
    EXPECT_LT(score, params.speciesBoundary);
    
    // Create a third genome with a different link
    Genome* genome3 = createBasicGenome(3, 2);
    
    NeuronId inputId3 = innovations->storeNeuron(INPUT);
    NeuronId outputId3 = innovations->storeNeuron(OUTPUT);
    InnovationId linkId3 = innovations->checkOrAddLink(NeuronPair{inputId3, outputId3});
    Link link3(linkId3, 0.7f, false, inputId3, outputId3, false);
    
    GenomeBuilder builder3 = genome3->cloneBuilder();
    builder3.addLink(link3);
    Genome* modifiedGenome3 = builder3.build();
    
    // Calculate compatibility score between different genomes
    float scoreDifferent = modifiedGenome1->getCompatibilityScore(*modifiedGenome3);
    
    // Different genomes should have a higher compatibility score
    EXPECT_GT(scoreDifferent, score);
    
    delete genome1;
    delete genome2;
    delete genome3;
    delete modifiedGenome1;
    delete modifiedGenome2;
    delete modifiedGenome3;
}

// Test genome utility functions
TEST_F(GenomeTest, GenomeUtilityFunctions) {
    // Create a genome
    Genome* genome = createBasicGenome(1, 2);
    
    // Test fitness setting and getting
    genome->setFitness(0.75f);
    EXPECT_EQ(genome->getFitness(), 0.75f);
    
    // Test active state setting and getting
    genome->setActive(true);
    EXPECT_TRUE(genome->isActive);
    
    // Test enabled innovations
    NeuronId inputId = innovations->storeNeuron(INPUT);
    NeuronId outputId = innovations->storeNeuron(OUTPUT);
    InnovationId linkId = innovations->checkOrAddLink(NeuronPair{inputId, outputId});
    Link link(linkId, 0.5f, false, inputId, outputId, true); // Enabled link
    
    GenomeBuilder builder = genome->cloneBuilder();
    builder.addLink(link);
    Genome* modifiedGenome = builder.build();
    
    // Get enabled innovations
    vector<InnovationId> enabledInnovs = modifiedGenome->getEnabledInnovs();
    
    // Verify that the enabled link is in the list
    EXPECT_EQ(enabledInnovs.size(), 1);
    EXPECT_EQ(enabledInnovs[0], linkId);
    
    // Test comparison operators
    Genome* genome2 = createBasicGenome(2, 2);
    genome2->setFitness(0.5f);
    
    // Test equality operator
    EXPECT_FALSE(*genome == *genome2);
    
    // Test less than operator (based on fitness)
    EXPECT_TRUE(*genome2 < *genome);
    
    delete genome;
    delete genome2;
    delete modifiedGenome;
}
