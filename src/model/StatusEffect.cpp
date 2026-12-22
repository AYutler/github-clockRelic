#include "StatusEffect.hpp"

#include "Unit.hpp"
#include "../battle/Battle.hpp"

#include <cmath>

StatusEffect::StatusEffect(StatusType type, int rounds) : type_(type), roundsLeft_(rounds) {
}

StatusEffect::~StatusEffect() {
}

StatusType StatusEffect::type() const {
    return type_;
}

int StatusEffect::roundsLeft() const {
    return roundsLeft_;
}

void StatusEffect::setRoundsLeft(int rounds) {
    roundsLeft_ = rounds;
}

void StatusEffect::onTurnStart(Unit& owner, Battle& battle) {
    (void)owner;
    (void)battle;
}

void StatusEffect::onTurnEnd(Unit& owner, Battle& battle) {
    (void)owner;
    (void)battle;
    --roundsLeft_;
}

void StatusEffect::onActionEnd(Unit& owner, Battle& battle) {
    (void)owner;
    (void)battle;
}

void StatusEffect::onRoundStart(Unit& owner, Battle& battle) {
    (void)owner;
    (void)battle;
}

int StatusEffect::modifyOutgoing(int damage, Unit& owner, Battle& battle) {
    (void)owner;
    (void)battle;
    return damage;
}

int StatusEffect::modifyIncoming(int damage, Unit& owner, Battle& battle) {
    (void)owner;
    (void)battle;
    return damage;
}

bool StatusEffect::grantsPriority(int round) const {
    (void)round;
    return false;
}

bool StatusEffect::expired() const {
    return roundsLeft_ <= 0;
}

// ---------------------------------------------------------------------------

BurnStatus::BurnStatus(int damagePerTurn, int sourceId)
    : StatusEffect(StatusType::BURN, 2), damagePerTurn_(damagePerTurn), sourceId_(sourceId) {
}

std::string BurnStatus::name() const {
    return "燃烧";
}

std::string BurnStatus::description() const {
    return "每回合行动前受到 " + std::to_string(damagePerTurn_) + " 点伤害";
}

void BurnStatus::onTurnStart(Unit& owner, Battle& battle) {
    battle.dealIndirectDamage(owner, damagePerTurn_, sourceId_, name());
}

FreezeStatus::FreezeStatus() : StatusEffect(StatusType::FREEZE, 1) {
}

std::string FreezeStatus::name() const {
    return "冻结";
}

std::string FreezeStatus::description() const {
    return "跳过下一次行动";
}

AscendStatus::AscendStatus(int targetRound)
    : StatusEffect(StatusType::ASCEND, 2), targetRound_(targetRound) {
}

std::string AscendStatus::name() const {
    return "升腾";
}

std::string AscendStatus::description() const {
    return "下回合第一个行动";
}

bool AscendStatus::grantsPriority(int round) const {
    return round >= targetRound_;
}

void AscendStatus::onTurnEnd(Unit& owner, Battle& battle) {
    (void)owner;
    // 当前回合结束时还不该消耗；到达目标回合后才失效。
    if (battle.round() >= targetRound_) {
        roundsLeft_ = 0;
    }
}

void AscendStatus::onActionEnd(Unit& owner, Battle& battle) {
    (void)owner;
    // 关键：陈威释放大招的当前回合，目标即使先行动过，也不能消耗“升腾”。
    if (battle.round() >= targetRound_) {
        roundsLeft_ = 0;
    }
}

HolyLightStatus::HolyLightStatus() : StatusEffect(StatusType::HOLY_LIGHT, 3), used_(false) {
}

std::string HolyLightStatus::name() const {
    return "圣光";
}

std::string HolyLightStatus::description() const {
    return "3 个自己的回合内免疫一次伤害";
}

int HolyLightStatus::modifyIncoming(int damage, Unit& owner, Battle& battle) {
    (void)owner;
    (void)battle;
    if (!used_) {
        used_ = true;
        roundsLeft_ = 0;
        return 0;
    }
    return damage;
}

bool HolyLightStatus::expired() const {
    return used_ || roundsLeft_ <= 0;
}

DisarmStatus::DisarmStatus() : StatusEffect(StatusType::DISARM, 1) {
}

std::string DisarmStatus::name() const {
    return "缴械";
}

std::string DisarmStatus::description() const {
    return "下一次行动造成 0 伤害";
}

int DisarmStatus::modifyOutgoing(int damage, Unit& owner, Battle& battle) {
    (void)damage;
    (void)owner;
    (void)battle;
    return 0;
}

void DisarmStatus::onTurnEnd(Unit& owner, Battle& battle) {
    (void)owner;
    (void)battle;
}

void DisarmStatus::onActionEnd(Unit& owner, Battle& battle) {
    (void)owner;
    (void)battle;
    roundsLeft_ = 0;
}

ThoughtCrimeStatus::ThoughtCrimeStatus() : StatusEffect(StatusType::THOUGHT_CRIME, 1) {
}

std::string ThoughtCrimeStatus::name() const {
    return "思想罪";
}

std::string ThoughtCrimeStatus::description() const {
    return "行动时对相邻友军造成伤害";
}

void ThoughtCrimeStatus::onTurnEnd(Unit& owner, Battle& battle) {
    (void)owner;
    (void)battle;
}

ArtStatus::ArtStatus(int expireRound) : StatusEffect(StatusType::ART, 2), expireRound_(expireRound) {
}

std::string ArtStatus::name() const {
    return "艺术";
}

std::string ArtStatus::description() const {
    return "攻击力提升 30%";
}

int ArtStatus::modifyOutgoing(int damage, Unit& owner, Battle& battle) {
    (void)owner;
    if (battle.round() <= expireRound_) {
        return static_cast<int>(std::floor(damage * 1.3));
    }
    return damage;
}

void ArtStatus::onRoundStart(Unit& owner, Battle& battle) {
    (void)owner;
    if (battle.round() > expireRound_) {
        roundsLeft_ = 0;
    }
}
