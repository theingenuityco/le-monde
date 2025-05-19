#pragma once

#include "neuron.hpp"
#include "../lib/raylib.hpp"

/// Unique identifier for a link innovation
typedef unsigned int InnovationId;

/// Neurons are connected via Links. The Link however doesn't get used in the final
/// NeuralNet Object, it merely holds the information that is required by the genome
/// class to perform new mutations and finally build a new neural network.
class Link {
    public:
        /// The innovation id of the link
        InnovationId innovationId;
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
        Link(
            InnovationId innovationId,
            float weight,
            bool isFeedback,
            NeuronId fromNeuronId,
            NeuronId toNeuronId,
            bool isLooplink
        );

        /// Returns a deep copy of this Link
        Link* clone();
};
