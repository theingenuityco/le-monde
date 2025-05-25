#include <gtest/gtest.h>
#include "neural_net.hpp"
#include <unordered_map>
#include <cmath>
#include "raylib.hpp"

using namespace std;
using namespace raylib;

// Helper function to create test parameters
NeuralNetParams createTestParams() {
    NeuralNetParams params;
    params.shouldActivateInputs = false;
    params.isRunTypeActive = true;
    return params;
}

// Test scaled sigmoid activation with different weighted sums and curve parameters
TEST(ActivationFuncTest, ScaledSigmoidActivation) {
    ActivationFunc scaledSigmoid(ActivationFuncType::ScaledSigmoid, 1.0);

    // (2.0 / (1.0 + e^0)) - 1.0 = (2.0 / 2.0) - 1.0 = 0.0
    EXPECT_NEAR(scaledSigmoid.activate(0.0), 0.0, 1e-10);

    ActivationFunc scaledSigmoid2(ActivationFuncType::ScaledSigmoid, 2.0);
    // (2.0 / (1.0 + e^(-2.0))) - 1.0 ≈ 0.7615941559557649
    EXPECT_NEAR(scaledSigmoid2.activate(1.0), 0.7615941559557649, 1e-10);

    // (2.0 / (1.0 + e^(2.0))) - 1.0 ≈ -0.7615941559557649
    EXPECT_NEAR(scaledSigmoid2.activate(-1.0), -0.7615941559557649, 1e-10);

    EXPECT_NEAR(scaledSigmoid.activate(100.0), 1.0, 1e-10);
    EXPECT_NEAR(scaledSigmoid.activate(-100.0), -1.0, 1e-10);
}

// Test tanh activation with different weighted sums and curve parameters
TEST(ActivationFuncTest, TanhActivation) {
    ActivationFunc tanh(ActivationFuncType::Tanh, 1.0);

    EXPECT_NEAR(tanh.activate(0.0), 0.0, 1e-10);

    ActivationFunc tanh2(ActivationFuncType::Tanh, 2.0);
    // tanh(2.0) ≈ 0.9640275800758169
    EXPECT_NEAR(tanh2.activate(1.0), 0.9640275800758169, 1e-10);

    // tanh(-2.0) ≈ -0.9640275800758169
    EXPECT_NEAR(tanh2.activate(-1.0), -0.9640275800758169, 1e-10);

    EXPECT_NEAR(tanh.activate(100.0), 1.0, 1e-10);
    EXPECT_NEAR(tanh.activate(-100.0), -1.0, 1e-10);
}

// Test sigmoid activation with different weighted sums and curve parameters
TEST(ActivationFuncTest, SigmoidActivation) {
    ActivationFunc sigmoid(ActivationFuncType::Sigmoid, 1.0);

    // 1.0 / (1.0 + e^0) = 0.5
    EXPECT_NEAR(sigmoid.activate(0.0), 0.5, 1e-10);

    // 1.0 / (1.0 + e^(-1.0)) ≈ 0.7310585786300049
    EXPECT_NEAR(sigmoid.activate(1.0), 0.7310585786300049, 1e-10);

    // 1.0 / (1.0 + e^(1.0)) ≈ 0.2689414213699951
    EXPECT_NEAR(sigmoid.activate(-1.0), 0.2689414213699951, 1e-10);

    EXPECT_NEAR(sigmoid.activate(100.0), 1.0, 1e-10);
    EXPECT_NEAR(sigmoid.activate(-100.0), 0.0, 1e-10);
}

// Test gaussian activation with different weighted sums and curve parameters
TEST(ActivationFuncTest, GaussianActivation) {
    ActivationFunc gaussian(ActivationFuncType::Gaussian, 1.0);

    // e^(-0^2/(2*1^2)) = e^0 = 1.0
    EXPECT_NEAR(gaussian.activate(0.0), 1.0, 1e-10);

    // e^(-1^2/(2*1^2)) = e^(-1/2) ≈ 0.6065306597126334
    EXPECT_NEAR(gaussian.activate(1.0), 0.6065306597126334, 1e-10);

    // e^(-2^2/(2*1^2)) = e^(-2) ≈ 0.1353352832366127
    EXPECT_NEAR(gaussian.activate(2.0), 0.1353352832366127, 1e-10);

    EXPECT_NEAR(gaussian.activate(100.0), 0.0, 1e-10);
    EXPECT_NEAR(gaussian.activate(-100.0), 0.0, 1e-10);
}

