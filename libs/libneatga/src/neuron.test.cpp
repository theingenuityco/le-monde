#include "gtest/gtest.h"
#include "neuron.hpp"

using namespace std;
    
class NeuronTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Common setup code for all tests
        testX = 10.0;
        testY = 20.0;
    }

    double testX;
    double testY;
};

// Test neuron creation with different types
TEST_F(NeuronTest, CreateNeuron) {
    Neuron inputNeuron(1, INPUT, testX, testY, 1.0, false);
    Neuron hiddenNeuron(2, HIDDEN, testX, testY, 1.0, false);
    Neuron outputNeuron(3, OUTPUT, testX, testY, 1.0, false);

    EXPECT_EQ(inputNeuron.neuronId, 1);
    EXPECT_EQ(hiddenNeuron.neuronId, 2);
    EXPECT_EQ(outputNeuron.neuronId, 3);
}

// Test neuron cloning
TEST_F(NeuronTest, CloneNeuron) {
    Neuron original(1, HIDDEN, testX, testY, 1.0, true);
    Neuron* clone = original.clone();

    EXPECT_EQ(clone->neuronId, original.neuronId);
    EXPECT_EQ(clone->neuronType, original.neuronType);
    EXPECT_EQ(clone->positionX, original.positionX);
    EXPECT_EQ(clone->positionY, original.positionY);
    EXPECT_EQ(clone->activationCurve, original.activationCurve);
    EXPECT_EQ(clone->isLoopback, original.isLoopback);

    delete clone; // Clean up the dynamically allocated clone
}

// Test neuron with loopback
TEST_F(NeuronTest, LoopbackNeuron) {
    Neuron loopbackNeuron(1, HIDDEN, testX, testY, 1.0, true);
    EXPECT_TRUE(loopbackNeuron.isLoopback);

    Neuron nonLoopbackNeuron(2, HIDDEN, testX, testY, 1.0, false);
    EXPECT_FALSE(nonLoopbackNeuron.isLoopback);
}

// Test neuron position
TEST_F(NeuronTest, NeuronPosition) {
    double customX = 15.0;
    double customY = 25.0;
    Neuron neuron(1, HIDDEN, customX, customY, 1.0, false);

    EXPECT_DOUBLE_EQ(neuron.positionX, 15.0);
    EXPECT_DOUBLE_EQ(neuron.positionY, 25.0);
}

// Test activation curve
TEST_F(NeuronTest, ActivationCurve) {
    double customCurve = 2.5;
    Neuron neuron(1, HIDDEN, testX, testY, customCurve, false);

    EXPECT_DOUBLE_EQ(neuron.activationCurve, 2.5);
}
