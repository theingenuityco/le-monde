#include <random>
#include <algorithm>
#include "genome.hpp"
#include "mutation.hpp"
#include "raylib.hpp"

// Standard library types
using std::random_device;
using std::mt19937;
using std::uniform_real_distribution;
using std::uniform_int_distribution;
using std::normal_distribution;
using std::vector;
using std::unordered_map;
using std::pair;
using std::max;
using std::swap;
using std::advance;
using std::abs;
using std::fmod;
using std::sort;
using std::tuple;
using std::unique;

// Neuron types
using raylib::Vector2;
using NeuronType = enum NeuronType;

// GenomeBuilder implementation
GenomeBuilder::GenomeBuilder(GenomeParams& pGenomeParams) 
    : pGenomeParams(pGenomeParams),
      genomeId(0),
      generation(0),
      isActive(false),
      fitness(0.0f)
{
    // Constructor body (no reference assignment here)
}

GenomeBuilder& GenomeBuilder::setGenomeId(GenomeId id) {
    genomeId = id;
    return *this;
}

GenomeBuilder& GenomeBuilder::setGeneration(size_t gen) {
    generation = gen;
    return *this;
}

GenomeBuilder& GenomeBuilder::addNeuron(const Neuron& neuron) {
    neurons.emplace(neuron.neuronId, neuron);
    return *this;
}

GenomeBuilder& GenomeBuilder::addLink(const Link& link) {
    links.emplace(link.innovationId, link);
    return *this;
}

GenomeBuilder& GenomeBuilder::mutate(const MutationLevel* mutationLevel, Innovations* innovations) {
    MutationLevel level = *mutationLevel;
    if (pGenomeParams.probAddNewLink.shouldMutate(level)) {
        addNewLink(innovations);
    }
    if (pGenomeParams.probAddLoopLink.shouldMutate(level)) {
        addLoopLink(innovations);
    }
    if (pGenomeParams.probAddDirectLink.shouldMutate(level)) {
        addDirectLink(innovations);
    }
    if (pGenomeParams.probDisableLink.shouldMutate(level) && !links.empty()) {
        disableLink();
    }
    if (pGenomeParams.probAddNewNeuron.shouldMutate(level) && !links.empty()) {
        addNewNeuron(innovations);
    }
    if (pGenomeParams.probWeightMut.shouldMutate(level)) {
        mutateWeights(mutationLevel);
    }
    if (pGenomeParams.probActivationMut.shouldMutate(level)) {
        mutateActivationResponse(mutationLevel);
    }
    return *this;
}

Genome* GenomeBuilder::build() {
    return new Genome(pGenomeParams, genomeId, neurons, links, generation);
}

void GenomeBuilder::addNewLink(Innovations* innovations) {
    random_device rd;
    mt19937 gen(rd());
    
    // Find all possible valid neuron pairs for connections
    vector<pair<const Neuron*, const Neuron*>> validConnections;
    
    for (const auto& from : neurons) {
        for (const auto& to : neurons) {
            // Skip invalid connections
            if (from.first == to.first ||                                    // No self-connections
                to.second.neuronType == INPUT ||                             // No connections to input neurons
                to.second.neuronType == BIAS ||                              // No connections to bias neurons
                (pGenomeParams.noFeedback && (from.second.position.x > to.second.position.x)) || // Check feedback prevention
                (from.second.position.x == 0.0f && to.second.position.x == 0.0f) ||       // No connections between input layer
                (from.second.position.x == 1.0f && to.second.position.x == 1.0f)) {       // No connections between output layer
                continue;
            }
            
            // Check if this connection already exists
            NeuronPair pair{from.first, to.first};
            if (!innovations->checkLink(pair)) {
                validConnections.push_back({&from.second, &to.second});
            }
        }
    }
    
    if (validConnections.empty()) return;
    
    // Choose a random valid connection
    uniform_int_distribution<size_t> indexDist(0, validConnections.size() - 1);
    const auto& [from, to] = validConnections[indexDist(gen)];
    
    // Create the new link
    NeuronPair pair{from->neuronId, to->neuronId};
    InnovationId innovId = innovations->checkOrAddLink(pair);
    
    normal_distribution<float> weightDist(0.0f, pGenomeParams.wRange);
    Link link(
        innovId,
        weightDist(gen),
        from->position.x > to->position.x,
        from->neuronId,
        to->neuronId,
        false
    );
    links.emplace(innovId, link);
}