// Test network initialization with basic structure
TEST(NeuralNetTest, NetworkInitialization) {
    auto params = createTestParams();
    unordered_map<NeuronId, Neuron> neurons;
    unordered_map<InnovationId, Link> links;

    NeuronId inputId = 1;
    NeuronId outputId = 2;

    neurons.emplace(inputId, Neuron(
        inputId,
        INPUT,
        Vector2{0.0f, 0.0f},
        1.0f,
        false
    ));

    neurons.emplace(outputId, Neuron(
        outputId,
        OUTPUT,
        Vector2{1.0f, 0.0f},
        1.0f,
        false
    ));

    InnovationId linkId = 1;
    links.emplace(linkId, Link(
        linkId,
        1.0f,
        false,
        inputId,
        outputId,
        false
    ));

    NeuralNet network(params, neurons, links);
    EXPECT_EQ(network.inputIds.size(), 1);
    EXPECT_EQ(network.outputIds.size(), 1);
    EXPECT_EQ(network.hiddenIds.size(), 0);
}

// Test bias neuron initialization
TEST(NeuralNetTest, BiasNeuronInitialization) {
    auto params = createTestParams();
    unordered_map<NeuronId, Neuron> neurons;
    unordered_map<InnovationId, Link> links;

    NeuronId biasId = 1;
    neurons.emplace(biasId, Neuron(
        biasId,
        BIAS,
        Vector2{0.0f, 0.0f},
        1.0f,
        false
    ));

    NeuralNet network(params, neurons, links);
    EXPECT_EQ(network.inputIds.size(), 1);
    EXPECT_EQ(network.inputIds[0], biasId);
    
    // Use find to get node output
    auto nodeIt = network.nodes.find(biasId);
    ASSERT_NE(nodeIt, network.nodes.end());
    EXPECT_NEAR(nodeIt->second.output, 1.0, 1e-10);
}

// Test link initialization
TEST(NeuralNetTest, LinkInitialization) {
    auto params = createTestParams();
    unordered_map<NeuronId, Neuron> neurons;
    unordered_map<InnovationId, Link> links;

    NeuronId neuron1Id = 1;
    NeuronId neuron2Id = 2;

    neurons.emplace(neuron1Id, Neuron(
        neuron1Id,
        INPUT,
        Vector2{0.0f, 0.0f},
        1.0f,
        false
    ));

    neurons.emplace(neuron2Id, Neuron(
        neuron2Id,
        OUTPUT,
        Vector2{1.0f, 0.0f},
        1.0f,
        false
    ));

    InnovationId enabledLinkId = 1;
    links.emplace(enabledLinkId, Link(
        enabledLinkId,
        neuron1Id,
        neuron2Id,
        1.0f,
        false,
        false
    ));

    NeuralNet network(params, neurons, links);
    auto nodeIt = network.nodes.find(neuron2Id);
    ASSERT_NE(nodeIt, network.nodes.end());
    EXPECT_EQ(nodeIt->second.inputConnections.size(), 1);

    InnovationId disabledLinkId = 2;
    links.emplace(disabledLinkId, Link(
        disabledLinkId,
        1.0f,
        false,
        neuron1Id,
        neuron2Id,
        false
    ));
    // We need to explicitly set isEnabled to false
    links.find(disabledLinkId)->second.isEnabled = false;

    NeuralNet network2(params, neurons, links);
    // The second network should still only have one connection since the second link is disabled
    auto nodeIt2 = network2.nodes.find(neuron2Id);
    ASSERT_NE(nodeIt2, network2.nodes.end());
    EXPECT_EQ(nodeIt2->second.inputConnections.size(), 1);
}

