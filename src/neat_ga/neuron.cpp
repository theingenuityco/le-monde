#include "neuron.hpp"

using namespace std;
using namespace raylib;

Neuron::Neuron(
    NeuronId neuronId, 
    NeuronType neuronType, 
    Vector2 position, 
    float activationCurve, 
    bool isLoopback
) {
    this->neuronId = neuronId;
    this->neuronType = neuronType;
    this->position = position;
    this->activationCurve = activationCurve;
    this->isLoopback = isLoopback;
}

Neuron* Neuron::clone() {
    return new Neuron(
        this->neuronId, 
        this->neuronType, 
        this->position, 
        this->activationCurve, 
        this->isLoopback
    );
}