void GenomeBuilder::addLoopLink(Innovations* innovations) {
    random_device rd;
    mt19937 gen(rd());
    
    // Find valid neurons for loopback (not input/bias and not already loopback)
    vector<const Neuron*> validNeurons;
    for (const auto& [id, neuron] : neurons) 
        if (neuron.neuronType != INPUT && neuron.neuronType != BIAS && !neuron.isLoopback)
            validNeurons.push_back(&neuron);

    if (validNeurons.empty()) return;

    // Choose a random valid neuron
    uniform_int_distribution<size_t> indexDist(0, validNeurons.size() - 1);
    const Neuron* neuron = validNeurons[indexDist(gen)];
    
    // Create the loopback link
    NeuronPair pair{neuron->neuronId, neuron->neuronId};
    InnovationId innovId = innovations->checkOrAddLink(pair);
    
    Link loopLink(innovId, 0.0f, false, neuron->neuronId, neuron->neuronId, true);
    links.emplace(innovId, loopLink);
}

void GenomeBuilder::addDirectLink(Innovations* innovations) {
    random_device rd;
    mt19937 gen(rd());
    
    // Collect input/bias neurons and output neurons
    vector<const Neuron*> inputNeurons, outputNeurons;
    for (const auto& [id, neuron] : neurons) {
        if (neuron.neuronType == INPUT || neuron.neuronType == BIAS)
            inputNeurons.push_back(&neuron);
        else if (neuron.neuronType == OUTPUT)
            outputNeurons.push_back(&neuron);
    }

    // Find valid connections between input and output neurons
    vector<pair<const Neuron*, const Neuron*>> validConnections;
    for (const auto* input : inputNeurons) {
        for (const auto* output : outputNeurons) {
            NeuronPair pair{input->neuronId, output->neuronId};
            if (!innovations->checkLink(pair))
                validConnections.push_back({input, output});
        }
    }

    if (validConnections.empty()) return;

    // Choose a random valid connection
    uniform_int_distribution<size_t> indexDist(0, validConnections.size() - 1);
    const auto& [input, output] = validConnections[indexDist(gen)];
    
    // Create the direct link
    NeuronPair pair{input->neuronId, output->neuronId};
    InnovationId innovId = innovations->checkOrAddLink(pair);
    
    normal_distribution<float> weightDist(0.0f, pGenomeParams.wRange);
    Link link(innovId, weightDist(gen), false, input->neuronId, output->neuronId, false);
    links.emplace(innovId, link);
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
        links.at(enabledLinks[indexDist(gen)]).isEnabled = false;
    }
}

