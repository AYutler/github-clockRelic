#include "Battle.hpp"

#include "../core/Rng.hpp"
#include "../data/Balance.hpp"
#include "../game/LevelManager.hpp"
#include "../game/Roster.hpp"
#include "../model/Character.hpp"
#include "../model/Enemies.hpp"
#include "../model/Enemy.hpp"
#include "../model/StatusEffect.hpp"
#include "../model/Unit.hpp"
#include "DamageCalculator.hpp"
#include "EnemyAI.hpp"
#include "TurnManager.hpp"

#include <algorithm>
#include <memory>
#include <string>
#include <vector>

Battle::Battle(Roster& roster, const LevelDef& level, Rng& rng,
               bool autoPlayer, PlayerActionProvider provider, RenderCallback renderer,
               bool waitEnemy)
    : roster_(roster),
      level_(&level),
      rng_(rng),
      autoPlayer_(autoPlayer),
      provider_(provider),
      renderer_(renderer),
      waitEnemy_(waitEnemy),
      round_(1),
      wave_(-1),
      aborted_(false),
      nextUnitId_(1) {
    std::vector<std::unique_ptr<Character>> team = roster_.createBattleTeam();
    for (std::size_t i = 0; i < team.size(); ++i) {
        team[i]->setId(nextUnitId_++);
        players_.push_back(std::move(team[i]));
    }
}

Battle::~Battle() {
}

int Battle::round() const {
    return round_;
}

Rng& Battle::rng() {
    return rng_;
}

const LevelDef& Battle::level() const {
    return *level_;
}

const std::vector<std::unique_ptr<Unit>>& Battle::players() const {
    return players_;
}

const std::vector<std::unique_ptr<Unit>>& Battle::enemies() const {
    return enemies_;
}

std::vector<Unit*> Battle::livingPlayers() {
    std::vector<Unit*> result;
    for (std::size_t i = 0; i < players_.size(); ++i) {
        if (players_[i]->alive()) {
            result.push_back(players_[i].get());
        }
    }
    return result;
}

std::vector<Unit*> Battle::livingEnemies() {
    std::vector<Unit*> result;
    for (std::size_t i = 0; i < enemies_.size(); ++i) {
        if (enemies_[i]->alive()) {
            result.push_back(enemies_[i].get());
        }
    }
    return result;
}

std::vector<Unit*> Battle::livingOpponents(Unit& unit) {
    if (unit.isPlayer()) {
        return livingEnemies();
    }
    return livingPlayers();
}

std::vector<Unit*> Battle::livingAllies(Unit& unit) {
    if (unit.isPlayer()) {
        return livingPlayers();
    }
    return livingEnemies();
}

std::vector<Unit*> Battle::adjacentLiving(Unit& target) {
    std::vector<Unit*> side;
    if (target.isPlayer()) {
        for (std::size_t i = 0; i < players_.size(); ++i) {
            if (players_[i]->alive()) {
                side.push_back(players_[i].get());
            }
        }
    } else {
        for (std::size_t i = 0; i < enemies_.size(); ++i) {
            if (enemies_[i]->alive()) {
                side.push_back(enemies_[i].get());
            }
        }
    }

    std::sort(side.begin(), side.end(), [](Unit* left, Unit* right) {
        return left->position() < right->position();
    });

    int index = -1;
    for (std::size_t i = 0; i < side.size(); ++i) {
        if (side[i] == &target) {
            index = static_cast<int>(i);
            break;
        }
    }
    if (index < 0) {
        return std::vector<Unit*>();
    }

    std::vector<Unit*> result;
    if (index > 0) {
        result.push_back(side[static_cast<std::size_t>(index - 1)]);
    }
    if (static_cast<std::size_t>(index + 1) < side.size()) {
        result.push_back(side[static_cast<std::size_t>(index + 1)]);
    }
    return result;
}

Unit* Battle::randomLivingOpponent(Unit& unit) {
    std::vector<Unit*> opponents = livingOpponents(unit);
    if (opponents.empty()) {
        return nullptr;
    }
    int index = rng_.range(0, static_cast<int>(opponents.size()) - 1);
    return opponents[static_cast<std::size_t>(index)];
}

