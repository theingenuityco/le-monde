#pragma once

/// Unique identifier for a neuron. It is an auto-incremented unsigned integer.
/// The neuron_id is determined by the Innovations singleton
typedef unsigned int NeuronId;

/// Stores the different types of neurons
/// BIAS: Bias neurons are used to offset the activation function
/// INPUT: Input neurons receive external signals
/// HIDDEN: Hidden neurons process signals between input and output
/// OUTPUT: Output neurons produce the final network output
enum NeuronType {
    BIAS,
    INPUT,
    HIDDEN,
    OUTPUT
};

/// Neurons are created when an initial population of genomes are created, or when an existing
/// link between neurons is split. They contain information about their spatial position
/// in the network, whether they are connected to themselves via a link (is_loopback) and
/// how they change the curve of their activation function.
/// The class stores an array of input_connections that holds references to the other
/// neurons a neuron connects to, along with the associated weight, but the array is
/// only filled using the connect_input() method when a new network gets built
class Neuron {
    public:
        /// Unique identifier for a neuron
        NeuronId neuronId;
        /// Neuron type is determined by the NeuronType enum
        NeuronType neuronType;
        /// The spatial position is used for drawing the network, determining the depth of
        /// the network, and checking whether a link feeds backwards
        /// Position x of the neuron in the network visualization
        double positionX;
        /// The spatial position is used for drawing the network, determining the depth of
        /// the network, and checking whether a link feeds backwards
        /// Position y of the neuron in the network visualization
        double positionY;
        /// The activation curve of the neuron
        double activationCurve;
        /// Set to true if this neuron has a link that connects back to itself
        bool isLoopback;

        /// Default constructor required for unordered_map
        Neuron() : neuronId(0), neuronType(INPUT), positionX(0.0), positionY(0.0), 
                   activationCurve(1.0), isLoopback(false) {}

        /// Generate a new neuron
        /// @param neuronId The unique identifier for this neuron
        /// @param neuronType The type of neuron (INPUT, HIDDEN, or OUTPUT)
        /// @param positionX Position x of the neuron in the network visualization
        /// @param positionY Position y of the neuron in the network visualization
        /// @param activationCurve The activation function curve value
        /// @param isLoopback Whether this neuron has a self-connection
        Neuron(
            NeuronId neuronId, 
            NeuronType neuronType, 
            double positionX, 
            double positionY, 
            double activationCurve, 
            bool isLoopback
        );

        /// Returns a deep copy of this Neuron
        /// @return A new Neuron instance with identical values
        Neuron* clone();
};
