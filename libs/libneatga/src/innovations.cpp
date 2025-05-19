#include "innovations.hpp"

using namespace std;

size_t NeuronPairHash::operator()(const NeuronPair& pair) const {
    return hash<NeuronId>()(pair.fromNeuronId) ^ hash<NeuronId>()(pair.toNeuronId);
}

Innovations::Innovations() {
    innovationCount = 0;
    neuronCount = 0;
}

NeuronId Innovations::storeNeuron(NeuronType neuronType) {
    neuronCount++;
    NeuronId neuronId = neuronCount;
    neuronDb[neuronId] = neuronType;
    return neuronId;
}

InnovationId Innovations::storeLink(NeuronPair key) {
    auto it = linksDb.find(key);
    if (it != linksDb.end()) {
        return it->second;
    } else {
        innovationCount++;
        linksDb[key] = innovationCount;
        return innovationCount;
    }
}

SplitGroup Innovations::checkOrAddSplit(NeuronPair key) {
    auto it = splitsDb.find(key);
    if (it != splitsDb.end()) {
        return it->second;
    } else {
        NeuronId splitNeuronId = storeNeuron(HIDDEN);
        NeuronPair key1 = {key.fromNeuronId, splitNeuronId};
        NeuronPair key2 = {splitNeuronId, key.toNeuronId};
        InnovationId link1InnovId = storeLink(key1);
        InnovationId link2InnovId = storeLink(key2);
        auto splitData = SplitGroup{link1InnovId, splitNeuronId, link2InnovId};
        splitsDb[key] = splitData;
        return splitData;
    }
}

bool Innovations::checkSplit(NeuronPair key) {
    return splitsDb.find(key) != splitsDb.end();
}

InnovationId Innovations::checkOrAddLink(NeuronPair key) {
    auto it = linksDb.find(key);
    if (it != linksDb.end()) {
        return it->second;
    } else {
        return storeLink(key);
    }
}

bool Innovations::checkLink(NeuronPair key) {
    return linksDb.find(key) != linksDb.end();
}


