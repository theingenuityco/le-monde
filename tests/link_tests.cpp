#include <gtest/gtest.h>
#include "../src/neat_ga/link.hpp"

using namespace std;

namespace link_tests {
    
    class LinkTest : public ::testing::Test {
    protected:
        void SetUp() override {
            // Common setup code for all tests
            testInnovationId = 1;
            testWeight = 0.5f;
            testFromNeuronId = 1;
            testToNeuronId = 2;
        }

        InnovationId testInnovationId;
        float testWeight;
        NeuronId testFromNeuronId;
        NeuronId testToNeuronId;
    };

    // Test link creation
    TEST_F(LinkTest, CreateLink) {
        Link link(
            testInnovationId,
            testWeight,
            false,  // isFeedback
            testFromNeuronId,
            testToNeuronId,
            false   // isLooplink
        );

        EXPECT_EQ(link.innovationId, testInnovationId);
        EXPECT_FLOAT_EQ(link.weight, testWeight);
        EXPECT_EQ(link.fromNeuronId, testFromNeuronId);
        EXPECT_EQ(link.toNeuronId, testToNeuronId);
        EXPECT_FALSE(link.isFeedback);
        EXPECT_FALSE(link.isLooplink);
        EXPECT_TRUE(link.isEnabled);  // Should be enabled by default
    }

    // Test link cloning
    TEST_F(LinkTest, CloneLink) {
        Link original(
            testInnovationId,
            testWeight,
            true,   // isFeedback
            testFromNeuronId,
            testToNeuronId,
            true    // isLooplink
        );
        Link* clone = original.clone();

        EXPECT_EQ(clone->innovationId, original.innovationId);
        EXPECT_FLOAT_EQ(clone->weight, original.weight);
        EXPECT_EQ(clone->fromNeuronId, original.fromNeuronId);
        EXPECT_EQ(clone->toNeuronId, original.toNeuronId);
        EXPECT_EQ(clone->isFeedback, original.isFeedback);
        EXPECT_EQ(clone->isLooplink, original.isLooplink);
        EXPECT_EQ(clone->isEnabled, original.isEnabled);

        delete clone; // Clean up the dynamically allocated clone
    }

    // Test feedback link
    TEST_F(LinkTest, FeedbackLink) {
        Link feedbackLink(
            testInnovationId,
            testWeight,
            true,   // isFeedback
            testFromNeuronId,
            testToNeuronId,
            false   // isLooplink
        );
        EXPECT_TRUE(feedbackLink.isFeedback);

        Link nonFeedbackLink(
            testInnovationId,
            testWeight,
            false,  // isFeedback
            testFromNeuronId,
            testToNeuronId,
            false   // isLooplink
        );
        EXPECT_FALSE(nonFeedbackLink.isFeedback);
    }

    // Test loop link
    TEST_F(LinkTest, LoopLink) {
        Link loopLink(
            testInnovationId,
            testWeight,
            false,  // isFeedback
            testFromNeuronId,
            testFromNeuronId,  // Same neuron for loop
            true    // isLooplink
        );
        EXPECT_TRUE(loopLink.isLooplink);

        Link nonLoopLink(
            testInnovationId,
            testWeight,
            false,  // isFeedback
            testFromNeuronId,
            testToNeuronId,
            false   // isLooplink
        );
        EXPECT_FALSE(nonLoopLink.isLooplink);
    }
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
