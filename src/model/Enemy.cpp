#include "Enemy.hpp"

#include "../battle/Battle.hpp"
#include "../battle/SkillResolver.hpp"
#include "../core/Rng.hpp"

Enemy::Enemy(const EnemySpec& spec, int position)
    : Unit(0, spec.name, spec.element, Side::ENEMY, position, spec.atk, spec.maxHp, spec.dfs,
           spec.boss, spec.normalName, spec.skillName, spec.ultName),
      enemyId_(spec.type),
      boss_(spec.boss),
      skillsUsed_(0),
      ultUsed_(false),
      scheduledSkillRound_(-1) {
}

Enemy::~Enemy() {
}

const std::string& Enemy::enemyId() const {
    return enemyId_;
}

int Enemy::skillsUsed() const {
    return skillsUsed_;
}

int Enemy::scheduledSkillRound() const {
    return scheduledSkillRound_;
}

void Enemy::normal_atk(Battle& battle, Unit* target) {
    if (target == nullptr) {
        return;
    }
    battle.dealDamage(*this, *target, 1.0, normalName_);
}

void Enemy::common_tech(Battle& battle, Unit* target) {
    if (target == nullptr) {
        return;
    }
    SkillResolver::use(*this, target, battle);
}

void Enemy::fini_tech(Battle& battle, Unit* target) {
    (void)battle;
    (void)target;
}

bool Enemy::isBoss() const {
    return boss_;
}

bool Enemy::canUseUltimate() const {
    return false;
}

void Enemy::onSkillUsed() {
    ++skillsUsed_;
}

std::string Enemy::typeId() const {
    return enemyId_;
}

void Enemy::planSkill(int round, Rng& rng) {
    if (scheduledSkillRound_ < 0) {
        scheduledSkillRound_ = round + rng.range(0, 2);
    }
}

void Enemy::setScheduledSkillRound(int round) {
    scheduledSkillRound_ = round;
}
