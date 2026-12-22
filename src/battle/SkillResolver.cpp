#include "SkillResolver.hpp"

#include "../data/Balance.hpp"
#include "../model/StatusEffect.hpp"
#include "../model/Unit.hpp"
#include "Battle.hpp"
#include "DamageCalculator.hpp"

#include <algorithm>
#include <cmath>
#include <memory>
#include <vector>

void SkillResolver::use(Unit& caster, Unit* target, Battle& battle) {
    const std::string& skillName = caster.skillName();

    switch (caster.element()) {
        case Element::WIND: {
            std::vector<Unit*> opponents = battle.livingOpponents(caster);
            if (opponents.empty()) {
                return;
            }
            int total = DamageCalculator::rawWithOutgoing(caster, Balance::WIND_SKILL_RATE, battle);
            if (total <= 0) {
                battle.logMessage(caster.name() + " 的" + skillName + " 未能造成伤害");
                return;
            }
            int each = total / static_cast<int>(opponents.size());
            if (each < 1) {
                each = 1;
            }
            for (std::size_t i = 0; i < opponents.size(); ++i) {
                battle.dealRawDamage(caster, *opponents[i], each, skillName);
            }
            break;
        }

        case Element::FIRE: {
            if (!target) {
                return;
            }
            int raw = DamageCalculator::rawWithOutgoing(caster, Balance::FIRE_SKILL_RATE, battle);
            battle.dealRawDamage(caster, *target, raw, skillName);
            if (target->alive()) {
                int burn = static_cast<int>(std::floor(target->maxHp() * Balance::BURN_MAX_HP_RATIO));
                if (burn < 1) {
                    burn = 1;
                }
                target->addStatus(std::unique_ptr<StatusEffect>(new BurnStatus(burn, caster.id())));
                battle.logMessage(target->name() + " 被施加了燃烧");
            }
            break;
        }

        case Element::ICE: {
            if (!target) {
                return;
            }
            int raw = DamageCalculator::rawWithOutgoing(caster, Balance::ICE_SKILL_RATE, battle);
            std::vector<Unit*> adjacent = battle.adjacentLiving(*target);
            battle.dealRawDamage(caster, *target, raw, skillName);
            int splashRaw = static_cast<int>(std::floor(raw * Balance::ICE_SPLASH_RATIO));
            if (splashRaw < 1 && raw > 0) {
                splashRaw = 1;
            }
            for (std::size_t i = 0; i < adjacent.size(); ++i) {
                battle.dealRawDamage(caster, *adjacent[i], splashRaw, skillName);
            }
            if (target->alive()) {
                target->addStatus(std::unique_ptr<StatusEffect>(new FreezeStatus()));
                battle.logMessage(target->name() + " 被冻结");
            }
            break;
        }

        case Element::ELECTRIC: {
            if (!target) {
                return;
            }
            battle.dealDamage(caster, *target, Balance::ELECTRIC_MAIN_RATE, skillName);
            for (int i = 0; i < Balance::ELECTRIC_RANDOM_HITS; ++i) {
                Unit* randomTarget = battle.randomLivingOpponent(caster);
                if (randomTarget != nullptr) {
                    battle.dealDamage(caster, *randomTarget, Balance::ELECTRIC_RANDOM_RATE, skillName);
                }
            }
            break;
        }

        case Element::DARK: {
            if (!target) {
                return;
            }
            int raw = DamageCalculator::rawWithOutgoing(caster, Balance::DARK_SKILL_RATE, battle);
            std::vector<Unit*> adjacent = battle.adjacentLiving(*target);
            battle.dealRawDamage(caster, *target, raw, skillName);
            int splashRaw = static_cast<int>(std::floor(raw * Balance::DARK_SPLASH_RATIO));
            if (splashRaw < 1 && raw > 0) {
                splashRaw = 1;
            }
            for (std::size_t i = 0; i < adjacent.size(); ++i) {
                battle.dealRawDamage(caster, *adjacent[i], splashRaw, skillName);
            }
            break;
        }

        case Element::LIGHT: {
            if (!target) {
                return;
            }
            battle.dealDamage(caster, *target, Balance::LIGHT_SKILL_RATE, skillName);

            std::vector<Unit*> allies = battle.livingAllies(caster);
            std::sort(allies.begin(), allies.end(), [](Unit* left, Unit* right) {
                double leftRatio = static_cast<double>(left->hp()) / static_cast<double>(left->maxHp());
                double rightRatio = static_cast<double>(right->hp()) / static_cast<double>(right->maxHp());
                if (leftRatio != rightRatio) {
                    return leftRatio < rightRatio;
                }
                return left->position() < right->position();
            });
            int healAmount = static_cast<int>(std::floor(caster.atk() * Balance::LIGHT_HEAL_RATE));
            for (std::size_t i = 0; i < allies.size() && i < 2; ++i) {
                battle.heal(*allies[i], healAmount, skillName);
            }
            break;
        }
    }
}
