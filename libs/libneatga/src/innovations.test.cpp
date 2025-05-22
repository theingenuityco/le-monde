#include "gtest/gtest.h"
#include "innovations.hpp"

using namespace std;

    
class InnovationsTest : public ::testing::Test {
protected:
    void SetUp() override {
        innovations = new Innovations();
    }

    void TearDown() override {
        delete innovations;
    }

    Innovations* innovations;
};

// Test storing neurons
TEST_F(InnovationsTest, StoreNeuron) {
    NeuronId inputId = innovations->storeNeuron(INPUT);
    NeuronId hiddenId = innovations->storeNeuron(HIDDEN);
    NeuronId outputId = innovations->storeNeuron(OUTPUT);

    EXPECT_EQ(inputId, 1);
    EXPECT_EQ(hiddenId, 2);
    EXPECT_EQ(outputId, 3);
}

// Test storing and checking links
TEST_F(InnovationsTest, StoreAndCheckLink) {
    NeuronId fromId = innovations->storeNeuron(INPUT);
    NeuronId toId = innovations->storeNeuron(OUTPUT);

    // First link should get innovation ID 1
    InnovationId firstLinkId = innovations->checkOrAddLink(NeuronPair{fromId, toId});
    EXPECT_EQ(firstLinkId, 1);

    // Same link should return same innovation ID
    InnovationId sameLinkId = innovations->checkOrAddLink(NeuronPair{fromId, toId});
    EXPECT_EQ(sameLinkId, 1);

    // Different link should get new innovation ID
    NeuronId newToId = innovations->storeNeuron(OUTPUT);
    InnovationId newLinkId = innovations->checkOrAddLink(NeuronPair{fromId, newToId});
    EXPECT_EQ(newLinkId, 2);
}

// Test link splitting
TEST_F(InnovationsTest, CheckNewSplit) {
    NeuronId fromId = innovations->storeNeuron(INPUT);
    NeuronId toId = innovations->storeNeuron(OUTPUT);

    // First split should create new neuron and links
    auto [link1Id, splitNeuronId, link2Id] = innovations->checkOrAddSplit(NeuronPair{fromId, toId});
    EXPECT_EQ(link1Id, 1);
    EXPECT_EQ(splitNeuronId, 3);  // Should be the third neuron (after input and output)
    EXPECT_EQ(link2Id, 2);

    // Same split should return same IDs
    auto [sameLink1Id, sameSplitNeuronId, sameLink2Id] = innovations->checkOrAddSplit(NeuronPair{fromId, toId});
    EXPECT_EQ(sameLink1Id, link1Id);
    EXPECT_EQ(sameSplitNeuronId, splitNeuronId);
    EXPECT_EQ(sameLink2Id, link2Id);
}

// Test multiple splits
TEST_F(InnovationsTest, MultipleSplits) {
    NeuronId fromId = innovations->storeNeuron(INPUT);
    NeuronId toId = innovations->storeNeuron(OUTPUT);

    // First split
    auto [link1Id1, splitNeuronId1, link2Id1] = innovations->checkOrAddSplit(NeuronPair{fromId, toId});
    
    // Split the first link
    auto [link1Id2, splitNeuronId2, link2Id2] = innovations->checkOrAddSplit(NeuronPair{fromId, splitNeuronId1});
    
    // Split the second link
    auto [link1Id3, splitNeuronId3, link2Id3] = innovations->checkOrAddSplit(NeuronPair{splitNeuronId1, toId});

    // Verify all innovation IDs are unique
    EXPECT_NE(link1Id1, link1Id2);
    EXPECT_NE(link1Id2, link1Id3);
    EXPECT_NE(link2Id1, link2Id2);
    EXPECT_NE(link2Id2, link2Id3);
}

// Test link checking
TEST_F(InnovationsTest, CheckLink) {
    NeuronId fromId = innovations->storeNeuron(INPUT);
    NeuronId toId = innovations->storeNeuron(OUTPUT);
    
    // Link shouldn't exist initially
    EXPECT_FALSE(innovations->checkLink(NeuronPair{fromId, toId}));
    
    // Add the link
    innovations->checkOrAddLink(NeuronPair{fromId, toId});
    
    // Link should exist now
    EXPECT_TRUE(innovations->checkLink(NeuronPair{fromId, toId}));
    
    // Different link should not exist
    NeuronId newToId = innovations->storeNeuron(OUTPUT);
    EXPECT_FALSE(innovations->checkLink(NeuronPair{fromId, newToId}));
}

// Test split checking
TEST_F(InnovationsTest, CheckSplit) {
    NeuronId fromId = innovations->storeNeuron(INPUT);
    NeuronId toId = innovations->storeNeuron(OUTPUT);
    
    // Split shouldn't exist initially
    EXPECT_FALSE(innovations->checkSplit(NeuronPair{fromId, toId}));
    
    // Add the split
    innovations->checkOrAddSplit(NeuronPair{fromId, toId});
    
    // Split should exist now
    EXPECT_TRUE(innovations->checkSplit(NeuronPair{fromId, toId}));
    
    // Different split should not exist
    NeuronId newToId = innovations->storeNeuron(OUTPUT);
    EXPECT_FALSE(innovations->checkSplit(NeuronPair{fromId, newToId}));
}

// Test neuron count increment
TEST_F(InnovationsTest, NeuronCountIncrement) {
    NeuronId firstId = innovations->storeNeuron(INPUT);
    EXPECT_EQ(firstId, 1);
    
    NeuronId secondId = innovations->storeNeuron(INPUT);
    EXPECT_EQ(secondId, 2);
    
    NeuronId thirdId = innovations->storeNeuron(INPUT);
    EXPECT_EQ(thirdId, 3);
}

// Test duplicate link handling
TEST_F(InnovationsTest, DuplicateLink) {
    NeuronId fromId = innovations->storeNeuron(INPUT);
    NeuronId toId = innovations->storeNeuron(OUTPUT);
    
    InnovationId firstLinkId = innovations->checkOrAddLink(NeuronPair{fromId, toId});
    InnovationId secondLinkId = innovations->checkOrAddLink(NeuronPair{fromId, toId});
    
    EXPECT_EQ(firstLinkId, secondLinkId);
}

// Test duplicate split handling
TEST_F(InnovationsTest, DuplicateSplit) {
    NeuronId fromId = innovations->storeNeuron(INPUT);
    NeuronId toId = innovations->storeNeuron(OUTPUT);
    
    // First split
    auto [link1Id1, splitNeuronId1, link2Id1] = innovations->checkOrAddSplit(NeuronPair{fromId, toId});
    
    // Same split should return same data
    auto [link1Id2, splitNeuronId2, link2Id2] = innovations->checkOrAddSplit(NeuronPair{fromId, toId});
    EXPECT_EQ(link1Id1, link1Id2);
    EXPECT_EQ(splitNeuronId1, splitNeuronId2);
    EXPECT_EQ(link2Id1, link2Id2);
}
