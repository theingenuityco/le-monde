#include "species.hpp"
#include <algorithm>
#include <numeric>
#include <random>
#include <optional>

using namespace std;

const SpeciesParams& Species::speciesParams = SpeciesParams {
    .poolSizeMax = 32,
    .useLeaderAsRep = false,
    .useRandomMating = true,
    .gensNoImprovement = 8,
    .gensHighMutation = 4,
    .bonusYouth = 1.3,
    .penaltyOld = 0.8,
    .ageOld = 7
};

Species::Species(const string speciesId) 
    : speciesId(speciesId), spawnCount(0) {}

Genome* Species::addGenome(const Genome genome) {
    members.push_back(genome);
    return &members.back();
}

void Species::trimMembers() {
    // Get all members we want to keep (alive + pool)
    vector<size_t> keepIds;
    keepIds.reserve(members.size());  // Reserve max possible size
    
    // Add IDs from alive members
    for (const auto* member : getAliveMembers()) {
        keepIds.push_back(member->genomeId);
    }
    
    // Add IDs from pool members
    for (const auto* member : getPoolMembers()) {
        keepIds.push_back(member->genomeId);
    }
    
    // Remove members not in keepIds
    members.erase(
        remove_if(members.begin(), members.end(),
            [&keepIds](const Genome& member) {
                return find(keepIds.begin(), keepIds.end(), member.genomeId) == keepIds.end();
            }),
        members.end()
    );
}

vector<const Genome*> Species::getAliveMembers() const {
    vector<const Genome*> result;
    result.reserve(members.size());
    
    for (const auto& member : members) {
        if (member.isActive) {
            result.push_back(&member);
        }
    }
    return result;
}

vector<const Genome*> Species::getDeadMembers() const {
    vector<const Genome*> result;
    result.reserve(members.size());
    
    for (const auto& member : members) {
        if (!member.isActive) {
            result.push_back(&member);
        }
    }
    return result;
}

vector<const Genome*> Species::getPoolMembers() const {
    auto pool = getDeadMembers();
    sort(pool.begin(), pool.end(), 
        [](const Genome* a, const Genome* b) { return a->fitness > b->fitness; });
    
    if (pool.size() > speciesParams.poolSizeMax) {
        pool.resize(speciesParams.poolSizeMax);
    }
    return pool;
}

optional<GenomeBuilder> Species::spawnElite(Innovations& innovations) const {
    const auto* leader = getLeader();
    return leader ? optional<GenomeBuilder>(leader->cloneBuilder()) : nullopt;
}

optional<GenomeBuilder> Species::spawnMate(Innovations& innovations) {
    const auto pool = getPoolMembers();
    if (pool.empty()) return nullopt;

    pair<const Genome*, const Genome*> parents;
    if (speciesParams.useRandomMating) {
        static random_device rd;
        static mt19937 gen(rd());
        uniform_int_distribution<size_t> dis(0, pool.size() - 1);
        
        do {
            const size_t idx1 = dis(gen);
            const size_t idx2 = dis(gen);
            if (pool[idx1]->genomeId != pool[idx2]->genomeId) {
                parents = {pool[idx1], pool[idx2]};
                break;
            }
        } while (true);
    } else {
        if (pool.size() < 2) return nullopt;
        const size_t poolIndex = spawnCount % (pool.size() - 1);
        parents = {pool[poolIndex], pool[poolIndex + 1]};
        spawnCount++;
    }

    const auto mutRate = getMutationRate();
    const auto generation = (parents.first->generation > parents.second->generation ? 
        parents.first->generation : parents.second->generation) + 1;
    return optional<GenomeBuilder>(
        parents.first->crossover(*parents.second)
            .mutate(&mutRate, &innovations)
            .setGeneration(generation)
    );
}

optional<GenomeBuilder> Species::spawnAsex(Innovations& innovations) {
    const auto pool = getPoolMembers();
    if (pool.empty()) return nullopt;

    const size_t poolIndex = spawnCount < pool.size() 
        ? spawnCount 
        : spawnCount % pool.size();
    spawnCount++;
    const auto mutRate = getMutationRate();
    return optional<GenomeBuilder>(
        pool[poolIndex]->cloneBuilder()
            .mutate(&mutRate, &innovations)
            .setGeneration(pool[poolIndex]->generation + 1)
    );
}

const Genome* Species::getLeader() const {
    if (members.empty()) return nullptr;
    
    // Find the inactive member with highest fitness
    const Genome* leader = nullptr;
    for (const auto& member : members) {
        if (!member.isActive && (!leader || member.fitness > leader->fitness)) {
            leader = &member;
        }
    }
    return leader;
}

const Genome* Species::getRep() const {
    if (members.empty()) return nullptr;
    
    if (speciesParams.useLeaderAsRep) {
        return getLeader();
    }
    
    static random_device rd;
    static mt19937 gen(rd());
    uniform_int_distribution<size_t> dis(0, members.size() - 1);
    return &members[dis(gen)];
}

double Species::getBestEverFitness() const {
    const auto* leader = getLeader();
    return leader ? leader->fitness : 0.0;
}

size_t Species::getAge() const {
    if (members.empty()) return 0;
    
    const auto [minGen, maxGen] = minmax_element(
        members.begin(), members.end(),
        [](const Genome& a, const Genome& b) { return a.generation < b.generation; }
    );
    
    return maxGen->generation - minGen->generation + 1;
}

size_t Species::getNumGensNoImprovement() const {
    const size_t age = getAge();
    const auto* leader = getLeader();
    return leader ? age - leader->generation : 0;
}

MutationLevel Species::getMutationRate() const {
    return getNumGensNoImprovement() > speciesParams.gensHighMutation 
        ? MutationLevel::HIGH 
        : MutationLevel::LOW;
}

bool Species::canObliterate() const {
    return getAliveMembers().empty() && 
           getNumGensNoImprovement() > speciesParams.gensNoImprovement;
}

double Species::getAvgFitness() const {
    if (members.empty()) return 0.0;
    
    const double totalFitness = accumulate(
        members.begin(), members.end(), 0.0,
        [](double sum, const Genome& g) { return sum + g.fitness; }
    );
    
    return totalFitness / members.size();
}

double Species::getAvgAdjustedFitness() const {
    if (members.empty()) return 0.0;
    
    const double fitModif = getAge() < speciesParams.ageOld 
        ? speciesParams.bonusYouth 
        : speciesParams.penaltyOld;
    
    return getAvgFitness() * fitModif;
}
