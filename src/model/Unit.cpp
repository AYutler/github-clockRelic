#include "Unit.hpp"

#include "StatusEffect.hpp"

#include <algorithm>
#include <cmath>

Unit::Unit(int id, const std::string& name, Element element, Side side, int position,
           int atk, int maxHp, double dfs, bool hasUltimate,
           const std::string& normalName, const std::string& skillName, const std::string& ultName)
    : id_(id),
      name_(name),
      element_(element),
      side_(side),
      position_(position),
      atk_(atk),
      maxHp_(maxHp),
      hp_(maxHp),
      dfs_(dfs),
      alive_(true),
      hasUltimate_(hasUltimate),
      ultReady_(false),
      skillReadyRound_(0),
      normalName_(normalName),
      skillName_(skillName),
      ultName_(ultName) {
}

Unit::~Unit() {
}

int Unit::id() const {
    return id_;
}

const std::string& Unit::name() const {
    return name_;
}

const std::string& Unit::normalName() const {
    return normalName_;
}

const std::string& Unit::skillName() const {
    return skillName_;
}

const std::string& Unit::ultName() const {
    return ultName_;
}

Element Unit::element() const {
    return element_;
}

Side Unit::side() const {
    return side_;
}

int Unit::position() const {
    return position_;
}

int Unit::atk() const {
    return atk_;
}

int Unit::maxHp() const {
    return maxHp_;
}

int Unit::hp() const {
    return hp_;
}

double Unit::dfs() const {
    return dfs_;
}

bool Unit::alive() const {
    return alive_;
}

bool Unit::isPlayer() const {
    return side_ == Side::PLAYER;
}

bool Unit::isEnemy() const {
    return side_ == Side::ENEMY;
}

bool Unit::hasUltimate() const {
    return hasUltimate_;
}

bool Unit::canUseUltimate() const {
    return hasUltimate_ && ultReady_;
}

void Unit::setUltReady(bool ready) {
    ultReady_ = ready;
}

void Unit::setId(int id) {
    id_ = id;
}

void Unit::setPosition(int position) {
    position_ = position;
}

void Unit::setAlive(bool alive) {
    alive_ = alive;
}

void Unit::setHp(int hp) {
    hp_ = hp;
    if (hp_ < 0) {
        hp_ = 0;
    }
    if (hp_ > maxHp_) {
        hp_ = maxHp_;
    }
}

void Unit::takeDamage(int damage) {
    if (damage <= 0) {
        return;
    }
    setHp(hp_ - damage);
}

void Unit::heal(int amount) {
    if (amount <= 0) {
        return;
    }
    setHp(hp_ + amount);
}

void Unit::scaleStats(double atkMultiplier, double hpMultiplier) {
    if (atkMultiplier <= 0.0) {
        atkMultiplier = 1.0;
    }
    if (hpMultiplier <= 0.0) {
        hpMultiplier = 1.0;
    }
    atk_ = static_cast<int>(std::floor(static_cast<double>(atk_) * atkMultiplier));
    maxHp_ = static_cast<int>(std::floor(static_cast<double>(maxHp_) * hpMultiplier));
    if (atk_ < 1) {
        atk_ = 1;
    }
    if (maxHp_ < 1) {
        maxHp_ = 1;
    }
    hp_ = maxHp_;
}

bool Unit::skillReady(int round) const {
    return round >= skillReadyRound_;
}

void Unit::markSkillUsed(int round) {
    skillReadyRound_ = round + 3;
}

void Unit::resetSkillCooldown() {
    skillReadyRound_ = 0;
}

void Unit::addStatus(std::unique_ptr<StatusEffect> status) {
    if (!status) {
        return;
    }
    StatusType type = status->type();
    removeStatus(type);
    statuses_.push_back(std::move(status));
}

bool Unit::hasStatus(StatusType type) const {
    for (std::size_t i = 0; i < statuses_.size(); ++i) {
        if (statuses_[i]->type() == type) {
            return true;
        }
    }
    return false;
}

StatusEffect* Unit::getStatus(StatusType type) {
    for (std::size_t i = 0; i < statuses_.size(); ++i) {
        if (statuses_[i]->type() == type) {
            return statuses_[i].get();
        }
    }
    return nullptr;
}

void Unit::removeStatus(StatusType type) {
    statuses_.erase(
        std::remove_if(statuses_.begin(), statuses_.end(),
                       [type](const std::unique_ptr<StatusEffect>& status) {
                           return status->type() == type;
                       }),
        statuses_.end());
}

void Unit::clearStatuses() {
    statuses_.clear();
}

void Unit::cleanupStatuses() {
    statuses_.erase(
        std::remove_if(statuses_.begin(), statuses_.end(),
                       [](const std::unique_ptr<StatusEffect>& status) {
                           return status->expired();
                       }),
        statuses_.end());
}

std::string Unit::statusText() const {
    if (statuses_.empty()) {
        return "—";
    }
    std::string result;
    for (std::size_t i = 0; i < statuses_.size(); ++i) {
        if (i > 0) {
            result += " ";
        }
        result += statuses_[i]->name();
        if (statuses_[i]->roundsLeft() > 1) {
            result += "(" + std::to_string(statuses_[i]->roundsLeft()) + ")";
        }
    }
    return result;
}

bool Unit::hasAscendPriority(int round) const {
    for (std::size_t i = 0; i < statuses_.size(); ++i) {
        if (statuses_[i]->type() == StatusType::ASCEND &&
            statuses_[i]->grantsPriority(round)) {
            return true;
        }
    }
    return false;
}

void Unit::onTurnStart(Battle& battle) {
    for (std::size_t i = 0; i < statuses_.size(); ++i) {
        statuses_[i]->onTurnStart(*this, battle);
    }
    cleanupStatuses();
}

void Unit::onTurnEnd(Battle& battle) {
    for (std::size_t i = 0; i < statuses_.size(); ++i) {
        statuses_[i]->onTurnEnd(*this, battle);
    }
    cleanupStatuses();
}

void Unit::onActionEnd(Battle& battle) {
    for (std::size_t i = 0; i < statuses_.size(); ++i) {
        statuses_[i]->onActionEnd(*this, battle);
    }
    cleanupStatuses();
}

void Unit::onRoundStart(Battle& battle) {
    for (std::size_t i = 0; i < statuses_.size(); ++i) {
        statuses_[i]->onRoundStart(*this, battle);
    }
    cleanupStatuses();
}

int Unit::modifyOutgoing(int damage, Battle& battle) {
    int result = damage;
    for (std::size_t i = 0; i < statuses_.size(); ++i) {
        result = statuses_[i]->modifyOutgoing(result, *this, battle);
    }
    return result;
}

int Unit::modifyIncoming(int damage, Battle& battle) {
    int result = damage;
    for (std::size_t i = 0; i < statuses_.size(); ++i) {
        result = statuses_[i]->modifyIncoming(result, *this, battle);
    }
    return result;
}

void Unit::onEvent(CharacterEvent event, Battle& battle, Unit* source) {
    (void)event;
    (void)battle;
    (void)source;
}

void Unit::onUltUsed() {
    ultReady_ = false;
}

bool Unit::onLethal(Battle& battle) {
    (void)battle;
    return false;
}

bool Unit::isBoss() const {
    return false;
}

std::string Unit::ultDescription() const {
    return "";
}
