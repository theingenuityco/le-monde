#include "neural_net.hpp"
#include <algorithm>
#include <stdexcept>
#include <limits>

using namespace std;

ActivationFunc ActivationFunc::shiftCurve(double shift) const {
    return ActivationFunc(type, curve + shift);
}

double ActivationFunc::activate(double weightedSum) const {
    switch (type) {
        case ActivationFuncType::ScaledSigmoid:
            return (2.0 / (1.0 + std::exp(-weightedSum * curve))) - 1.0;
        case ActivationFuncType::Tanh:
            return std::tanh(weightedSum * curve);
        case ActivationFuncType::Sigmoid:
            return 1.0 / (1.0 + std::exp(-weightedSum * curve));
        case ActivationFuncType::Gaussian:
            return std::exp(-(weightedSum * weightedSum) / (2.0 * curve * curve));
        default:
            throw std::runtime_error("Unknown activation function type");
    }
}

NeuralNet::NeuralNet(NeuralNetParams& pNeuralNetParams,
                     const unordered_map<NeuronId, Neuron>& neurons,
                     const unordered_map<InnovationId, Link>& links)
    : pNeuralNetParams(pNeuralNetParams) {
    
    // First create all nodes
    for (const auto& [neuronId, neuron] : neurons) {
        ActivationFunc activationFunc(ActivationFuncType::Tanh, neuron.activationCurve);
        Node node(neuronId, neuron.positionX, neuron.positionY, activationFunc);
        
        switch (neuron.neuronType) {
            case INPUT:
                inputIds.push_back(neuronId);
                break;
            case BIAS:
                node.output = 1.0; // Set bias neuron output to 1.0
                inputIds.push_back(neuronId);
                break;
            case HIDDEN:
                hiddenIds.push_back(neuronId);
                break;
            case OUTPUT:
                outputIds.push_back(neuronId);
                break;
        }
        nodes.emplace(neuronId, std::move(node));
    }

    // Initialize links
    for (const auto& [_, link] : links) {
        if (link.isEnabled) {
            auto it = nodes.find(link.toNeuronId);
            if (it != nodes.end()) {
                it->second.inputConnections.emplace_back(link.fromNeuronId, link.weight);
            }
        }
    }

    // Sort hidden nodes by position (x first, then y)
    sort(hiddenIds.begin(), hiddenIds.end(),
        [this](NodeId a, NodeId b) {
            const auto& nodeA = nodes.find(a)->second;
            const auto& nodeB = nodes.find(b)->second;
            if (nodeA.positionX != nodeB.positionX) {
                return nodeA.positionX < nodeB.positionX;
            }
            return nodeA.positionY < nodeB.positionY;
        });

    // Calculate depth: number of unique x positions in hidden neurons only
    depth = 0;
    double lastX = -numeric_limits<double>::infinity();

    // Only count hidden layers
    for (NodeId id : hiddenIds) {
        double x = nodes.find(id)->second.positionX;
        if (x > lastX) {
            depth++;
            lastX = x;
        }
    }
    // depth = input layer + hidden layers
    depth++;

    // In active mode, flush once. In snapshot mode, flush enough times to propagate through all layers
    flushCount = pNeuralNetParams.isRunTypeActive ? 1 : depth + 1;
}

vector<double> NeuralNet::update(const vector<double>& inputValues) {
    // Validate input size
    if (inputValues.size() != inputIds.size()) {
        throw runtime_error("Number of inputs does not match number of input neurons");
    }

    // Update input nodes
    for (size_t i = 0; i < inputIds.size(); ++i) {
        NodeId nodeId = inputIds[i];
        auto it = nodes.find(nodeId);
        if (it != nodes.end()) {
            Node& node = it->second;
            if (pNeuralNetParams.shouldActivateInputs) {
                node.output = node.activationFunc.activate(inputValues[i]);
            } else {
                node.output = inputValues[i];
            }
        }
    }

    // Process hidden and output nodes
    for (size_t flush = 0; flush < flushCount; ++flush) {
        // Store current outputs for snapshot mode
        unordered_map<NodeId, double> currentOutputs;
        if (!pNeuralNetParams.isRunTypeActive) {
            // Store input node outputs
            for (NodeId nodeId : inputIds) {
                auto it = nodes.find(nodeId);
                if (it != nodes.end()) {
                    currentOutputs[nodeId] = it->second.output;
                }
            }
            // Store hidden and output node outputs
            for (NodeId nodeId : hiddenIds) {
                auto it = nodes.find(nodeId);
                if (it != nodes.end()) {
                    currentOutputs[nodeId] = it->second.output;
                }
            }
            for (NodeId nodeId : outputIds) {
                auto it = nodes.find(nodeId);
                if (it != nodes.end()) {
                    currentOutputs[nodeId] = it->second.output;
                }
            }
        }

        // Process hidden nodes in order
        for (NodeId nodeId : hiddenIds) {
            auto it = nodes.find(nodeId);
            if (it != nodes.end()) {
                const Node& node = it->second;
                double weightedSum = 0.0;
                for (const auto& [fromId, weight] : node.inputConnections) {
                    if (pNeuralNetParams.isRunTypeActive) {
                        auto fromIt = nodes.find(fromId);
                        if (fromIt != nodes.end()) {
                            weightedSum += fromIt->second.output * weight;
                        }
                    } else {
                        weightedSum += currentOutputs[fromId] * weight;
                    }
                }
                it->second.output = node.activationFunc.activate(weightedSum);
            }
        }

        // Process output nodes
        for (NodeId nodeId : outputIds) {
            auto it = nodes.find(nodeId);
            if (it != nodes.end()) {
                const Node& node = it->second;
                double weightedSum = 0.0;
                for (const auto& [fromId, weight] : node.inputConnections) {
                    if (pNeuralNetParams.isRunTypeActive) {
                        auto fromIt = nodes.find(fromId);
                        if (fromIt != nodes.end()) {
                            weightedSum += fromIt->second.output * weight;
                        }
                    } else {
                        weightedSum += currentOutputs[fromId] * weight;
                    }
                }
                it->second.output = node.activationFunc.activate(weightedSum);
            }
        }
    }

    // Collect output values
    vector<double> outputValues;
    outputValues.reserve(outputIds.size());
    for (NodeId outputId : outputIds) {
        auto it = nodes.find(outputId);
        if (it != nodes.end()) {
            outputValues.push_back(it->second.output);
        }
    }

    return outputValues;
}