// Test node sorting
TEST(NeuralNetTest, NodeSorting) {
    auto params = createTestParams();
    unordered_map<NeuronId, Neuron> neurons;
    unordered_map<InnovationId, Link> links;

    NeuronId neuron1Id = 1;
    NeuronId neuron2Id = 2;
    NeuronId neuron3Id = 3;

    neurons.emplace(neuron1Id, Neuron(
        neuron1Id,
        HIDDEN,
        Vector2{1.0f, 0.0f},
        1.0f,
        false
    ));

    neurons.emplace(neuron2Id, Neuron(
        neuron2Id,
        HIDDEN,
        Vector2{0.0f, 1.0f},
        1.0f,
        false
    ));

    neurons.emplace(neuron3Id, Neuron(
        neuron3Id,
        HIDDEN,
        Vector2{0.0f, 0.0f},
        1.0f,
        false
    ));

    NeuralNet network(params, neurons, links);

    vector<float> xPositions;
    for (NodeId id : network.hiddenIds) {
        auto nodeIt = network.nodes.find(id);
        ASSERT_NE(nodeIt, network.nodes.end());
        xPositions.push_back(nodeIt->second.position.x);
    }
    vector<float> expectedXPositions{0.0f, 0.0f, 1.0f};
    EXPECT_EQ(xPositions, expectedXPositions);

    vector<float> yPositions;
    for (NodeId id : network.hiddenIds) {
        auto nodeIt = network.nodes.find(id);
        ASSERT_NE(nodeIt, network.nodes.end());
        yPositions.push_back(nodeIt->second.position.y);
    }
    vector<float> expectedYPositions{0.0f, 1.0f, 0.0f};
    EXPECT_EQ(yPositions, expectedYPositions);
}

// Test network update with single layer
TEST(NeuralNetTest, SingleLayerUpdate) {
    auto params = createTestParams();
    unordered_map<NeuronId, Neuron> neurons;
    unordered_map<InnovationId, Link> links;

    // Create input and output neurons
    NeuronId inputId = 1;
    NeuronId outputId = 2;

    neurons.emplace(inputId, Neuron(
        inputId,
        INPUT,
        Vector2{0.0f, 0.0f},
        1.0f,
        false
    ));

    neurons.emplace(outputId, Neuron(
        outputId,
        OUTPUT,
        Vector2{1.0f, 0.0f},
        1.0f,
        false
    ));

    // Create a link with weight 1.0
    InnovationId linkId = 1;
    links.emplace(linkId, Link(
        linkId,
        inputId,
        outputId,
        1.0f,
        false,
        false
    ));

    NeuralNet network(params, neurons, links);

    // Test with input 1.0
    vector<double> inputs = {1.0};
    vector<double> outputs = network.update(inputs);
    EXPECT_EQ(outputs.size(), 1);
    EXPECT_NEAR(outputs[0], tanh(1.0), 1e-10);

    // Test with input -1.0
    inputs = {-1.0};
    outputs = network.update(inputs);
    EXPECT_EQ(outputs.size(), 1);
    EXPECT_NEAR(outputs[0], tanh(-1.0), 1e-10);
}

// Test input validation
TEST(NeuralNetTest, InputValidation) {
    auto params = createTestParams();
    unordered_map<NeuronId, Neuron> neurons;
    unordered_map<InnovationId, Link> links;

    // Create two input neurons
    NeuronId input1Id = 1;
    NeuronId input2Id = 2;
    NeuronId outputId = 3;

    neurons.emplace(input1Id, Neuron(
        input1Id,
        INPUT,
        Vector2{0.0f, 0.0f},
        1.0f,
        false
    ));

    neurons.emplace(input2Id, Neuron(
        input2Id,
        INPUT,
        Vector2{0.0f, 1.0f},
        1.0f,
        false
    ));

    neurons.emplace(outputId, Neuron(
        outputId,
        OUTPUT,
        Vector2{1.0f, 0.0f},
        1.0f,
        false
    ));

    NeuralNet network(params, neurons, links);

    // Test with too few inputs
    vector<double> inputs = {1.0};
    EXPECT_THROW(network.update(inputs), runtime_error);

    // Test with too many inputs
    inputs = {1.0, 2.0, 3.0};
    EXPECT_THROW(network.update(inputs), runtime_error);
}

