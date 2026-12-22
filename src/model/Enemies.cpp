#include "Enemies.hpp"

#include "../battle/Battle.hpp"
#include "../battle/DamageCalculator.hpp"
#include "../data/Balance.hpp"

#include <algorithm>
#include <memory>
#include <vector>

namespace {

EnemySpec makeSpec(const std::string& type) {
    EnemySpec spec;
    spec.type = type;
    spec.boss = false;

    if (type == "Lion") {
        spec.name = "草原野兽";
        spec.element = Element::WIND;
        spec.atk = 75;
        spec.maxHp = 650;
        spec.dfs = 0.05;
        spec.normalName = "撕咬";
        spec.skillName = "舞爪";
    } else if (type == "Citizen") {
        spec.name = "发狂的市民";
        spec.element = Element::FIRE;
        spec.atk = 85;
        spec.maxHp = 750;
        spec.dfs = 0.05;
        spec.normalName = "甩棍";
        spec.skillName = "燃烧瓶";
    } else if (type == "Spring") {
        spec.name = "不死泉阴影";
        spec.element = Element::ELECTRIC;
        spec.atk = 120;
        spec.maxHp = 4200;
        spec.dfs = 0.15;
        spec.normalName = "波纹";
        spec.skillName = "积压";
        spec.ultName = "替死";
        spec.boss = true;
    } else if (type == "theaGuard") {
        spec.name = "戏班打手";
        spec.element = Element::ICE;
        spec.atk = 95;
        spec.maxHp = 900;
        spec.dfs = 0.08;
        spec.normalName = "牛尾刀";
        spec.skillName = "鞭笞";
    } else if (type == "boardGuard") {
        spec.name = "丹右卫兵";
        spec.element = Element::LIGHT;
        spec.atk = 100;
        spec.maxHp = 1000;
        spec.dfs = 0.10;
        spec.normalName = "射击";
        spec.skillName = "连携信仰";
    } else if (type == "nobGuard") {
        spec.name = "贵族士兵";
        spec.element = Element::DARK;
        spec.atk = 90;
        spec.maxHp = 800;
        spec.dfs = 0.08;
        spec.normalName = "贵族枪术";
        spec.skillName = "铳击";
    } else if (type == "Blossom") {
        spec.name = "布劳苏尔";
        spec.element = Element::DARK;
        spec.atk = 140;
        spec.maxHp = 8500;
        spec.dfs = 0.18;
        spec.normalName = "贵族剑术";
        spec.skillName = "污染";
        spec.ultName = "蜕变";
        spec.boss = true;
    }
    return spec;
}

} // namespace

Spring::Spring(int position)
    : Enemy(makeSpec("Spring"), position), used_(false) {
}

bool Spring::onLethal(Battle& battle) {
    if (used_ || hp() > 0) {
        return false;
    }
    used_ = true;
    heal(static_cast<int>(maxHp() * Balance::SPRING_REVIVE_RATIO));
    battle.logMessage(name() + " 发动“替死”，恢复了生命！");
    return true;
}

std::string Spring::ultDescription() const {
    return "受到致命伤害时恢复 30% 最大生命，每场战斗一次，不消耗行动";
}

Blossom::Blossom(int position)
    : Enemy(makeSpec("Blossom"), position), blossomSkills_(0), blossomUltUsed_(false) {
}

void Blossom::fini_tech(Battle& battle, Unit* target) {
    (void)target;
    battle.logMessage(name() + " 发动" + ultName() + "！");

    int current = battle.countEnemiesOfType("nobGuard");
    int summon = Balance::BLOSSOM_SUMMON_COUNT;
    if (current + summon > Balance::BLOSSOM_MAX_GUARDS) {
        summon = Balance::BLOSSOM_MAX_GUARDS - current;
    }
    for (int i = 0; i < summon; ++i) {
        int position = battle.nextEnemyPosition();
        battle.addEnemy(EnemyFactory::create("nobGuard", position));
        battle.logMessage("贵族士兵加入战场");
    }

    int raw = DamageCalculator::rawWithOutgoing(*this, Balance::BLOSSOM_ULT_RATE, battle);
    std::vector<Unit*> players = battle.livingOpponents(*this);
    for (std::size_t i = 0; i < players.size(); ++i) {
        battle.dealRawDamage(*this, *players[i], raw, ultName());
    }

    blossomSkills_ = 0;
    blossomUltUsed_ = true;
}

bool Blossom::canUseUltimate() const {
    if (blossomUltUsed_ || !alive()) {
        return false;
    }
    if (hp() * 10 >= maxHp() * 6) {
        return false;
    }
    return blossomSkills_ >= 2;
}

void Blossom::onSkillUsed() {
    ++blossomSkills_;
}

std::string Blossom::ultDescription() const {
    return "生命低于 60% 且释放过两次战技后，召唤 3 个贵族士兵（最多 5 个）并造成全体高额伤害";
}

std::unique_ptr<Enemy> EnemyFactory::create(const std::string& type, int position) {
    if (type == "Spring") {
        return std::unique_ptr<Enemy>(new Spring(position));
    }
    if (type == "Blossom") {
        return std::unique_ptr<Enemy>(new Blossom(position));
    }
    return std::unique_ptr<Enemy>(new Enemy(makeSpec(type), position));
}

std::vector<std::string> EnemyFactory::allTypes() {
    std::vector<std::string> types;
    types.push_back("Lion");
    types.push_back("Citizen");
    types.push_back("Spring");
    types.push_back("theaGuard");
    types.push_back("boardGuard");
    types.push_back("nobGuard");
    types.push_back("Blossom");
    return types;
}

std::string EnemyFactory::displayName(const std::string& type) {
    return makeSpec(type).name;
}

Element EnemyFactory::elementOf(const std::string& type) {
    return makeSpec(type).element;
}
