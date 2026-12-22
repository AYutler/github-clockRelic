#include "Characters.hpp"

#include "../battle/Battle.hpp"
#include "../battle/DamageCalculator.hpp"
#include "../data/Balance.hpp"
#include "StatusEffect.hpp"

#include <memory>
#include <vector>

AdlerAsas::AdlerAsas()
    : Character("AdlerAsas", "阿德勒·阿萨斯", Element::DARK, 110, 1150, 0.12,
                "古堡剑术", "冥顽不灵", "空间湮灭", 3) {
}

void AdlerAsas::fini_tech(Battle& battle, Unit* target) {
    (void)target;
    battle.logMessage(name() + " 发动" + ultName() + "！");
    int raw = DamageCalculator::rawWithOutgoing(*this, Balance::ADLER_ULT_RATE, battle);
    std::vector<Unit*> opponents = battle.livingOpponents(*this);
    for (std::size_t i = 0; i < opponents.size(); ++i) {
        battle.dealRawDamage(*this, *opponents[i], raw, ultName());
    }
}

std::string AdlerAsas::ultDescription() const {
    return "对场上所有敌人造成一次较高伤害";
}

Chen::Chen()
    : Character("Chen", "陈威", Element::WIND, 100, 1000, 0.10,
                "高阶风团", "龙卷风", "涡轮", 1) {
}

void Chen::fini_tech(Battle& battle, Unit* target) {
    if (target == nullptr) {
        return;
    }
    target->addStatus(std::unique_ptr<StatusEffect>(new AscendStatus(battle.round() + 1)));
    battle.logMessage(name() + " 发动" + ultName() + "！" + target->name() + " 获得“升腾”");
}

std::string Chen::ultDescription() const {
    return "指定我方一名角色，使其下回合第一个行动";
}

DawnSpring::DawnSpring()
    : Character("DawnSpring", "王黎", Element::LIGHT, 95, 1100, 0.12,
                "教会剑术", "你需要再加把劲", "灵魂升华", 2) {
}

void DawnSpring::fini_tech(Battle& battle, Unit* target) {
    if (target == nullptr) {
        return;
    }
    target->addStatus(std::unique_ptr<StatusEffect>(new HolyLightStatus()));
    battle.logMessage(name() + " 发动" + ultName() + "！" + target->name() + " 获得“圣光”");
}

std::string DawnSpring::ultDescription() const {
    return "指定我方一名角色，使其下一回合免疫一次攻击";
}

Winston::Winston()
    : Character("Winston", "邱翼", Element::ICE, 105, 1080, 0.14,
                "戏班枪术", "冰魄", "封冻", 3) {
}

void Winston::fini_tech(Battle& battle, Unit* target) {
    if (target == nullptr) {
        return;
    }
    target->addStatus(std::unique_ptr<StatusEffect>(new DisarmStatus()));
    battle.logMessage(name() + " 发动" + ultName() + "！" + target->name() + " 被“缴械”");
}

std::string Winston::ultDescription() const {
    return "指定一名敌人，使其下回合攻击无法造成伤害";
}

Sun::Sun()
    : Character("Sun", "柳日成", Element::ELECTRIC, 118, 950, 0.08,
                "白头射术", "归化", "精神定罪", 1) {
}

void Sun::fini_tech(Battle& battle, Unit* target) {
    if (target == nullptr) {
        return;
    }
    target->addStatus(std::unique_ptr<StatusEffect>(new ThoughtCrimeStatus()));
    battle.logMessage(name() + " 发动" + ultName() + "！" + target->name() + " 被“思想罪”");
}

std::string Sun::ultDescription() const {
    return "指定一名敌人，使其下回合行动时对相邻单位造成伤害";
}

Algernon::Algernon()
    : Character("Algernon", "徐缥", Element::FIRE, 112, 1020, 0.10,
                "维城杖术", "燃烧薪火", "艺术鼓舞", 3) {
}

void Algernon::fini_tech(Battle& battle, Unit* target) {
    (void)target;
    battle.logMessage(name() + " 发动" + ultName() + "！");
    std::vector<Unit*> allies = battle.livingAllies(*this);
    for (std::size_t i = 0; i < allies.size(); ++i) {
        allies[i]->addStatus(std::unique_ptr<StatusEffect>(new ArtStatus(battle.round() + 1)));
    }
}

std::string Algernon::ultDescription() const {
    return "使我方全体角色当前回合和下回合攻击力提升";
}

std::unique_ptr<Character> CharacterFactory::create(const std::string& id) {
    if (id == "AdlerAsas") {
        return std::unique_ptr<Character>(new AdlerAsas());
    }
    if (id == "Chen") {
        return std::unique_ptr<Character>(new Chen());
    }
    if (id == "DawnSpring") {
        return std::unique_ptr<Character>(new DawnSpring());
    }
    if (id == "Winston") {
        return std::unique_ptr<Character>(new Winston());
    }
    if (id == "Sun") {
        return std::unique_ptr<Character>(new Sun());
    }
    if (id == "Algernon") {
        return std::unique_ptr<Character>(new Algernon());
    }
    return std::unique_ptr<Character>();
}

std::vector<std::string> CharacterFactory::allIds() {
    std::vector<std::string> ids;
    ids.push_back("AdlerAsas");
    ids.push_back("Chen");
    ids.push_back("DawnSpring");
    ids.push_back("Winston");
    ids.push_back("Sun");
    ids.push_back("Algernon");
    return ids;
}

std::string CharacterFactory::displayName(const std::string& id) {
    if (id == "AdlerAsas") {
        return "阿德勒·阿萨斯";
    }
    if (id == "Chen") {
        return "陈威";
    }
    if (id == "DawnSpring") {
        return "王黎";
    }
    if (id == "Winston") {
        return "邱翼";
    }
    if (id == "Sun") {
        return "柳日成";
    }
    if (id == "Algernon") {
        return "徐缥";
    }
    return id;
}

Element CharacterFactory::elementOf(const std::string& id) {
    if (id == "AdlerAsas") {
        return Element::DARK;
    }
    if (id == "Chen") {
        return Element::WIND;
    }
    if (id == "DawnSpring") {
        return Element::LIGHT;
    }
    if (id == "Winston") {
        return Element::ICE;
    }
    if (id == "Sun") {
        return Element::ELECTRIC;
    }
    if (id == "Algernon") {
        return Element::FIRE;
    }
    return Element::WIND;
}
