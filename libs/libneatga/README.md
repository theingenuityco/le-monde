# libneatga

A C++ library that implements the NEAT (NeuroEvolution of Augmenting Topologies) algorithm for evolving neural networks. It provides basic functionality for creating and evolving neural networks through genetic algorithms.

NEAT was introduced by Kenneth O. Stanley and Risto Miikkulainen in their 2002 paper "Evolving Neural Networks through Augmenting Topologies" [1]. The algorithm is known for its ability to evolve both the structure and weights of neural networks, starting from simple topologies and gradually adding complexity as needed.

This implementation follows the core principles of NEAT while keeping the implementation simple and maintainable.

[1] Stanley, K. O., & Miikkulainen, R. (2002). Evolving Neural Networks through Augmenting Topologies. Evolutionary Computation, 10(2), 99-127.

## Features

- **Neural Network Evolution**
  - Dynamic topology evolution starting from minimal structure
  - Support for recurrent connections
  - Configurable activation functions
  - Bias neuron integration

- **Species Management**
  - Compatibility-based speciation using historical markings
  - Configurable compatibility threshold
  - Species fitness sharing
  - Stagnation detection and handling

- **Genetic Operations**
  - Weight mutations with Gaussian distribution
  - Structural mutations (add node, add connection)
  - Crossover with historical tracking
  - Innovation number preservation

- **Network Architecture**
  - Input, output, and hidden neuron support
  - Connection weight optimization
  - Disabled gene tracking
  - Topology visualization support

- **Performance Features**
  - Memory-efficient genome representation
  - Fast compatibility calculations
  - Thread-safe operations
  - C++20 standard compliance

## Installation

### Dependencies

- CMake (version 3.15 or higher)
- C++20 compatible compiler
- raylib (for visualization)
- Google Test (for testing)

### Building

From the root directory of the project:
```bash
cmake --build 
```

### Testing

From the root directory of the project:
```bash
cd build
ctest . 
``` 

### Integration

To use libneatga in your project:

1. Add as a subdirectory in your CMake project:
```cmake
add_subdirectory(path/to/libneatga)
```

2. Link against the library:
```cmake
target_link_libraries(your_target PRIVATE NeatGa)
```

## Usage & Examples

### Basic Usage
This example demonstrates how to create and evolve a simple neural network that learns to solve a basic problem:

```cpp
#include "genetic_algo.hpp"

// Create a genetic algorithm with 2 inputs and 1 output
GeneticAlgorithm ga(2, 1);

// Create a new genome
Genome* genome = ga.acquireGenome();

// Use the genome's neural network
// ... your evaluation code ...

// Update fitness and release the genome
genome->fitness = calculatedFitness;
ga.releaseGenome(genome);
```


## Architecture

### System Overview

The library implements a genetic algorithm for evolving neural networks, following the NEAT algorithm. The system is organized into several key components that work together to evolve neural network topologies and weights.

### Component Relationships

1. **GeneticAlgorithm**
   The central coordinator that orchestrates the entire evolution process. It maintains the population of genomes, manages species, and controls the evolution cycle. The GeneticAlgorithm delegates specific tasks to other components while maintaining the overall state of the evolution process.

2. **Genome**
   Represents a single neural network's genetic encoding. Genomes are the fundamental units of evolution, containing both the structure (neurons and connections) and the weights of the neural network. They interact with the InnovationTracker to maintain historical markings and with Species for reproduction.

3. **Species**
   Acts as a container for similar genomes, implementing the speciation mechanism of NEAT. Species receive genomes from the GeneticAlgorithm, manage their reproduction, and implement fitness sharing. They work closely with the Genome class to determine compatibility and handle reproduction.

4. **InnovationTracker**
   Maintains the historical record of network modifications across generations. It's used by both Genome and Species to ensure consistent innovation numbering and proper crossover operations. The tracker is a shared resource that helps maintain the historical markings system.

### Program Flow

1. **Initialization Phase**
   ```
   GeneticAlgorithm
   ├── Creates initial population of Genomes
   ├── Initializes InnovationTracker
   └── Forms initial Species
   ```

2. **Evolution Cycle**
   ```
   GeneticAlgorithm
   ├── Evaluation Phase
   │   ├── Tests each Genome
   │   └── Updates Species statistics
   │
   ├── Selection Phase
   │   ├── Identifies promising Species
   │   └── Prepares for reproduction
   │
   ├── Reproduction Phase
   │   ├── Species create new Genomes
   │   ├── InnovationTracker records changes
   │   └── New Genomes are assigned to Species
   │
   └── Speciation Phase
       ├── Recalculates Species boundaries
       └── Reorganizes Genomes into Species
   ```

3. **Termination**
   The evolution process continues until either:
   - A solution is found
   - Maximum generations are reached
   - Population stagnates

### Implementation Details

1. **Neural Network Structure**
   - Input layer with bias neuron
   - Hidden layers (dynamically created)
   - Output layer
   - Recurrent connections support

2. **Genetic Operations**
   - Weight mutations (Gaussian distribution)
   - Node addition mutations
   - Connection mutations
   - Crossover with historical tracking

3. **Species Management**
   - Compatibility calculation
   - Fitness sharing implementation
   - Stagnation detection
   - Species culling

4. **Performance Optimizations**
   - Efficient genome representation
   - Fast compatibility calculations
   - Memory-efficient innovation tracking
   - Thread-safe operations

## Contributing (WIP)

Contribution guidelines are under development. This section will be updated with:
- Basic code style guidelines
- Testing requirements
- Development workflow

## License

MIT License

Copyright (c) 2024 libneatga, Rudraprasad Das

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