Unit* Battle::lowestHpPercentOpponent(Unit& unit) {
    std::vector<Unit*> opponents = livingOpponents(unit);
    if (opponents.empty()) {
        return nullptr;
    }
    Unit* result = opponents[0];
    for (std::size_t i = 1; i < opponents.size(); ++i) {
        double current = static_cast<double>(opponents[i]->hp()) / static_cast<double>(opponents[i]->maxHp());
        double best = static_cast<double>(result->hp()) / static_cast<double>(result->maxHp());
        if (current < best) {
            result = opponents[i];
        }
    }
    return result;
}

Unit* Battle::findUnitById(int id) {
    for (std::size_t i = 0; i < players_.size(); ++i) {
        if (players_[i]->id() == id) {
            return players_[i].get();
        }
    }
    for (std::size_t i = 0; i < enemies_.size(); ++i) {
        if (enemies_[i]->id() == id) {
            return enemies_[i].get();
        }
    }
    return nullptr;
}

const std::vector<std::string>& Battle::log() const {
    return log_;
}

const std::vector<Unit*>& Battle::currentOrder() const {
    return order_;
}

std::vector<Unit*> Battle::nextRoundOrder() {
    return TurnManager::buildOrder(allUnits(), round_ + 1);
}

bool Battle::isAborted() const {
    return aborted_;
}

void Battle::requestAbort() {
    aborted_ = true;
}

void Battle::logMessage(const std::string& message) {
    log_.push_back(message);
    if (log_.size() > 200) {
        log_.erase(log_.begin());
    }
}

void Battle::dealDamage(Unit& attacker, Unit& target, double rate, const std::string& skillName) {
    if (!attacker.alive() || !target.alive()) {
        return;
    }
    int damage = DamageCalculator::compute(attacker, target, rate, *this);
    applyDamage(attacker, target, damage, skillName);
}

void Battle::dealRawDamage(Unit& attacker, Unit& target, int raw, const std::string& skillName) {
    if (!attacker.alive() || !target.alive()) {
        return;
    }
    int damage = DamageCalculator::mitigate(raw, attacker, target, *this, true);
    applyDamage(attacker, target, damage, skillName);
}

void Battle::dealIndirectDamage(Unit& target, int damage, int sourceId, const std::string& sourceName) {
    if (!target.alive() || damage <= 0) {
        return;
    }
    target.takeDamage(damage);
    logMessage(sourceName + " 对 " + target.name() + " 造成 " + std::to_string(damage) + " 点伤害");
    Unit* source = findUnitById(sourceId);
    target.onEvent(CharacterEvent::HIT, *this, source);
    if (target.hp() <= 0) {
        handleDeath(target, source);
    }
}

void Battle::heal(Unit& target, int amount, const std::string& sourceName) {
    if (!target.alive() || amount <= 0) {
        return;
    }
    int before = target.hp();
    target.heal(amount);
    int healed = target.hp() - before;
    if (healed > 0) {
        logMessage(sourceName + " 为 " + target.name() + " 恢复了 " + std::to_string(healed) + " 点生命");
    }
}

void Battle::addEnemy(std::unique_ptr<Unit> enemy) {
    if (!enemy) {
        return;
    }
    enemy->scaleStats(level_->enemyAtkScale, level_->enemyHpScale);
    enemy->setId(nextUnitId_++);
    enemies_.push_back(std::move(enemy));
}

int Battle::nextEnemyPosition() const {
    int maximum = 0;
    for (std::size_t i = 0; i < enemies_.size(); ++i) {
        if (enemies_[i]->alive() && enemies_[i]->position() > maximum) {
            maximum = enemies_[i]->position();
        }
    }
    return maximum + 1;
}

int Battle::countEnemiesOfType(const std::string& type) const {
    int count = 0;
    for (std::size_t i = 0; i < enemies_.size(); ++i) {
        if (enemies_[i]->alive() && enemies_[i]->typeId() == type) {
            ++count;
        }
    }
    return count;
}

bool Battle::hasMoreWaves() const {
    return wave_ + 1 < static_cast<int>(level_->waves.size());
}

bool Battle::checkVictory() {
    return livingEnemies().empty() && !hasMoreWaves();
}

bool Battle::checkDefeat() {
    return livingPlayers().empty();
}

