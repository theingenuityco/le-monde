#pragma once

#include "innovations.hpp"
#include "neuron.hpp"

/// Neurons are connected via Links. The Link however doesn't get used in the final
/// NeuralNet Object, it merely holds the information that is required by the genome
/// class to perform new mutations and finally build a new neural network.
class Link {
    public:
        /// The innovation id of the link
        InnovationId& innovationId;
        /// The weight of the link
        float weight;
        /// The id of the neuron the link connects from
        NeuronId fromNeuronId;
        /// The id of the neuron the link connects to
        NeuronId toNeuronId;
        /// Whether it connects to the same neuron
        bool isLooplink;
        /// Whether it connects to a neuron whose pos.x is lesser than the from neuron
        bool isFeedback;
        /// Whether the link is enabled
        bool isEnabled;

        /// Create a new Link
        /// @param innovationId The unique identifier for this link innovation
        /// @param weight The weight of the connection
        /// @param isFeedback Whether this is a feedback connection
        /// @param fromNeuronId The source neuron's ID
        /// @param toNeuronId The target neuron's ID
        /// @param isLooplink Whether this is a self-connection
        Link(
            InnovationId& innovationId,
            float weight,
            bool isFeedback,
            NeuronId fromNeuronId,
            NeuronId toNeuronId,
            bool isLooplink
        );

        /// Returns a deep copy of this Link
        /// @return A new Link instance with identical values
        Link* clone();
};
