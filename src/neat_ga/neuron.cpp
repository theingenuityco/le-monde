#include <vector>
#include <utility>
#include "../lib/raylib.hpp"

using namespace std;
using namespace raylib;

/// Unique identifier for a neuron. It is an auto-incremented unsigned integer.
/// The neuron_id is determined by the Innovations singleton
typedef unsigned int NeuronId;

/// Stores the different types of neurons
enum NeuronType {
    INPUT,  // Input neurons receive external signals
    HIDDEN, // Hidden neurons process signals between input and output
    OUTPUT  // Output neurons produce the final network output
};

/// Neurons are created when an initial population of genomes are created, or when an existing
/// link between neurons is split. They contain information about their spatial position
/// in the network, whether they are connected to themselves via a link (is_loopback) and
/// how they change the curve of their activation function.
/// The class stores an array of input_connections that holds references to the other
/// neurons a neuron connects to, along with the associated weight, but the array is
/// only filled using the connect_input() method when a new network gets built
class Neuron {
    private:
        /// Unique identifier for a neuron
        NeuronId neuronId;
        /// Neuron type is determined by the NeuronType enum
        NeuronType neuronType;
        /// The spatial position is used for drawing the network, determining the depth of
        /// the network, and checking whether a link feeds backwards
        Vector2 position;
        /// The activation curve of the neuron
        float activationCurve;
        /// Set to true if this neuron has a link that connects back to itself
        bool isLoopback;
        /// Stores the input connections to this neuron, along with their weights
        vector<pair<NeuronId, float>> inputConnections;

    public:
        /// Generate a new neuron
        Neuron(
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

        /// Returns a deep copy of this Neuron
        Neuron* clone() {
            return new Neuron(
                this->neuronId, 
                this->neuronType, 
                this->position, 
                this->activationCurve, 
                this->isLoopback
            );
        }

        // void connectInputs(NeuronId neuronId, float weight) {
        //     bool hasNeuron = false;
        //     for (auto input : this->inputConnections) {
        //         if (input.first == neuronId) {
        //             hasNeuron = true;
        //             break;
        //         }
        //     }
        //     if (!hasNeuron) {
        //         this->inputConnections.push_back(make_pair(neuronId, weight));
        //     }
        // }
};
