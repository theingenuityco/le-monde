#pragma once

#include <vector>
#include <unordered_map>
#include <memory>
#include <cmath>
#include <algorithm>
#include <stdexcept>
#include "neuron.hpp"
#include "link.hpp"

/// Activation functions available for neural network nodes
enum class ActivationFuncType {
    Tanh,           /// Hyperbolic tangent function, outputs range -1 to 1
    Sigmoid,        /// Sigmoid function, outputs range 0 to 1
    Gaussian,       /// Gaussian function, outputs range 0 to 1
    ScaledSigmoid   /// Scaled sigmoid function with adjustable curve
};

/// Represents an activation function with its type and curve parameter
struct ActivationFunc {
    /// Type of activation function to use
    ActivationFuncType type;
    /// Curve parameter that modifies the function's shape
    double curve;

    /// Default curve value for tanh activation
    static constexpr double DEFAULT_TANH_CURVE = 2.0;
    /// Default curve value for sigmoid activation
    static constexpr double DEFAULT_SIGMOID_CURVE = 1.0;
    /// Default curve value for gaussian activation
    static constexpr double DEFAULT_GAUSSIAN_CURVE = 1.0;
    /// Default curve value for scaled sigmoid activation
    static constexpr double DEFAULT_SCALED_SIGMOID_CURVE = 2.0;

    /// Creates a new activation function
    /// @param type The type of activation function
    /// @param curve The curve parameter value
    ActivationFunc(ActivationFuncType type, double curve) : type(type), curve(curve) {}

    /// Creates a new activation function with a shifted curve
    /// @param shift Amount to shift the curve by
    /// @return New activation function with modified curve
    ActivationFunc shiftCurve(double shift) const;

    /// Applies the activation function to a weighted sum
    /// @param weightedSum The input value to activate
    /// @return The activated output value
    double activate(double weightedSum) const;
};

/// Unique identifier for a node in the neural network
using NodeId = size_t;

/// Represents a single node in the neural network
struct Node {
    /// Unique identifier for this node
    NodeId nodeId;
    /// Position x of the node in the network visualization
    double positionX;
    /// Position y of the node in the network visualization
    double positionY;
    /// Current output value of the node
    double output;
    /// List of input connections with their weights
    std::vector<std::pair<NodeId, double>> inputConnections;
    /// Activation function used by this node
    ActivationFunc activationFunc;

    /// Creates a new node
    /// @param nodeId Unique identifier for the node
    /// @param positionX Position x in the network visualization
    /// @param positionY Position y in the network visualization
    /// @param func Activation function to use
    Node(NodeId nodeId, double_t positionX, double_t positionY, const ActivationFunc& func)
        : nodeId(nodeId), positionX(positionX), positionY(positionY), output(0.0), activationFunc(func) {}
};

/// Parameters for configuring neural network behavior
class NeuralNetParams {
public:
    /// Whether the network uses active run type (true) or snapshot run type (false)
    bool isRunTypeActive;
    /// Whether input nodes should apply activation function to their inputs
    bool shouldActivateInputs;
};

/// A neural network that processes inputs through a series of connected nodes
class NeuralNet {
public:
    /// Network configuration parameters
    NeuralNetParams& pNeuralNetParams;
    /// Number of hidden layers in the network
    size_t depth;
    /// Number of times to flush the network (1 for active, depth for snapshot)
    size_t flushCount;
    /// Map of all nodes in the network
    std::unordered_map<NodeId, Node> nodes;
    /// List of input node IDs
    std::vector<NodeId> inputIds;
    /// List of hidden node IDs
    std::vector<NodeId> hiddenIds;
    /// List of output node IDs
    std::vector<NodeId> outputIds;
    
    /// Creates a new neural network
    /// @param pNeuralNetParams Network configuration parameters
    /// @param neurons Map of neuron IDs to neuron objects
    /// @param links Map of innovation IDs to link objects
    NeuralNet(NeuralNetParams& pNeuralNetParams,
             const std::unordered_map<NeuronId, Neuron>& neurons,
             const std::unordered_map<InnovationId, Link>& links);

    /// Processes input values through the network and returns the output values
    /// @param input_values Vector of input values to process
    /// @return Vector of output values from the network
    std::vector<double> update(const std::vector<double>& input_values);

};