void GenomeBuilder::addNewNeuron(Innovations* innovations) {
    random_device rd;
    mt19937 gen(rd());
    
    // First, find a suitable link ID
    InnovationId linkId = 0;
    for (size_t i = 0; i < pGenomeParams.numTriesFindLink; ++i) {
        uniform_int_distribution<size_t> indexDist(0, links.size() - 1);
        auto it = links.begin();
        advance(it, indexDist(gen));
        const Link& link = it->second;
        
        // Get the neurons this link connects
        auto fromIt = neurons.find(link.fromNeuronId);
        auto toIt = neurons.find(link.toNeuronId);
        if (fromIt == neurons.end() || toIt == neurons.end()) continue;
        
        const Neuron& from = fromIt->second;
        const Neuron& to = toIt->second;
        
        // Check if this link is suitable for splitting
        if (!link.isEnabled || link.isLooplink || from.neuronType == BIAS) continue;
        
        // Check for chaining prevention if needed
        if (pGenomeParams.preventChaining) {
            size_t hiddenCount = neurons.size() - pGenomeParams.numInputs - pGenomeParams.numOutputs - 1;
            if (hiddenCount < pGenomeParams.chainThreshold) {
                if (fmod(from.position.x, 1.0f) + fmod(to.position.x, 1.0f) != 0.0f) {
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
            const Neuron& from = neurons.at(link.fromNeuronId);
            const Neuron& to = neurons.at(link.toNeuronId);
            
            // Disable the original link
            link.isEnabled = false;
            
            // Get innovation IDs for the new neuron and links
            NeuronPair pair{from.neuronId, to.neuronId};
            auto [link1InnovId, splitNeuronId, link2InnovId] = innovations->checkOrAddSplit(pair);
            
            // Create the new neuron at the midpoint
            Vector2 midPoint = {
                (from.position.x + to.position.x) / 2.0f,
                (from.position.y + to.position.y) / 2.0f
            };  
            
            Neuron splitNeuron(
                splitNeuronId,
                HIDDEN,
                midPoint,
                pGenomeParams.defaultActivationCurve,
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
            neurons.emplace(splitNeuronId, splitNeuron);
            links.emplace(link1InnovId, link1);
            links.emplace(link2InnovId, link2);
        }
    }
}

void GenomeBuilder::mutateWeights(const MutationLevel* mutationLevel) {
    random_device rd;
    mt19937 gen(rd());
    normal_distribution<float> weightDist(0.0f, pGenomeParams.wRange);
    normal_distribution<float> shiftDist(0.0f, pGenomeParams.weightShiftDeviation);
    
    MutationLevel level = *mutationLevel;
    Mutation weightMut = pGenomeParams.probWeightMut;
    Mutation replaceMut = pGenomeParams.probWeightReplaced;
    
    for (auto& [id, link] : links) {
        if (!weightMut.shouldMutate(level)) continue;
        
        link.weight = replaceMut.shouldMutate(level) 
            ? weightDist(gen) 
            : link.weight + shiftDist(gen);
    }
}

void GenomeBuilder::mutateActivationResponse(const MutationLevel* mutationLevel) {
    random_device rd;
    mt19937 gen(rd());
    normal_distribution<float> shiftDist(0.0f, pGenomeParams.activationShiftDeviation);
    
    MutationLevel level = *mutationLevel;
    Mutation activationMut = pGenomeParams.probActivationMut;
    
    for (auto& [id, neuron] : neurons)
        if (activationMut.shouldMutate(level))
            neuron.activationCurve += shiftDist(gen);
}

// Genome implementation
Genome::Genome(
    GenomeParams& genomeParams, 
    GenomeId genomeId, 
    const unordered_map<NeuronId, Neuron>& neurons, 
    const unordered_map<InnovationId, Link>& links, 
    size_t generation
)
    : pGenomeParams(genomeParams), 
    genomeId(genomeId), 
    neurons(neurons), 
    links(links), 
    generation(generation), 
    fitness(0.0f),
    isActive(false)
{
    // Constructor body (no reference assignment here)
}

GenomeBuilder Genome::builder(GenomeParams& genomeParams) {
    return GenomeBuilder(genomeParams);
}

GenomeBuilder Genome::cloneBuilder() const {
    GenomeBuilder builder(pGenomeParams);
    for (const auto& [id, neuron] : neurons) {
        builder.addNeuron(neuron);
    }
    for (const auto& [id, link] : links) {
        builder.addLink(link);
    }
    return builder;
}

vector<InnovationId> Genome::getEnabledInnovs() const {
    vector<InnovationId> enabledInnovs;
    for (const auto& [id, link] : links) {
        if (link.isEnabled) {
            enabledInnovs.push_back(link.innovationId);
        }
    }
    return enabledInnovs;
}

float Genome::getCompatibilityScore(const Genome& other) const {
    auto myInnovs = getEnabledInnovs();
    auto otherInnovs = other.getEnabledInnovs();
    
    // If either genome has no innovations, they are compatible
    if (myInnovs.empty() && otherInnovs.empty())
        return pGenomeParams.speciesBoundary - 1.0f;
    
    // Get the older genome's innovations for excess gene calculation
    static vector<InnovationId> emptyVector;
    const vector<InnovationId>* olderInnovs = (myInnovs.empty() || otherInnovs.empty()) 
        ? &emptyVector 
        : (myInnovs.back() < otherInnovs.back() ? &myInnovs : &otherInnovs);
    
    // Combine and sort all innovations
    vector<InnovationId> allInnovs;
    allInnovs.reserve(myInnovs.size() + otherInnovs.size());
    allInnovs.insert(allInnovs.end(), myInnovs.begin(), myInnovs.end());
    allInnovs.insert(allInnovs.end(), otherInnovs.begin(), otherInnovs.end());
    sort(allInnovs.begin(), allInnovs.end());
    allInnovs.erase(unique(allInnovs.begin(), allInnovs.end()), allInnovs.end());
    
    // Calculate statistics
    size_t numMatched = 0, numDisjoint = 0, numExcess = 0;
    float weightDiff = 0.0f;
    
    for (InnovationId innov : allInnovs) {
        bool isMatched = links.contains(innov) && other.links.contains(innov);
        bool isExcess = !olderInnovs->empty() && innov > olderInnovs->back();
        
        if (isMatched) {
            weightDiff += abs(links.at(innov).weight - other.links.at(innov).weight);
            numMatched++;
        } else if (isExcess) {
            numExcess++;
        } else {
            numDisjoint++;
        }
    }
    
    // Calculate the distance using the NEAT formula
    numMatched = max(numMatched, size_t(1)); // Prevent division by zero
    size_t longest = max(myInnovs.size(), otherInnovs.size());
    
    return (pGenomeParams.coeffMatched * weightDiff / numMatched) +
           (pGenomeParams.coeffDisjoint * numDisjoint / longest) +
           (pGenomeParams.coeffExcess * numExcess / longest);
}

GenomeBuilder Genome::crossover(const Genome& mate) const {
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<float> dist(0.0f, 1.0f);
    
    // Determine best and worst parent based on fitness and genome size
    const Genome* best = this;
    const Genome* worst = &mate;
    
    // Choose best parent based on fitness or genome size
    if (fitness < mate.fitness || 
        (fitness == mate.fitness && getEnabledInnovs().size() > mate.getEnabledInnovs().size())) {
        swap(best, worst);
    }
    
    // Collect non-hidden neurons from the best parent
    vector<Neuron> neuronsToAdd;
    for (const auto& [id, neuron] : best->neurons)
        if (neuron.neuronType != HIDDEN)
            neuronsToAdd.push_back(neuron);
    
    // Collect links from best parent, with potential gene swapping
    vector<tuple<Link, Neuron, Neuron>> linksToAdd;
    for (const auto& [id, link] : best->links) {
        if (!link.isEnabled) continue;
        
        // Decide whether to swap genes with the worst parent
        bool shouldSwap = worst->links.contains(id) && dist(gen) < pGenomeParams.geneSwapRate;
        const Genome* dominantGenome = shouldSwap ? worst : best;
        
        // Get the link and connected neurons
        const Link& newLink = dominantGenome->links.at(id);
        const Neuron& fromNeuron = dominantGenome->neurons.at(newLink.fromNeuronId);
        const Neuron& toNeuron = dominantGenome->neurons.at(newLink.toNeuronId);
        
        linksToAdd.push_back({newLink, fromNeuron, toNeuron});
    }
    
    // Create the baby genome
    GenomeBuilder babyBuilder = builder(pGenomeParams);
    
    // Add all collected neurons
    for (const auto& neuron : neuronsToAdd)
        babyBuilder.addNeuron(neuron);
    
    // Add all collected links and their connected neurons
    for (const auto& [link, fromNeuron, toNeuron] : linksToAdd) {
        babyBuilder.addNeuron(fromNeuron);
        babyBuilder.addNeuron(toNeuron);
        babyBuilder.addLink(link);
    }
    
    return babyBuilder;
}
