#include "EnemyAI.hpp"

#include "../model/Enemy.hpp"
#include "Battle.hpp"

Action EnemyAI::decide(Enemy& self, Battle& battle) {
    if (self.canUseUltimate()) {
        return Action(ActionType::ULTIMATE, nullptr);
    }

    if (self.skillReady(battle.round())) {
        if (self.scheduledSkillRound() < 0) {
            self.planSkill(battle.round(), battle.rng());
        }
        if (battle.round() >= self.scheduledSkillRound()) {
            Unit* target = battle.randomLivingOpponent(self);
            if (target != nullptr) {
                self.markSkillUsed(battle.round());
                self.onSkillUsed();
                self.setScheduledSkillRound(-1);
                return Action(ActionType::SKILL, target);
            }
        }
    }

    Unit* target = battle.randomLivingOpponent(self);
    return Action(ActionType::NORMAL, target);
}
