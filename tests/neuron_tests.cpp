#include <gtest/gtest.h>
#include "../src/neat_ga/neuron.hpp"

using namespace std;
using namespace raylib;

namespace neuron_tests {
    
    class NeuronTest : public ::testing::Test {
    protected:
        void SetUp() override {
            // Common setup code for all tests
            testPosition = Vector2{10.0f, 20.0f};
        }

        Vector2 testPosition;
    };

    // Test neuron creation with different types
    TEST_F(NeuronTest, CreateNeuron) {
        Neuron inputNeuron(1, INPUT, testPosition, 1.0f, false);
        Neuron hiddenNeuron(2, HIDDEN, testPosition, 1.0f, false);
        Neuron outputNeuron(3, OUTPUT, testPosition, 1.0f, false);

        EXPECT_EQ(inputNeuron.neuronId, 1);
        EXPECT_EQ(hiddenNeuron.neuronId, 2);
        EXPECT_EQ(outputNeuron.neuronId, 3);
    }

    // Test neuron cloning
    TEST_F(NeuronTest, CloneNeuron) {
        Neuron original(1, HIDDEN, testPosition, 1.0f, true);
        Neuron* clone = original.clone();

        EXPECT_EQ(clone->neuronId, original.neuronId);
        EXPECT_EQ(clone->neuronType, original.neuronType);
        EXPECT_EQ(clone->position.x, original.position.x);
        EXPECT_EQ(clone->position.y, original.position.y);
        EXPECT_EQ(clone->activationCurve, original.activationCurve);
        EXPECT_EQ(clone->isLoopback, original.isLoopback);

        delete clone; // Clean up the dynamically allocated clone
    }

    // Test neuron with loopback
    TEST_F(NeuronTest, LoopbackNeuron) {
        Neuron loopbackNeuron(1, HIDDEN, testPosition, 1.0f, true);
        EXPECT_TRUE(loopbackNeuron.isLoopback);

        Neuron nonLoopbackNeuron(2, HIDDEN, testPosition, 1.0f, false);
        EXPECT_FALSE(nonLoopbackNeuron.isLoopback);
    }

    // Test neuron position
    TEST_F(NeuronTest, NeuronPosition) {
        Vector2 customPosition{15.0f, 25.0f};
        Neuron neuron(1, HIDDEN, customPosition, 1.0f, false);

        EXPECT_FLOAT_EQ(neuron.position.x, 15.0f);
        EXPECT_FLOAT_EQ(neuron.position.y, 25.0f);
    }

    // Test activation curve
    TEST_F(NeuronTest, ActivationCurve) {
        float customCurve = 2.5f;
        Neuron neuron(1, HIDDEN, testPosition, customCurve, false);

        EXPECT_FLOAT_EQ(neuron.activationCurve, 2.5f);
    }
}

int main(int argc, char **argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
