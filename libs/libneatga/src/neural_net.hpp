#pragma once

#include <vector>
#include <unordered_map>
#include <memory>
#include <cmath>
#include <algorithm>
#include <stdexcept>
#include "raylib.hpp"
#include "neuron.hpp"
#include "link.hpp"

// Activation functions for neural network nodes
enum class ActivationFuncType {
    Tanh,
    Sigmoid,
    Gaussian,
    ScaledSigmoid
};

struct ActivationFunc {
    ActivationFuncType type;
    double curve;

    static constexpr double DEFAULT_TANH_CURVE = 2.0;
    static constexpr double DEFAULT_SIGMOID_CURVE = 1.0;
    static constexpr double DEFAULT_GAUSSIAN_CURVE = 1.0;
    static constexpr double DEFAULT_SCALED_SIGMOID_CURVE = 2.0;

    ActivationFunc(ActivationFuncType type, double curve) : type(type), curve(curve) {}

    ActivationFunc shiftCurve(double shift) const;
    double activate(double weightedSum) const;
};

// Unique identifier for a node in the neural network
using NodeId = size_t;

// Represents a single node in the neural network
struct Node {
    NodeId nodeId;
    raylib::Vector2 position;
    double output;
    std::vector<std::pair<NodeId, double>> inputConnections; // (nodeId, weight)
    ActivationFunc activationFunc;

    Node(NodeId nodeId, const raylib::Vector2& position, const ActivationFunc& func)
        : nodeId(nodeId), position(position), output(0.0), activationFunc(func) {}
};

class NeuralNetParams {
    public:
        bool isRunTypeActive;
        bool shouldActivateInputs;
};

// A neural network that processes inputs through a series of connected nodes
class NeuralNet {
public:
    NeuralNet(NeuralNetParams& pNeuralNetParams,
             const std::unordered_map<NeuronId, Neuron>& neurons,
             const std::unordered_map<InnovationId, Link>& links);

    // Processes input values through the network and returns the output values
    std::vector<double> update(const std::vector<double>& input_values);

    NeuralNetParams& pNeuralNetParams;
    size_t depth;
    size_t flushCount;
    std::unordered_map<NodeId, Node> nodes;
    std::vector<NodeId> inputIds;
    std::vector<NodeId> hiddenIds;
    std::vector<NodeId> outputIds;
};
