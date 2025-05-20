#include "genome.hpp"
#include <random>
#include <algorithm>

// GenomeBuilder implementation
GenomeBuilder::GenomeBuilder(const GenomeParams* params) 
    : params(params), genomeId(0), generation(0), isActive(false), fitness(0.0f) {}

GenomeBuilder& GenomeBuilder::setGenomeId(GenomeId id) {
    genomeId = id;
    return *this;
}

GenomeBuilder& GenomeBuilder::setGeneration(size_t gen) {
    generation = gen;
    return *this;
}

GenomeBuilder& GenomeBuilder::addNeuron(const Neuron& neuron) {
    neurons[neuron.getId()] = neuron;
    return *this;
}

GenomeBuilder& GenomeBuilder::addLink(const Link& link) {
    links[link.innovationId] = link;
    return *this;
}

GenomeBuilder& GenomeBuilder::mutate(const MutationRate* mutationRate, Innovations* innovations) {
    if (params->probAddLink.shouldMutate(mutationRate)) {
        createNewLink(innovations);
    }
    return *this;
}

Genome GenomeBuilder::build() {
    return Genome(params, genomeId, neurons, links, generation);
}

void GenomeBuilder::createNewLink(Innovations* innovations) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(0.0f, 1.0f);

    // Get all possible neuron pairs that could form a valid connection
    std::vector<std::pair<const Neuron*, const Neuron*>> validConnections;
    for (const auto& from : neurons) {
        for (const auto& to : neurons) {
            // Basic connection validity checks
            if (from.first != to.first && // No self-connections
                to.second.getType() != INPUT && // No connections to input neurons
                to.second.getType() != BIAS && // No connections to bias neurons
                !(params->noFeedback && (from.second.getPosition().x > to.second.getPosition().x)) && // Check feedback prevention
                !(from.second.getPosition().x == 0.0f && to.second.getPosition().x == 0.0f) && // No connections between input layer neurons
                !(from.second.getPosition().x == 1.0f && to.second.getPosition().x == 1.0f)) { // No connections between output layer neurons
                
                // Check if this connection already exists
                NeuronPair pair{from.first, to.first};
                InnovationId innovId = innovations->checkNewLink(pair);
                if (links.find(innovId) == links.end()) {
                    validConnections.push_back({&from.second, &to.second});
                }
            }
        }
    }

    // Choose a random valid connection if any exist
    if (!validConnections.empty()) {
        std::uniform_int_distribution<size_t> indexDist(0, validConnections.size() - 1);
        const auto& [from, to] = validConnections[indexDist(gen)];
        
        NeuronPair pair{from->getId(), to->getId()};
        InnovationId innovId = innovations->checkNewLink(pair);
        
        std::normal_distribution<float> weightDist(0.0f, params->wRange);
        Link link(
            innovId,
            weightDist(gen),
            from->getPosition().x > to->getPosition().x,
            from->getId(),
            to->getId(),
            false
        );
        links[innovId] = link;
    }
}

void GenomeBuilder::createLoopLink(Innovations* innovations) {
    std::random_device rd;
    std::mt19937 gen(rd());
    
    // Get all valid neurons that can have loop links
    std::vector<const Neuron*> validNeurons;
    for (const auto& [id, neuron] : neurons) {
        if (neuron.getType() != INPUT && 
            neuron.getType() != BIAS && 
            !neuron.isLoopback()) {
            validNeurons.push_back(&neuron);
        }
    }

    // Choose a random valid neuron if any exist
    if (!validNeurons.empty()) {
        std::uniform_int_distribution<size_t> indexDist(0, validNeurons.size() - 1);
        const Neuron* neuron = validNeurons[indexDist(gen)];
        
        NeuronPair pair{neuron->getId(), neuron->getId()};
        InnovationId innovId = innovations->checkNewLink(pair);
        
        Link loopLink(
            innovId,
            0.0f,
            false,
            neuron->getId(),
            neuron->getId(),
            true
        );
        links[innovId] = loopLink;
    }
}

void GenomeBuilder::createDirectLink(Innovations* innovations) {
    std::random_device rd;
    std::mt19937 gen(rd());
    
    // Get all input/bias and output neurons
    std::vector<const Neuron*> inputNeurons;
    std::vector<const Neuron*> outputNeurons;
    
    for (const auto& [id, neuron] : neurons) {
        if (neuron.getType() == INPUT || neuron.getType() == BIAS) {
            inputNeurons.push_back(&neuron);
        } else if (neuron.getType() == OUTPUT) {
            outputNeurons.push_back(&neuron);
        }
    }

    // Find all possible valid connections
    std::vector<std::pair<const Neuron*, const Neuron*>> validConnections;
    for (const auto* input : inputNeurons) {
        for (const auto* output : outputNeurons) {
            NeuronPair pair{input->getId(), output->getId()};
            InnovationId innovId = innovations->checkNewLink(pair);
            if (links.find(innovId) == links.end()) {
                validConnections.push_back({input, output});
            }
        }
    }

    // Choose a random valid connection if any exist
    if (!validConnections.empty()) {
        std::uniform_int_distribution<size_t> indexDist(0, validConnections.size() - 1);
        const auto& [input, output] = validConnections[indexDist(gen)];
        
        NeuronPair pair{input->getId(), output->getId()};
        InnovationId innovId = innovations->checkNewLink(pair);
        
        std::normal_distribution<float> weightDist(0.0f, params->wRange);
        Link link(
            innovId,
            weightDist(gen),
            false,
            input->getId(),
            output->getId(),
            false
        );
        links[innovId] = link;
    }
}

