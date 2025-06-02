#include "neuron.hpp"

Neuron::Neuron(
    NeuronId neuronId, 
    NeuronType neuronType, 
    double positionX, 
    double positionY, 
    double activationCurve, 
    bool isLoopback
) : neuronId(neuronId),
    neuronType(neuronType),
    positionX(positionX),
    positionY(positionY),
    activationCurve(activationCurve),
    isLoopback(isLoopback)
{
}

Neuron* Neuron::clone() {
    return new Neuron(
        neuronId, 
        neuronType, 
        positionX, 
        positionY, 
        activationCurve, 
        isLoopback
    );
}