void Battle::spawnWave(int index) {
    enemies_.clear();
    wave_ = index;
    if (index < 0 || index >= static_cast<int>(level_->waves.size())) {
        return;
    }
    const WaveDef& wave = level_->waves[static_cast<std::size_t>(index)];
    for (std::size_t i = 0; i < wave.enemies.size(); ++i) {
        std::unique_ptr<Enemy> enemy = EnemyFactory::create(wave.enemies[i].type, wave.enemies[i].position);
        if (enemy) {
            addEnemy(std::move(enemy));
        }
    }
}

void Battle::buildTurnOrder() {
    order_ = TurnManager::buildOrder(allUnits(), round_);
}

Action Battle::autoPlayerAction(Unit& unit) {
    Unit* enemyTarget = lowestHpPercentOpponent(unit);

    if (unit.canUseUltimate()) {
        const std::string& id = unit.typeId();
        if (id == "Chen" || id == "DawnSpring") {
            std::vector<Unit*> allies = livingAllies(unit);
            Unit* target = nullptr;
            double best = 2.0;
            for (std::size_t i = 0; i < allies.size(); ++i) {
                double ratio = static_cast<double>(allies[i]->hp()) /
                               static_cast<double>(allies[i]->maxHp());
                if (ratio < best) {
                    best = ratio;
                    target = allies[i];
                }
            }
            return Action(ActionType::ULTIMATE, target);
        }
        if (id == "Winston" || id == "Sun") {
            return Action(ActionType::ULTIMATE, enemyTarget);
        }
        return Action(ActionType::ULTIMATE, nullptr);
    }

    if (unit.skillReady(round_)) {
        return Action(ActionType::SKILL, enemyTarget);
    }
    return Action(ActionType::NORMAL, enemyTarget);
}

void Battle::processTurn(Unit& unit) {
    unit.onTurnStart(*this);
    cleanup();
    if (!unit.alive()) {
        return;
    }

    if (unit.hasStatus(StatusType::FREEZE)) {
        logMessage(unit.name() + " 被冻结，跳过行动");
        unit.removeStatus(StatusType::FREEZE);
        unit.onEvent(CharacterEvent::TURN_SKIPPED, *this);
        unit.onTurnEnd(*this);
        return;
    }

    if (unit.hasStatus(StatusType::THOUGHT_CRIME)) {
        logMessage(unit.name() + " 受到“思想罪”影响，攻击了相邻单位");
        std::vector<Unit*> adjacent = adjacentLiving(unit);
        int raw = DamageCalculator::rawWithOutgoing(unit, Balance::THOUGHT_CRIME_RATE, *this);
        for (std::size_t i = 0; i < adjacent.size(); ++i) {
            dealRawDamage(unit, *adjacent[i], raw, "思想罪");
        }
        unit.removeStatus(StatusType::THOUGHT_CRIME);
        unit.onEvent(CharacterEvent::TURN_SKIPPED, *this);
        unit.onTurnEnd(*this);
        return;
    }

    Action action;
    if (unit.isEnemy()) {
        action = EnemyAI::decide(static_cast<Enemy&>(unit), *this);
    } else if (autoPlayer_) {
        action = autoPlayerAction(unit);
    } else if (provider_) {
        action = provider_(*this, unit);
    }

    if (aborted_) {
        return;
    }
    if (action.type == ActionType::NONE) {
        return;
    }

    if (action.target != nullptr && !action.target->alive()) {
        const std::string& id = unit.typeId();
        if (action.type == ActionType::ULTIMATE && (id == "Chen" || id == "DawnSpring")) {
            std::vector<Unit*> allies = livingAllies(unit);
            action.target = allies.empty() ? nullptr : allies[0];
        } else {
            action.target = randomLivingOpponent(unit);
        }
    }
    if (action.type != ActionType::ULTIMATE && action.target == nullptr) {
        return;
    }
    if (action.type == ActionType::ULTIMATE) {
        const std::string& id = unit.typeId();
        if ((id == "Chen" || id == "DawnSpring" || id == "Winston" || id == "Sun") &&
            action.target == nullptr) {
            return;
        }
    }

    executeAction(unit, action);
    unit.onTurnEnd(*this);
    cleanup();
}

