#include "link.hpp"

Link::Link(
    InnovationId& innovationId,
    float weight,
    bool isFeedback,
    NeuronId fromNeuronId,
    NeuronId toNeuronId,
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
        weight,
        isFeedback,
        fromNeuronId,
        toNeuronId,
        isLooplink
    );
}
