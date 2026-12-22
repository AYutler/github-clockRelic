#include "SelfTest.hpp"

#include "../battle/Battle.hpp"
#include "../battle/DamageCalculator.hpp"
#include "../battle/TurnManager.hpp"
#include "../core/Rng.hpp"
#include "../core/TextUtil.hpp"
#include "../game/LevelManager.hpp"
#include "../game/Roster.hpp"
#include "../game/SaveManager.hpp"
#include "../model/Character.hpp"
#include "../model/Characters.hpp"
#include "../model/ElementRules.hpp"
#include "../model/Enemies.hpp"
#include "../model/Enemy.hpp"
#include "../model/StatusEffect.hpp"
#include "../model/Unit.hpp"

#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <memory>
#include <set>
#include <string>
#include <vector>

namespace {

int g_checks = 0;
int g_failures = 0;

void check(bool condition, const std::string& name) {
    ++g_checks;
    if (condition) {
        std::cout << "[PASS] " << name << "\n";
    } else {
        ++g_failures;
        std::cout << "[FAIL] " << name << "\n";
    }
}

void testElementMatrix() {
    check(std::fabs(ElementRules::multiplier(Element::WIND, Element::DARK) - 1.0) < 0.0001, "风对暗倍率为 1");
    check(std::fabs(ElementRules::multiplier(Element::DARK, Element::LIGHT) - 1.6) < 0.0001, "暗对光倍率为 1.6");
    check(std::fabs(ElementRules::multiplier(Element::LIGHT, Element::DARK) - 2.0) < 0.0001, "光对暗倍率为 2.0");
    check(std::fabs(ElementRules::multiplier(Element::FIRE, Element::ELECTRIC) - 1.25) < 0.0001, "火对电倍率为 1.25");
    check(std::fabs(ElementRules::multiplier(Element::FIRE, Element::ICE) - 0.8) < 0.0001, "火对冰倍率为 0.8");
    check(ElementRules::priority(Element::WIND) < ElementRules::priority(Element::DARK), "风优先于暗");
}

void testTextUtil() {
    check(TextUtil::displayWidth("中文") == 4, "中文显示宽度为 4");
    check(TextUtil::displayWidth("abc") == 3, "英文显示宽度为 3");
    check(TextUtil::displayWidth(TextUtil::padRight("中", 4)) == 4, "中文右填充宽度正确");
    int value = 0;
    check(TextUtil::parseInt("12", value) && value == 12, "parseInt 解析 12");
    check(!TextUtil::parseInt("12a", value), "parseInt 拒绝 12a");
    check(!TextUtil::parseInt("", value), "parseInt 拒绝空串");
}

void testDamage() {
    Roster roster;
    LevelManager levels;
    const LevelDef* level = levels.find("1-1");
    Rng rng(1);
    Battle battle(roster, *level, rng, true, nullptr, nullptr, false);

    std::unique_ptr<Enemy> lion = EnemyFactory::create("Lion", 1);
    Unit& adler = *battle.players()[0];
    int damage = DamageCalculator::compute(adler, *lion, 1.0, battle);
    // 110 * 1.0 * 1.25（暗克风以外？暗对风 1.25） * (1 - 0.05) = 130.625 -> 130
    check(damage == 130, "伤害公式取整为 130");
    check(damage > 0, "伤害为正数");
}

void testTurnOrder() {
    std::unique_ptr<Character> chen = CharacterFactory::create("Chen");
    std::unique_ptr<Character> adler = CharacterFactory::create("AdlerAsas");
    std::unique_ptr<Enemy> lion = EnemyFactory::create("Lion", 1);
    check(chen != nullptr && adler != nullptr && lion != nullptr, "创建测试单位");

    std::vector<Unit*> units;
    units.push_back(adler.get());
    units.push_back(lion.get());
    units.push_back(chen.get());
    std::vector<Unit*> order = TurnManager::buildOrder(units, 1);
    check(order.size() == 3, "行动队列包含 3 个单位");
    check(order[0] == chen.get(), "风属性陈威先于暗属性阿德勒");
}

void testStatus() {
    std::unique_ptr<Character> adler = CharacterFactory::create("AdlerAsas");
    adler->addStatus(std::unique_ptr<StatusEffect>(new FreezeStatus()));
    check(adler->hasStatus(StatusType::FREEZE), "冻结状态已添加");
    check(adler->statusText().find("冻结") != std::string::npos, "状态文本包含冻结");
    adler->removeStatus(StatusType::FREEZE);
    check(!adler->hasStatus(StatusType::FREEZE), "冻结状态已移除");
}

void testHolyLight() {
    Roster roster;
    LevelManager levels;
    const LevelDef* level = levels.find("1-1");
    Rng rng(1);
    Battle battle(roster, *level, rng, true, nullptr, nullptr, false);

    std::unique_ptr<Character> adler = CharacterFactory::create("AdlerAsas");
    adler->addStatus(std::unique_ptr<StatusEffect>(new HolyLightStatus()));
    check(adler->modifyIncoming(100, battle) == 0, "圣光免疫第一次伤害");
    check(adler->modifyIncoming(100, battle) == 100, "圣光只免疫一次伤害");
    adler->cleanupStatuses();
    check(!adler->hasStatus(StatusType::HOLY_LIGHT), "圣光使用后清除");

    std::unique_ptr<Character> chen = CharacterFactory::create("Chen");
    chen->addStatus(std::unique_ptr<StatusEffect>(new HolyLightStatus()));
    chen->onTurnEnd(battle);
    chen->onTurnEnd(battle);
    bool existsAfterTwo = chen->hasStatus(StatusType::HOLY_LIGHT);
    chen->onTurnEnd(battle);
    bool goneAfterThree = !chen->hasStatus(StatusType::HOLY_LIGHT);
    check(existsAfterTwo && goneAfterThree, "圣光三回合后自动消失");
}

void testCooldown() {    std::unique_ptr<Character> adler = CharacterFactory::create("AdlerAsas");
    adler->markSkillUsed(1);
    check(!adler->skillReady(2), "战技 T+1 仍在冷却");
    check(!adler->skillReady(3), "战技 T+2 仍在冷却");
    check(adler->skillReady(4), "战技 T+3 恢复可用");
}

void testLethalBoundary() {
    std::unique_ptr<Character> adler = CharacterFactory::create("AdlerAsas");
    adler->setHp(100);
    adler->takeDamage(100);
    check(adler->hp() == 0, "伤害恰好等于 HP 时生命归零");
    adler->takeDamage(50);
    check(adler->hp() == 0, "生命不会变为负数");
}

void testUltGauge() {
    Roster roster;
    LevelManager levels;
    const LevelDef* level = levels.find("1-1");
    Rng rng(1);
    Battle battle(roster, *level, rng, true, nullptr, nullptr, false);

    std::unique_ptr<Character> adler = CharacterFactory::create("AdlerAsas");
    for (int i = 0; i < 3; ++i) {
        adler->onEvent(CharacterEvent::ACTION, battle);
    }
    check(adler->canUseUltimate(), "累计 3 次行动后大招就绪");
    adler->onUltUsed();
    check(!adler->canUseUltimate(), "大招释放后充能重置");
}

void testCorruptSave() {
    const std::string path = "sample_data/selftest_bad.txt";
    std::ofstream output(path.c_str());
    output << "version=abc\n";
    output.close();

    SaveData data;
    std::string error;
    check(!SaveManager::loadFile(path, data, error), "损坏存档被拒绝");
    std::remove(path.c_str());
}

void testSpringRevive() {
    Roster roster;
    LevelManager levels;
    const LevelDef* level = levels.find("1-4");
    Rng rng(1);
    Battle battle(roster, *level, rng, true, nullptr, nullptr, false);

    Spring spring(1);
    spring.setHp(0);
    check(spring.onLethal(battle), "Spring 受到致命伤害时触发替死");
    check(spring.hp() > 0, "替死后恢复生命");
    spring.setHp(0);
    check(!spring.onLethal(battle), "替死每场只触发一次");
}

void testNobGuardCap() {
    Roster roster;
    LevelManager levels;
    const LevelDef* level = levels.find("3-4");
    Rng rng(1);
    Battle battle(roster, *level, rng, true, nullptr, nullptr, false);

    Blossom blossom(1);
    blossom.fini_tech(battle, nullptr);
    blossom.fini_tech(battle, nullptr);
    check(battle.countEnemiesOfType("nobGuard") == 5, "贵族士兵数量上限为 5");
    blossom.fini_tech(battle, nullptr);
    check(battle.countEnemiesOfType("nobGuard") == 5, "达到上限后不再召唤");
}

void testWave() {
    Roster roster;
    std::vector<std::string> ids = CharacterFactory::allIds();
    for (std::size_t i = 0; i < ids.size(); ++i) {
        roster.join(ids[i]);
    }
    std::vector<std::string> team;
    team.push_back("AdlerAsas");
    team.push_back("Chen");
    team.push_back("DawnSpring");
    roster.setTeam(team);
    for (std::size_t i = 0; i < ids.size(); ++i) {
        roster.setLevel(ids[i], 12);
    }

    LevelManager levels;
    const LevelDef* level = levels.find("2-3");
    Rng rng(5);
    Battle battle(roster, *level, rng, true, nullptr, nullptr, false);
    BattleResult result = battle.run();
    check(result == BattleResult::VICTORY, "2-3 两波自动战斗胜利");

    bool foundWave = false;
    const std::vector<std::string>& log = battle.log();
    for (std::size_t i = 0; i < log.size(); ++i) {
        if (log[i].find("第二波") != std::string::npos) {
            foundWave = true;
        }
    }
    check(foundWave, "2-3 日志出现第二波");
}

void testAscendTiming() {
    Roster roster;
    LevelManager levels;
    const LevelDef* level = levels.find("1-1");
    Rng rng(1);
    Battle battle(roster, *level, rng, true, nullptr, nullptr, false);

    Unit* adler = battle.players()[0].get();
    Unit* chen = battle.players()[1].get();
    chen->fini_tech(battle, adler);

    check(adler->hasStatus(StatusType::ASCEND), "陈威大招施加升腾");
    adler->onActionEnd(battle); // 当前回合阿德勒后续行动，不应消耗升腾
    check(adler->hasStatus(StatusType::ASCEND), "当前回合行动不消耗升腾");

    std::vector<Unit*> nextOrder = battle.nextRoundOrder();
    check(!nextOrder.empty() && nextOrder[0] == adler, "升腾目标在下一回合第一个行动");

    adler->addStatus(std::unique_ptr<StatusEffect>(new AscendStatus(1)));
    adler->onActionEnd(battle);
    check(!adler->hasStatus(StatusType::ASCEND), "到达目标回合行动后消耗升腾");
}

void testAlgernonGauge() {
    Roster roster;
    LevelManager levels;
    const LevelDef* level = levels.find("1-1");
    Rng rng(1);
    Battle battle(roster, *level, rng, true, nullptr, nullptr, false);

    std::unique_ptr<Character> algernon = CharacterFactory::create("Algernon");
    algernon->onEvent(CharacterEvent::NORMAL_ATTACK, battle);
    bool first = algernon->ultGauge() == 1;
    algernon->onEvent(CharacterEvent::NORMAL_ATTACK, battle);
    bool second = algernon->ultGauge() == 2;
    algernon->onEvent(CharacterEvent::NORMAL_ATTACK, battle);
    bool third = algernon->ultGauge() == 3 && algernon->canUseUltimate();
    check(first && second && third, "徐缥普攻充能显示 1/3→2/3→3/3");

    std::unique_ptr<Character> resetter = CharacterFactory::create("Algernon");
    resetter->onEvent(CharacterEvent::NORMAL_ATTACK, battle);
    resetter->onEvent(CharacterEvent::SKILL, battle);
    check(resetter->ultGauge() == 0 && !resetter->canUseUltimate(), "徐缥未满充时战技清零");

    std::unique_ptr<Character> holder = CharacterFactory::create("Algernon");
    for (int i = 0; i < 3; ++i) {
        holder->onEvent(CharacterEvent::NORMAL_ATTACK, battle);
    }
    holder->onEvent(CharacterEvent::SKILL, battle);
    bool heldAfterSkill = holder->ultGauge() == 3 && holder->canUseUltimate();
    holder->onEvent(CharacterEvent::NORMAL_ATTACK, battle);
    bool heldAfterNormal = holder->ultGauge() == 3;
    holder->onUltUsed();
    bool resetAfterUlt = holder->ultGauge() == 0 && !holder->canUseUltimate();
    check(heldAfterSkill && heldAfterNormal && resetAfterUlt,
          "徐缥满充后战技/普攻不打断，释放后清零");
}

void testGrowth() {
    Roster roster;
    check(roster.levelOf("AdlerAsas") == 1, "初始等级为 1");
    roster.growParticipants();
    check(roster.levelOf("AdlerAsas") == 2, "通关后升到 2 级");
    check(roster.levelOf("Chen") == 2, "参战角色陈威升到 2 级");

    roster.setLevel("AdlerAsas", 30);
    roster.growParticipants();
    check(roster.levelOf("AdlerAsas") == 30, "等级上限为 30");

    std::vector<std::unique_ptr<Character>> team = roster.createBattleTeam();
    check(team.size() == 2, "战斗队伍有 2 人");
    check(team[0]->maxHp() > 1150, "30 级生命高于基础值");
}

void testSaveLoad() {
    SaveData data;
    data.cleared.insert("1-1");
    data.team.push_back("AdlerAsas");
    data.team.push_back("Chen");
    data.levels["AdlerAsas"] = 5;
    data.levels["Chen"] = 3;

    std::string error;
    bool saved = SaveManager::saveFile("sample_data/selftest_save.txt", data, error);
    check(saved, "存档写入成功：" + error);

    SaveData loaded;
    bool ok = SaveManager::loadFile("sample_data/selftest_save.txt", loaded, error);
    check(ok, "存档读取成功：" + error);
    check(loaded.cleared.count("1-1") == 1, "读档后通关记录一致");
    check(loaded.levels["AdlerAsas"] == 5, "读档后等级一致");
    check(loaded.team.size() == 2, "读档后队伍一致");

    std::remove("sample_data/selftest_save.txt");
    std::remove("sample_data/selftest_save.txt.tmp");
}

void testLevelUnlock() {
    LevelManager levels;
    std::set<std::string> cleared;
    check(levels.isUnlocked("1-1", cleared), "1-1 默认解锁");
    check(!levels.isUnlocked("1-2", cleared), "未通关 1-1 时 1-2 锁定");
    cleared.insert("1-1");
    check(levels.isUnlocked("1-2", cleared), "通关 1-1 后 1-2 解锁");
    check(!levels.isUnlocked("9-9", cleared), "未知关卡不解锁");
}

void testAutoBattle() {
    Roster roster;
    LevelManager levels;
    const LevelDef* level = levels.find("1-1");
    Rng rng(12345);
    Battle battle(roster, *level, rng, true, nullptr, nullptr, false);
    BattleResult result = battle.run();
    check(result == BattleResult::VICTORY, "1-1 自动战斗胜利");
    check(battle.round() >= 1, "战斗至少进行 1 回合");
}

} // namespace

int SelfTest::run() {
    std::cout << "===== 时钟拾遗 自测 =====\n";
    testElementMatrix();
    testTextUtil();
    testDamage();
    testTurnOrder();
    testStatus();
    testHolyLight();
    testCooldown();
    testLethalBoundary();
    testUltGauge();
    testCorruptSave();
    testSpringRevive();
    testNobGuardCap();
    testWave();
    testAscendTiming();
    testAlgernonGauge();
    testGrowth();
    testSaveLoad();
    testLevelUnlock();
    testAutoBattle();

    std::cout << "\n通过 " << (g_checks - g_failures) << "/" << g_checks << " 项\n";
    if (g_failures == 0) {
        std::cout << "SELFTEST PASS\n";
    } else {
        std::cout << "SELFTEST FAIL\n";
    }
    return g_failures;
}