void Battle::executeAction(Unit& actor, const Action& action) {
    switch (action.type) {
        case ActionType::NORMAL:
            actor.normal_atk(*this, action.target);
            actor.onEvent(CharacterEvent::NORMAL_ATTACK, *this, action.target);
            actor.onEvent(CharacterEvent::ACTION, *this, action.target);
            break;
        case ActionType::SKILL:
            actor.common_tech(*this, action.target);
            actor.markSkillUsed(round_);
            actor.onEvent(CharacterEvent::SKILL, *this, action.target);
            actor.onEvent(CharacterEvent::ACTION, *this, action.target);
            break;
        case ActionType::ULTIMATE:
            actor.fini_tech(*this, action.target);
            actor.onUltUsed();
            actor.onEvent(CharacterEvent::ULTIMATE, *this, action.target);
            break;
        case ActionType::NONE:
            break;
    }
    actor.onActionEnd(*this);
}

void Battle::applyDamage(Unit& attacker, Unit& target, int damage, const std::string& skillName) {
    if (!target.alive()) {
        return;
    }
    if (damage <= 0) {
        logMessage(attacker.name() + " 的" + skillName + " 被 " + target.name() + " 完全抵挡");
        return;
    }

    target.takeDamage(damage);
    logMessage(attacker.name() + " 的" + skillName + " 对 " + target.name() + " 造成 " +
               std::to_string(damage) + " 点伤害");
    target.onEvent(CharacterEvent::HIT, *this, &attacker);
    if (target.hp() <= 0) {
        handleDeath(target, &attacker);
    }
}

void Battle::handleDeath(Unit& target, Unit* killer) {
    if (target.hp() > 0) {
        return;
    }
    if (target.onLethal(*this)) {
        return;
    }
    target.setAlive(false);
    logMessage(target.name() + " 被击败了");
    if (killer != nullptr) {
        killer->onEvent(CharacterEvent::KILL, *this, &target);
    }
}

void Battle::cleanup() {
    for (std::size_t i = 0; i < players_.size(); ++i) {
        players_[i]->cleanupStatuses();
    }
    for (std::size_t i = 0; i < enemies_.size(); ++i) {
        enemies_[i]->cleanupStatuses();
    }
}

void Battle::render() {
    if (renderer_) {
        renderer_(*this);
    }
}

std::vector<Unit*> Battle::allUnits() {
    std::vector<Unit*> result;
    for (std::size_t i = 0; i < players_.size(); ++i) {
        result.push_back(players_[i].get());
    }
    for (std::size_t i = 0; i < enemies_.size(); ++i) {
        result.push_back(enemies_[i].get());
    }
    return result;
}

BattleResult Battle::run() {
    if (players_.empty()) {
        return BattleResult::DEFEAT;
    }

    spawnWave(0);
    round_ = 1;

    while (!aborted_) {
        buildTurnOrder();
        render();

        if (order_.empty()) {
            if (checkDefeat()) {
                return BattleResult::DEFEAT;
            }
            return BattleResult::VICTORY;
        }

        for (std::size_t i = 0; i < order_.size(); ++i) {
            Unit* unit = order_[i];
            if (unit == nullptr || !unit->alive()) {
                continue;
            }

            processTurn(*unit);
            cleanup();

            if (aborted_) {
                return BattleResult::ABORTED;
            }
            if (checkDefeat()) {
                render();
                return BattleResult::DEFEAT;
            }
            if (livingEnemies().empty()) {
                if (hasMoreWaves()) {
                    spawnWave(wave_ + 1);
                    order_.clear();
                    logMessage("第二波敌人出现！");
                    for (std::size_t j = 0; j < players_.size(); ++j) {
                        if (players_[j]->alive()) {
                            players_[j]->clearStatuses();
                            players_[j]->resetSkillCooldown();
                        }
                    }
                    render();
                    break;
                } else {
                    render();
                    return BattleResult::VICTORY;
                }
            } else {
                render();
            }
        }

        ++round_;
        for (std::size_t i = 0; i < players_.size(); ++i) {
            players_[i]->onRoundStart(*this);
        }
        for (std::size_t i = 0; i < enemies_.size(); ++i) {
            enemies_[i]->onRoundStart(*this);
        }
        cleanup();

        if (checkDefeat()) {
            render();
            return BattleResult::DEFEAT;
        }
        if (checkVictory()) {
            render();
            return BattleResult::VICTORY;
        }
    }

    return BattleResult::ABORTED;
}
