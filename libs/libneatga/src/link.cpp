#include "link.hpp"

Link::Link(
    InnovationId& innovationId,
    NeuronId fromNeuronId,
    NeuronId toNeuronId,
    float weight,
    bool isFeedback,
    bool isLooplink 
) : innovationId(innovationId),
    weight(weight),
    isFeedback(isFeedback),
    fromNeuronId(fromNeuronId),
    toNeuronId(toNeuronId),
    isLooplink(isLooplink),
    isEnabled(true) {}

Link* Link::clone() {
    return new Link(
        innovationId,
        fromNeuronId,
        toNeuronId,
        weight,
        isFeedback,
        isLooplink
    );
}
