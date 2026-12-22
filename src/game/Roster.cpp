#include "Roster.hpp"

#include "../data/Balance.hpp"
#include "../model/Character.hpp"
#include "../model/Characters.hpp"

#include <algorithm>
#include <set>

Roster::Roster() {
    resetNewGame();
}

Roster::~Roster() {
}

void Roster::resetNewGame() {
    characters_.clear();
    levels_.clear();
    team_.clear();
    join("AdlerAsas");
    join("Chen");
    team_.clear();
    team_.push_back("AdlerAsas");
    team_.push_back("Chen");
}

bool Roster::join(const std::string& id) {
    if (has(id)) {
        return false;
    }
    std::unique_ptr<Character> character = CharacterFactory::create(id);
    if (!character) {
        return false;
    }
    levels_[id] = 1;
    characters_.push_back(std::move(character));
    if (team_.size() < 3) {
        team_.push_back(id);
    }
    return true;
}

bool Roster::has(const std::string& id) const {
    return levels_.find(id) != levels_.end();
}

Character* Roster::find(const std::string& id) {
    for (std::size_t i = 0; i < characters_.size(); ++i) {
        if (characters_[i]->charId() == id) {
            return characters_[i].get();
        }
    }
    return nullptr;
}

const Character* Roster::find(const std::string& id) const {
    for (std::size_t i = 0; i < characters_.size(); ++i) {
        if (characters_[i]->charId() == id) {
            return characters_[i].get();
        }
    }
    return nullptr;
}

std::vector<std::string> Roster::allIds() const {
    std::vector<std::string> ids;
    for (std::size_t i = 0; i < characters_.size(); ++i) {
        ids.push_back(characters_[i]->charId());
    }
    return ids;
}

std::size_t Roster::size() const {
    return characters_.size();
}

bool Roster::setTeam(const std::vector<std::string>& ids) {
    if (ids.empty() || ids.size() > 3) {
        return false;
    }
    std::set<std::string> unique;
    for (std::size_t i = 0; i < ids.size(); ++i) {
        if (!has(ids[i])) {
            return false;
        }
        if (!unique.insert(ids[i]).second) {
            return false;
        }
    }
    team_ = ids;
    return true;
}

const std::vector<std::string>& Roster::team() const {
    return team_;
}

std::string Roster::teamSummary() const {
    std::string summary;
    for (std::size_t i = 0; i < team_.size(); ++i) {
        if (i > 0) {
            summary += " / ";
        }
        summary += CharacterFactory::displayName(team_[i]);
    }
    return summary;
}

int Roster::levelOf(const std::string& id) const {
    std::map<std::string, int>::const_iterator it = levels_.find(id);
    if (it == levels_.end()) {
        return 1;
    }
    return it->second;
}

void Roster::setLevel(const std::string& id, int level) {
    if (!has(id)) {
        join(id);
    }
    if (level < 1) {
        level = 1;
    }
    if (level > Balance::MAX_LEVEL) {
        level = Balance::MAX_LEVEL;
    }
    levels_[id] = level;
}

std::vector<std::string> Roster::growParticipants() {
    std::vector<std::string> messages;
    for (std::size_t i = 0; i < team_.size(); ++i) {
        const std::string& id = team_[i];
        int level = levelOf(id);
        if (level >= Balance::MAX_LEVEL) {
            messages.push_back(CharacterFactory::displayName(id) + " 已达到等级上限");
            continue;
        }
        levels_[id] = level + 1;
        messages.push_back(CharacterFactory::displayName(id) + " 升到 Lv." + std::to_string(level + 1));
    }
    return messages;
}

std::vector<std::unique_ptr<Character>> Roster::createBattleTeam() const {
    std::vector<std::unique_ptr<Character>> result;
    for (std::size_t i = 0; i < team_.size(); ++i) {
        std::unique_ptr<Character> character = CharacterFactory::create(team_[i]);
        if (character) {
            character->applyLevel(levelOf(team_[i]));
            character->setPosition(static_cast<int>(i) + 1);
            result.push_back(std::move(character));
        }
    }
    return result;
}
