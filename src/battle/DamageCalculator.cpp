#include "DamageCalculator.hpp"

#include "../model/Unit.hpp"
#include "Battle.hpp"

#include <cmath>

int DamageCalculator::rawValue(const Unit& attacker, double rate) {
    double value = static_cast<double>(attacker.atk()) * rate;
    if (value <= 0.0) {
        return 0;
    }
    return static_cast<int>(std::floor(value));
}

int DamageCalculator::rawWithOutgoing(Unit& attacker, double rate, Battle& battle) {
    int raw = rawValue(attacker, rate);
    return attacker.modifyOutgoing(raw, battle);
}

int DamageCalculator::mitigate(int raw, Unit& attacker, Unit& defender, Battle& battle, bool consume) {
    if (raw <= 0) {
        return 0;
    }
    double value = static_cast<double>(raw);
    value *= ElementRules::multiplier(attacker.element(), defender.element());
    value *= (1.0 - defender.dfs());
    int damage = static_cast<int>(std::floor(value));
    if (damage < 1) {
        damage = 1;
    }

    if (consume) {
        damage = defender.modifyIncoming(damage, battle);
        // 圣光等“被消耗即失效”的状态在本次伤害后立即清理。
        defender.cleanupStatuses();
    } else if (defender.hasStatus(StatusType::HOLY_LIGHT)) {
        damage = 0;
    }
    if (damage < 0) {
        damage = 0;
    }
    return damage;
}

int DamageCalculator::compute(Unit& attacker, Unit& defender, double rate, Battle& battle) {
    int raw = rawValue(attacker, rate);
    raw = attacker.modifyOutgoing(raw, battle);
    return mitigate(raw, attacker, defender, battle, true);
}

DamagePreview DamageCalculator::preview(Unit& attacker, Unit& defender, double rate, Battle& battle) {
    int raw = rawValue(attacker, rate);
    if (attacker.hasStatus(StatusType::DISARM)) {
        raw = 0;
    } else if (attacker.hasStatus(StatusType::ART)) {
        raw = static_cast<int>(std::floor(raw * 1.30));
    }
    int damage = mitigate(raw, attacker, defender, battle, false);
    return DamagePreview(damage, damage);
}
