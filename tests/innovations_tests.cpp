#include <gtest/gtest.h>
#include "../src/neat_ga/innovations.hpp"

using namespace std;

namespace innovations_tests {
    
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
        InnovationId firstLinkId = innovations->checkNewLink(NeuronPair{fromId, toId});
        EXPECT_EQ(firstLinkId, 1);

        // Same link should return same innovation ID
        InnovationId sameLinkId = innovations->checkNewLink(NeuronPair{fromId, toId});
        EXPECT_EQ(sameLinkId, 1);

        // Different link should get new innovation ID
        NeuronId newToId = innovations->storeNeuron(OUTPUT);
        InnovationId newLinkId = innovations->checkNewLink(NeuronPair{fromId, newToId});
        EXPECT_EQ(newLinkId, 2);
    }

    // Test link splitting
    TEST_F(InnovationsTest, CheckNewSplit) {
        NeuronId fromId = innovations->storeNeuron(INPUT);
        NeuronId toId = innovations->storeNeuron(OUTPUT);

        // First split should create new neuron and links
        auto [link1Id, splitNeuronId, link2Id] = innovations->checkNewSplit(NeuronPair{fromId, toId});
        EXPECT_EQ(link1Id, 1);
        EXPECT_EQ(splitNeuronId, 3);  // Should be the third neuron (after input and output)
        EXPECT_EQ(link2Id, 2);

        // Same split should return same IDs
        auto [sameLink1Id, sameSplitNeuronId, sameLink2Id] = innovations->checkNewSplit(NeuronPair{fromId, toId});
        EXPECT_EQ(sameLink1Id, link1Id);
        EXPECT_EQ(sameSplitNeuronId, splitNeuronId);
        EXPECT_EQ(sameLink2Id, link2Id);
    }

    // Test multiple splits
    TEST_F(InnovationsTest, MultipleSplits) {
        NeuronId fromId = innovations->storeNeuron(INPUT);
        NeuronId toId = innovations->storeNeuron(OUTPUT);

        // First split
        auto [link1Id1, splitNeuronId1, link2Id1] = innovations->checkNewSplit(NeuronPair{fromId, toId});
        
        // Split the first link
        auto [link1Id2, splitNeuronId2, link2Id2] = innovations->checkNewSplit(NeuronPair{fromId, splitNeuronId1});
        
        // Split the second link
        auto [link1Id3, splitNeuronId3, link2Id3] = innovations->checkNewSplit(NeuronPair{splitNeuronId1, toId});

        // Verify all innovation IDs are unique
        EXPECT_NE(link1Id1, link1Id2);
        EXPECT_NE(link1Id2, link1Id3);
        EXPECT_NE(link2Id1, link2Id2);
        EXPECT_NE(link2Id2, link2Id3);
    }

    // Test neuron database
    TEST_F(InnovationsTest, NeuronDatabase) {
        NeuronId neuronId = innovations->storeNeuron(INPUT);
        // Note: We need to add a getter for neuronDb to make this test work
        // For now, we can verify the neuron was stored by checking its ID
        EXPECT_EQ(neuronId, 1);
    }

    // Test links database
    TEST_F(InnovationsTest, LinksDatabase) {
        NeuronId fromId = innovations->storeNeuron(INPUT);
        NeuronId toId = innovations->storeNeuron(OUTPUT);
        InnovationId linkId = innovations->checkNewLink(NeuronPair{fromId, toId});
        
        // Verify the link was stored by checking its ID
        InnovationId sameLinkId = innovations->checkNewLink(NeuronPair{fromId, toId});
        EXPECT_EQ(sameLinkId, linkId);
    }

    // Test splits database
    TEST_F(InnovationsTest, SplitsDatabase) {
        NeuronId fromId = innovations->storeNeuron(INPUT);
        NeuronId toId = innovations->storeNeuron(OUTPUT);
        
        // First split
        auto [link1Id1, splitNeuronId1, link2Id1] = innovations->checkNewSplit(NeuronPair{fromId, toId});
        
        // Same split should return same data
        auto [link1Id2, splitNeuronId2, link2Id2] = innovations->checkNewSplit(NeuronPair{fromId, toId});
        EXPECT_EQ(link1Id1, link1Id2);
        EXPECT_EQ(splitNeuronId1, splitNeuronId2);
        EXPECT_EQ(link2Id1, link2Id2);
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
        
        InnovationId firstLinkId = innovations->checkNewLink(NeuronPair{fromId, toId});
        InnovationId secondLinkId = innovations->checkNewLink(NeuronPair{fromId, toId});
        
        EXPECT_EQ(firstLinkId, secondLinkId);
    }

    // Test duplicate split handling
    TEST_F(InnovationsTest, DuplicateSplit) {
        NeuronId fromId = innovations->storeNeuron(INPUT);
        NeuronId toId = innovations->storeNeuron(OUTPUT);
        
        // First split
        auto [link1Id1, splitNeuronId1, link2Id1] = innovations->checkNewSplit(NeuronPair{fromId, toId});
        
        // Same split should return same data
        auto [link1Id2, splitNeuronId2, link2Id2] = innovations->checkNewSplit(NeuronPair{fromId, toId});
        EXPECT_EQ(link1Id1, link1Id2);
        EXPECT_EQ(splitNeuronId1, splitNeuronId2);
        EXPECT_EQ(link2Id1, link2Id2);
    }
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
} 

