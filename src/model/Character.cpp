#include "Character.hpp"

#include "../battle/Battle.hpp"
#include "../battle/SkillResolver.hpp"
#include "../data/Balance.hpp"

#include <algorithm>
#include <cmath>

Character::Character(const std::string& id, const std::string& name, Element element,
                     int baseAtk, int baseMaxHp, double baseDfs,
                     const std::string& normalName, const std::string& skillName,
                     const std::string& ultName, int ultThreshold)
    : Unit(0, name, element, Side::PLAYER, 0, baseAtk, baseMaxHp, baseDfs, true,
           normalName, skillName, ultName),
      charId_(id),
      baseAtk_(baseAtk),
      baseMaxHp_(baseMaxHp),
      baseDfs_(baseDfs),
      level_(1),
      ultGauge_(0),
      ultThreshold_(ultThreshold),
      normalStreak_(0) {
}

Character::~Character() {
}

void Character::applyLevel(int level) {
    if (level < 1) {
        level = 1;
    }
    if (level > Balance::MAX_LEVEL) {
        level = Balance::MAX_LEVEL;
    }
    level_ = level;
    atk_ = static_cast<int>(std::floor(baseAtk_ * (1.0 + Balance::GROWTH_ATK * (level - 1))));
    maxHp_ = static_cast<int>(std::floor(baseMaxHp_ * (1.0 + Balance::GROWTH_HP * (level - 1))));
    dfs_ = baseDfs_ + Balance::GROWTH_DFS * (level - 1);
    if (dfs_ > Balance::MAX_DFS) {
        dfs_ = Balance::MAX_DFS;
    }
    hp_ = maxHp_;
}

int Character::level() const {
    return level_;
}

const std::string& Character::charId() const {
    return charId_;
}

int Character::ultGauge() const {
    return ultGauge_;
}

int Character::ultThreshold() const {
    return ultThreshold_;
}

bool Character::ultReady() const {
    return ultReady_;
}

void Character::normal_atk(Battle& battle, Unit* target) {
    if (target == nullptr) {
        return;
    }
    battle.dealDamage(*this, *target, 1.0, normalName_);
}

void Character::common_tech(Battle& battle, Unit* target) {
    if (target == nullptr) {
        return;
    }
    SkillResolver::use(*this, target, battle);
}

void Character::onEvent(CharacterEvent event, Battle& battle, Unit* source) {
    (void)battle;
    (void)source;

    switch (event) {
        case CharacterEvent::ACTION:
            if (charId_ == "AdlerAsas") {
                ++ultGauge_;
                if (ultGauge_ >= ultThreshold_) {
                    ultGauge_ = ultThreshold_;
                    ultReady_ = true;
                }
            }
            break;

        case CharacterEvent::SKILL:
            if (charId_ == "Chen" || charId_ == "DawnSpring") {
                ++ultGauge_;
                if (ultGauge_ >= ultThreshold_) {
                    ultGauge_ = ultThreshold_;
                    ultReady_ = true;
                }
            }
            if (charId_ == "Algernon") {
                if (!ultReady_) {
                    normalStreak_ = 0;
                    ultGauge_ = 0;
                } else {
                    // 已满充时战技不会打断“艺术”，保持 3/3 显示。
                    ultGauge_ = ultThreshold_;
                }
            }
            break;

        case CharacterEvent::HIT:
            if (charId_ == "Winston") {
                ++ultGauge_;
                if (ultGauge_ >= ultThreshold_) {
                    ultGauge_ = ultThreshold_;
                    ultReady_ = true;
                }
            }
            break;

        case CharacterEvent::KILL:
            if (charId_ == "Sun") {
                ultGauge_ = ultThreshold_;
                ultReady_ = true;
            }
            break;

        case CharacterEvent::NORMAL_ATTACK:
            if (charId_ == "Algernon") {
                if (!ultReady_) {
                    ++normalStreak_;
                    if (normalStreak_ >= 3) {
                        normalStreak_ = 3;
                        ultGauge_ = ultThreshold_;
                        ultReady_ = true;
                    } else {
                        // 显示与实际“连续普攻次数”同步，避免面板一直是 0/3。
                        ultGauge_ = normalStreak_;
                    }
                } else {
                    // 满充后继续普攻不再增加，也不会掉到 0/3。
                    ultGauge_ = ultThreshold_;
                }
            }
            break;

        case CharacterEvent::TURN_SKIPPED:
            if (charId_ == "Algernon") {
                if (!ultReady_) {
                    normalStreak_ = 0;
                    ultGauge_ = 0;
                } else {
                    ultGauge_ = ultThreshold_;
                }
            }
            break;

        case CharacterEvent::ULTIMATE:
            break;
    }
}

void Character::onUltUsed() {
    ultGauge_ = 0;
    normalStreak_ = 0;
    ultReady_ = false;
}

std::string Character::typeId() const {
    return charId_;
}