void GenomeBuilder::disableLink() {
    std::random_device rd;
    std::mt19937 gen(rd());
    
    // Find all enabled links
    std::vector<InnovationId> enabledLinks;
    for (const auto& [id, link] : links) {
        if (link.isEnabled) {
            enabledLinks.push_back(id);
        }
    }
    
    // Choose a random enabled link if any exist
    if (!enabledLinks.empty()) {
        std::uniform_int_distribution<size_t> indexDist(0, enabledLinks.size() - 1);
        links[enabledLinks[indexDist(gen)]].isEnabled = false;
    }
}

void GenomeBuilder::createNewNeuron(Innovations* innovations) {
    std::random_device rd;
    std::mt19937 gen(rd());
    
    // First, find a suitable link ID
    InnovationId linkId = 0;
    for (size_t i = 0; i < params->numTriesFindLink; ++i) {
        std::uniform_int_distribution<size_t> indexDist(0, links.size() - 1);
        auto it = links.begin();
        std::advance(it, indexDist(gen));
        const Link& link = it->second;
        
        // Get the neurons this link connects
        auto fromIt = neurons.find(link.fromNeuronId);
        auto toIt = neurons.find(link.toNeuronId);
        if (fromIt == neurons.end() || toIt == neurons.end()) continue;
        
        const Neuron& from = fromIt->second;
        const Neuron& to = toIt->second;
        
        // Check if this link is suitable for splitting
        if (!link.isEnabled || link.isLooplink || from.getType() == BIAS) continue;
        
        // Check for chaining prevention if needed
        if (params->preventChaining) {
            size_t hiddenCount = neurons.size() - params->numInputs - params->numOutputs - 1;
            if (hiddenCount < params->chainThreshold) {
                if (std::fmod(from.getPosition().x, 1.0f) + std::fmod(to.getPosition().x, 1.0f) != 0.0f) {
                    continue;
                }
            }
        }
        
        linkId = link.innovationId;
        break;
    }
    
    // If we found a suitable link, perform the split
    if (linkId != 0) {
        auto linkIt = links.find(linkId);
        if (linkIt != links.end()) {
            Link& link = linkIt->second;
            const Neuron& from = neurons[link.fromNeuronId];
            const Neuron& to = neurons[link.toNeuronId];
            
            // Disable the original link
            link.isEnabled = false;
            
            // Get innovation IDs for the new neuron and links
            NeuronPair pair{from.getId(), to.getId()};
            auto [link1InnovId, splitNeuronId, link2InnovId] = innovations->checkNewSplit(pair);
            
            // Create the new neuron at the midpoint
            Vector2 midPoint = {
                (from.getPosition().x + to.getPosition().x) / 2.0f,
                (from.getPosition().y + to.getPosition().y) / 2.0f
            };
            Neuron splitNeuron(
                splitNeuronId,
                HIDDEN,
                midPoint,
                params->activationFunc,
                false
            );
            
            // Create the two new links
            Link link1(
                link1InnovId,
                1.0f,
                link.isFeedback,
                link.fromNeuronId,
                splitNeuronId,
                false
            );
            
            Link link2(
                link2InnovId,
                link.weight,
                link.isFeedback,
                splitNeuronId,
                link.toNeuronId,
                false
            );
            
            // Add the new neuron and links to the genome
            neurons[splitNeuronId] = splitNeuron;
            links[link1InnovId] = link1;
            links[link2InnovId] = link2;
        }
    }
}

void GenomeBuilder::mutateWeights(const MutationRate* mutationRate) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::normal_distribution<float> weightDist(0.0f, params->wRange);
    std::normal_distribution<float> shiftDist(0.0f, params->weightShiftDeviation);
    
    for (auto& [id, link] : links) {
        if (params->probWeightMut.shouldMutate(mutationRate)) {
            if (params->probWeightReplaced.shouldMutate(mutationRate)) {
                link.weight = weightDist(gen);
            } else {
                link.weight += shiftDist(gen);
            }
        }
    }
}

void GenomeBuilder::mutateActivationResponse(const MutationRate* mutationRate) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::normal_distribution<float> shiftDist(0.0f, params->activationShiftDeviation);
    
    for (auto& [id, neuron] : neurons) {
        if (params->probActivationMut.shouldMutate(mutationRate)) {
            neuron.shiftActivationCurve(shiftDist(gen));
        }
    }
}

// Genome implementation
Genome::Genome(
    const GenomeParams* params,
    GenomeId genomeId,
    const std::unordered_map<NeuronId, Neuron>& neurons,
    const std::unordered_map<InnovationId, Link>& links,
    size_t generation
) : params(params), genomeId(genomeId), neurons(neurons), links(links), 
    generation(generation), fitness(0.0f), isActive(false) {}

