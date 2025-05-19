#pragma once

#include <unordered_map>
#include "neuron.hpp"

/// Unique identifier for a link innovation
typedef unsigned int InnovationId;

struct NeuronPair {
    NeuronId fromNeuronId;
    NeuronId toNeuronId;

    bool operator==(const NeuronPair& other) const {
        return fromNeuronId == other.fromNeuronId && toNeuronId == other.toNeuronId;
    }
};

struct NeuronPairHash {
    size_t operator()(const NeuronPair& NeuronPair) const;
};

struct SplitGroup {
    InnovationId link1InnovId;
    NeuronId splitNeuronId;
    InnovationId link2InnovId;
};

/// Innovations is responsible for tracking every new kind of link and neuron, and
/// assigning an innovation_id to new links or a neuron_id to new neurons.
/// Whether a link is a new innovation depends not on it's weight configuration, but
/// rather on the neurons it connects to. Eg. if a direct link between an input and
/// output neuron has never before been split in any other genome, this is a new
/// innovation, and so is the neuron that was created in the split.
class Innovations {
    private:
        /// The current id's for new neurons and links
        size_t innovationCount;
        size_t neuronCount;

        /// link keys consist of neuron_id--->neuron_id, their value is the innov_id of the link
        std::unordered_map<NeuronPair, InnovationId, NeuronPairHash> linksDb;

        /// neuron keys are the neuron_id of the neuron, the value is the type of the stored neuron
        std::unordered_map<NeuronId, NeuronType> neuronDb;

        /// split keys consist of neuron_id-x->neuron_id, their value is an array containing the
        /// neuron_id's and innovation_id of the new links and neurons
        std::unordered_map<NeuronPair, SplitGroup, NeuronPairHash> splitsDb;

        /// Stores a new link and returns it's innovation id.
        InnovationId storeLink(NeuronPair key);

    public:
        /// Creates a new Innovations instance
        Innovations();

        /// Stores a new neuron and returns it's id.
        NeuronId storeNeuron(NeuronType neuronType);

        /// Checks if a link between from neuron and to neuron has been split before,
        /// if not, new id's are created for the new links and neuron, and this split data
        /// gets returned. Else the id's of the already existing links and neurons are returned.
        SplitGroup checkNewSplit(NeuronPair key);

        /// Checks if a link between from neuron and to neuron has been created already, if so, return it's innovation id, else
        /// return the innovation id of the already existing link.
        InnovationId checkNewLink(NeuronPair key);
};