// Test active vs snapshot mode
TEST(NeuralNetTest, ActiveVsSnapshotMode) {
    // Create parameters for active mode
    auto activeParams = createTestParams();
    activeParams.isRunTypeActive = true;

    // Create parameters for snapshot mode
    auto snapshotParams = createTestParams();
    snapshotParams.isRunTypeActive = false;

    unordered_map<NeuronId, Neuron> neurons;
    unordered_map<InnovationId, Link> links;

    // Create a simple network with one hidden layer
    NeuronId inputId = 1;
    NeuronId hiddenId = 2;
    NeuronId outputId = 3;

    neurons.emplace(inputId, Neuron(
        inputId,
        INPUT,
        Vector2{0.0f, 0.0f},
        1.0f,
        false
    ));

    neurons.emplace(hiddenId, Neuron(
        hiddenId,
        HIDDEN,
        Vector2{0.5f, 0.0f},
        1.0f,
        false
    ));

    neurons.emplace(outputId, Neuron(
        outputId,
        OUTPUT,
        Vector2{1.0f, 0.0f},
        1.0f,
        false
    ));

    // Create links
    InnovationId link1Id = 1;
    InnovationId link2Id = 2;

    links.emplace(link1Id, Link(
        link1Id,
        1.0f,
        false,
        inputId,
        hiddenId,
        false
    ));

    links.emplace(link2Id, Link(
        link2Id,
        1.0f,
        false,
        hiddenId,
        outputId,
        false
    ));

    // Test in active mode
    NeuralNet activeNetwork(activeParams, neurons, links);
    vector<double> inputs = {1.0};
    vector<double> activeOutputs = activeNetwork.update(inputs);

    // Test in snapshot mode
    NeuralNet snapshotNetwork(snapshotParams, neurons, links);
    vector<double> snapshotOutputs = snapshotNetwork.update(inputs);

    // In this case, both modes should produce the same result
    // because the network is simple enough
    EXPECT_NEAR(activeOutputs[0], snapshotOutputs[0], 1e-10);
}

// Test multiple layer propagation
TEST(NeuralNetTest, MultipleLayerPropagation) {
    auto params = createTestParams();
    unordered_map<NeuronId, Neuron> neurons;
    unordered_map<InnovationId, Link> links;

    // Create a network with two hidden layers
    NeuronId inputId = 1;
    NeuronId hidden1Id = 2;
    NeuronId hidden2Id = 3;
    NeuronId outputId = 4;

    neurons.emplace(inputId, Neuron(
        inputId,
        INPUT,
        Vector2{0.0f, 0.0f},
        1.0f,
        false
    ));

    neurons.emplace(hidden1Id, Neuron(
        hidden1Id,
        HIDDEN,
        Vector2{0.33f, 0.0f},
        1.0f,
        false
    ));

    neurons.emplace(hidden2Id, Neuron(
        hidden2Id,
        HIDDEN,
        Vector2{0.66f, 0.0f},
        1.0f,
        false
    ));

    neurons.emplace(outputId, Neuron(
        outputId,
        OUTPUT,
        Vector2{1.0f, 0.0f},
        1.0f,
        false
    ));

    // Create links
    InnovationId link1Id = 1;
    InnovationId link2Id = 2;
    InnovationId link3Id = 3;

    links.emplace(link1Id, Link(
        link1Id,
        inputId,
        hidden1Id,
        1.0f,
        false,
        false
    ));

    links.emplace(link2Id, Link(
        link2Id,
        hidden1Id,
        hidden2Id,
        1.0f,
        false,
        false
    ));

    links.emplace(link3Id, Link(
        link3Id,
        hidden2Id,
        outputId,
        1.0f,
        false,
        false
    ));

    NeuralNet network(params, neurons, links);

    // Test with input 1.0
    vector<double> inputs = {1.0};
    vector<double> outputs = network.update(inputs);

    // The output should be tanh(tanh(tanh(1.0)))
    double expected = tanh(tanh(tanh(1.0)));
    EXPECT_NEAR(outputs[0], expected, 1e-10);
}


