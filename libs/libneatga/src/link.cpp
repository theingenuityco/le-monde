#include "link.hpp"

Link::Link(
    InnovationId innovationId,
    float weight,
    bool isFeedback,
    NeuronId fromNeuronId,
    NeuronId toNeuronId,
    bool isLooplink
) {
    this->innovationId = innovationId;
    this->weight = weight;
    this->isFeedback = isFeedback;
    this->fromNeuronId = fromNeuronId;
    this->toNeuronId = toNeuronId;
    this->isLooplink = isLooplink;
    this->isEnabled = true;
}

Link* Link::clone() {
    return new Link(
        innovationId,
        weight,
        isFeedback,
        fromNeuronId,
        toNeuronId,
        isLooplink
    );
}