GenomeBuilder Genome::builder(const GenomeParams* params) {
    return GenomeBuilder(params);
}

GenomeBuilder Genome::cloneBuilder() const {
    GenomeBuilder builder(params);
    for (const auto& [id, neuron] : neurons) {
        builder.addNeuron(neuron);
    }
    for (const auto& [id, link] : links) {
        builder.addLink(link);
    }
    return builder;
}

std::vector<InnovationId> Genome::getEnabledInnovs() const {
    std::vector<InnovationId> enabledInnovs;
    for (const auto& [id, link] : links) {
        if (link.isEnabled) {
            enabledInnovs.push_back(link.innovationId);
        }
    }
    return enabledInnovs;
}

GenomeBuilder Genome::crossover(const Genome& mate) const {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(0.0f, 1.0f);
    
    // Determine best and worst parent based on fitness and genome size
    const Genome* best = this;
    const Genome* worst = &mate;
    if (fitness < mate.fitness) {
        std::swap(best, worst);
    } else if (fitness == mate.fitness) {
        // If fitness is equal, choose based on genome size
        if (getEnabledInnovs().size() > mate.getEnabledInnovs().size()) {
            std::swap(best, worst);
        }
    }
    
    // Collect non-hidden neurons from the best parent
    std::vector<Neuron> neuronsToAdd;
    for (const auto& [id, neuron] : best->neurons) {
        if (neuron.getType() != HIDDEN) {
            neuronsToAdd.push_back(neuron);
        }
    }
    
    // Collect links from best parent, with potential gene swapping
    std::vector<std::tuple<Link, Neuron, Neuron>> linksToAdd;
    for (const auto& [id, link] : best->links) {
        if (link.isEnabled) {
            bool shouldSwap = worst->links.contains(id) && 
                            dist(gen) < params->geneSwapRate;
            
            const Genome* dominantGenome = shouldSwap ? worst : best;
            const Link& newLink = dominantGenome->links.at(id);
            
            // Collect connected neurons
            const Neuron& fromNeuron = dominantGenome->neurons.at(newLink.fromNeuronId);
            const Neuron& toNeuron = dominantGenome->neurons.at(newLink.toNeuronId);
            
            linksToAdd.push_back({newLink, fromNeuron, toNeuron});
        }
    }
    
    GenomeBuilder babyBuilder = builder(params);
    
    // Add all collected neurons and links
    for (const auto& neuron : neuronsToAdd) {
        babyBuilder.addNeuron(neuron);
    }
    
    for (const auto& [link, fromNeuron, toNeuron] : linksToAdd) {
        if (babyBuilder.neurons.find(fromNeuron.getId()) == babyBuilder.neurons.end()) {
            babyBuilder.addNeuron(fromNeuron);
        }
        if (babyBuilder.neurons.find(toNeuron.getId()) == babyBuilder.neurons.end()) {
            babyBuilder.addNeuron(toNeuron);
        }
        babyBuilder.addLink(link);
    }
    
    return babyBuilder;
}

float Genome::getCompatibilityScore(const Genome& other) const {
    auto myInnovs = getEnabledInnovs();
    auto otherInnovs = other.getEnabledInnovs();
    
    // If either genome has no innovations, they are compatible
    if (myInnovs.empty() && otherInnovs.empty()) {
        return params->speciesBoundary - 1.0f;
    }
    
    // Get the older genome's innovations for excess gene calculation
    const std::vector<InnovationId>* olderInnovs;
    if (myInnovs.empty() || otherInnovs.empty()) {
        olderInnovs = &std::vector<InnovationId>();
    } else {
        olderInnovs = myInnovs.back() < otherInnovs.back() ? &myInnovs : &otherInnovs;
    }
    
    // Combine and sort all innovations
    std::vector<InnovationId> allInnovs;
    allInnovs.insert(allInnovs.end(), myInnovs.begin(), myInnovs.end());
    allInnovs.insert(allInnovs.end(), otherInnovs.begin(), otherInnovs.end());
    std::sort(allInnovs.begin(), allInnovs.end());
    
    // Calculate statistics
    size_t numMatched = 0;
    float weightDiff = 0.0f;
    size_t numDisjoint = 0;
    size_t numExcess = 0;
    
    for (InnovationId innov : allInnovs) {
        bool isMatched = links.contains(innov) && other.links.contains(innov);
        bool isExcess = !olderInnovs->empty() && innov > olderInnovs->back();
        
        if (isMatched) {
            weightDiff += std::abs(links.at(innov).weight - other.links.at(innov).weight);
            numMatched++;
        } else if (isExcess) {
            numExcess++;
        } else {
            numDisjoint++;
        }
    }
    
    // Calculate the distance using the NEAT formula
    numMatched = std::max(numMatched, size_t(1)); // Prevent division by zero
    size_t longest = std::max(myInnovs.size(), otherInnovs.size());
    
    return (params->coeffMatched * weightDiff / numMatched) +
           (params->coeffDisjoint * numDisjoint / longest) +
           (params->coeffExcess * numExcess / longest);
}
