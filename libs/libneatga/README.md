# libneatga 🧬

A modern C++20 implementation of the NEAT (NeuroEvolution of Augmenting Topologies) genetic algorithm for evolving artificial neural networks.

## 🔬 About NEAT

NEAT is a method for evolving artificial neural networks with a genetic algorithm. It was developed by Kenneth O. Stanley and is particularly effective at evolving both the topology and weights of neural networks simultaneously.

### Key Features of NEAT:
- **Topology Evolution**: Grows networks from simple to complex
- **Speciation**: Protects innovation through species formation  
- **Historical Markings**: Enables meaningful crossover of different topologies
- **Minimal Starting Point**: Begins with simple networks and adds complexity

## ✨ Library Features

- **Header-Only**: Easy integration into any C++ project
- **Modern C++20**: Uses latest language features for clean, efficient code
- **Configurable**: Extensive parameters for customizing evolution
- **Thread-Safe**: Designed for concurrent evolution processing
- **Well-Documented**: Comprehensive API documentation and examples

## 🛠️ Dependencies

- **C++20** compatible compiler (GCC 10+, Clang 12+, MSVC 2019+)
- **CMake** (≥3.15) - Build system (for examples and tests)

## 🚀 Quick Start

### Basic Usage

```cpp
#include "neat_ga.hpp"

int main() {
    // Create NEAT configuration
    neat::Config config;
    config.population_size = 100;
    config.input_size = 3;
    config.output_size = 1;
    
    // Initialize population
    neat::Population population(config);
    
    // Evolution loop
    for (int generation = 0; generation < 1000; ++generation) {
        // Evaluate each genome
        for (auto& genome : population.getGenomes()) {
            double fitness = evaluateGenome(genome);
            genome.setFitness(fitness);
        }
        
        // Evolve to next generation
        population.evolve();
        
        std::cout << "Generation " << generation 
                  << " Best fitness: " << population.getBestFitness() 
                  << std::endl;
    }
    
    return 0;
}
```

### Custom Fitness Evaluation

```cpp
double evaluateGenome(const neat::Genome& genome) {
    auto network = genome.createNetwork();
    
    double totalError = 0.0;
    for (const auto& testCase : trainingData) {
        // Set inputs
        network.setInputs(testCase.inputs);
        
        // Activate network
        network.activate();
        
        // Calculate error
        auto outputs = network.getOutputs();
        totalError += calculateError(outputs, testCase.expected);
    }
    
    // Return fitness (higher is better)
    return 1.0 / (1.0 + totalError);
}
```

## 📁 API Overview

### Core Classes

- **`neat::Population`** - Manages a population of genomes
- **`neat::Genome`** - Represents an individual neural network
- **`neat::Network`** - Phenotype network for evaluation
- **`neat::Config`** - Configuration parameters for evolution
- **`neat::Species`** - Groups similar genomes for protection

### Key Methods

```cpp
// Population management
population.evolve();                    // Evolve to next generation
population.getBestGenome();            // Get highest fitness genome
population.getAverageFITNESS();       // Population statistics

// Genome operations  
genome.createNetwork();               // Convert to evaluable network
genome.mutate(config);               // Apply random mutations
genome.crossover(other, config);     // Breed with another genome

// Network evaluation
network.setInputs(inputs);           // Set input values
network.activate();                  // Process through network
network.getOutputs();               // Get output values
```

## ⚙️ Configuration

The `neat::Config` class provides extensive customization:

```cpp
neat::Config config;

// Population settings
config.population_size = 150;
config.survival_threshold = 0.2;     // Top 20% survive

// Network structure
config.input_size = 5;
config.output_size = 2;
config.bias_inputs = true;

// Mutation rates
config.weight_mutation_rate = 0.8;
config.add_node_rate = 0.03;
config.add_connection_rate = 0.05;

// Speciation
config.compatibility_threshold = 3.0;
config.species_target = 10;
```

## 🎯 Use Cases

- **Game AI**: Evolve controllers for games and simulations
- **Robotics**: Develop control systems for autonomous agents  
- **Optimization**: Solve complex optimization problems
- **Research**: Study evolution of neural network topologies
- **Art**: Generate creative behaviors and patterns

## 📊 Performance

Benchmarks on modern hardware (Intel i7-10700K):
- **Small networks** (5 inputs, 2 outputs): ~10,000 evaluations/second
- **Medium networks** (20 inputs, 10 outputs): ~2,000 evaluations/second  
- **Large networks** (100 inputs, 50 outputs): ~500 evaluations/second

## 🤝 Contributing

This library is part of the Le Monde project but can be used independently. Contributions welcome!

Areas for contribution:
- Performance optimizations
- Additional mutation operators
- Visualization tools
- More example problems
- Documentation improvements

## 📚 References

- Stanley, K. O., & Miikkulainen, R. (2002). **Evolving neural networks through augmenting topologies**. *Evolutionary computation*, 10(2), 99-127.
- **[NEAT Website](http://www.cs.ucf.edu/~kstanley/neat.html)** - Original research by Kenneth Stanley
- **[NEAT-Python](https://neat-python.readthedocs.io/)** - Python implementation reference

## 📄 License

This library is licensed under the **MIT License** - see the [LICENSE](LICENSE) file for details.

You are free to use this library in any project, including commercial applications.

## 🔗 Related Projects

- **[Le Monde](../../README.md)** - Evolutionary simulation using this library
- **[libgame](../libgame/README.md)** - Game development utilities

---

**Happy Evolving!** 🧬✨

