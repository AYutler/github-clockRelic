#include "ConsoleUI.hpp"

#include "../battle/Battle.hpp"
#include "../battle/DamageCalculator.hpp"
#include "../core/Console.hpp"
#include "../core/TextUtil.hpp"
#include "../data/Balance.hpp"
#include "../game/Game.hpp"
#include "../game/LevelManager.hpp"
#include "../game/Roster.hpp"
#include "../game/SaveManager.hpp"
#include "../model/Character.hpp"
#include "../model/Characters.hpp"
#include "../model/ElementRules.hpp"
#include "../model/Enemies.hpp"
#include "../model/Enemy.hpp"
#include "../model/Unit.hpp"
#include "BattleRenderer.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <vector>

ConsoleUI::ConsoleUI(Game& game) : game_(game) {
}

void ConsoleUI::printHeader(const std::string& title) {
    Console::clear();
    std::cout << Console::color("============================================================", "36") << "\n";
    std::cout << Console::color("  " + title, "1;36") << "\n";
    std::cout << Console::color("============================================================", "36") << "\n";
}

void ConsoleUI::pause() {
    Console::waitEnter("按 Enter 继续...");
}

void ConsoleUI::mainMenu() {
    while (true) {
        printHeader("时钟拾遗");
        std::cout << "1. 新游戏\n";
        std::cout << "2. 继续游戏（存档 1）\n";
        std::cout << "3. 读取存档\n";
        std::cout << "4. 关卡选择\n";
        std::cout << "5. 退出\n\n";

        std::string line = Console::readLine("请选择> ");
        if (line.empty() && Console::eof()) {
            return;
        }
        if (line == "1") {
            int slot = chooseSlot();
            if (slot != 0) {
                if (SaveManager::exists(slot) && !confirm("该存档槽已有存档，确定覆盖？")) {
                    continue;
                }
                game_.newGame(slot);
                levelSelect();
            }
        } else if (line == "2") {
            if (game_.loadSlot(1)) {
                levelSelect();
            }
        } else if (line == "3") {
            int slot = chooseSlot();
            if (slot != 0 && game_.loadSlot(slot)) {
                levelSelect();
            }
        } else if (line == "4") {
            levelSelect();
        } else if (line == "5") {
            return;
        } else {
            std::cout << "输入无效。\n";
            pause();
        }
    }
}

void ConsoleUI::printLevels() {
    const std::vector<LevelDef>& levels = game_.levels().all();
    for (std::size_t i = 0; i < levels.size(); ++i) {
        bool cleared = game_.saveData().cleared.find(levels[i].id) != game_.saveData().cleared.end();
        bool unlocked = game_.levels().isUnlocked(levels[i].id, game_.saveData().cleared);
        std::string status = cleared ? "已通关" : (unlocked ? "可挑战" : "未解锁");
        std::cout << (i + 1) << ". [" << levels[i].id << "] " << levels[i].name << "  " << status << "\n";
    }
}

void ConsoleUI::levelSelect() {
    while (true) {
        printHeader("关卡选择");
        std::cout << "当前队伍：" << game_.roster().teamSummary() << "\n\n";
        printLevels();
        std::cout << "\n输入关卡编号进入；T 编队；C 图鉴；S 保存；B 返回\n";
        std::cout << "提示：失败后可重复挑战已通关关卡提升等级，或调整队伍与查看图鉴。\n";

        std::string line = Console::readLine("> ");
        if (line.empty() && Console::eof()) {
            return;
        }
        if (line == "b" || line == "B") {
            return;
        }
        if (line == "t" || line == "T") {
            teamEdit();
            continue;
        }
        if (line == "c" || line == "C") {
            codex();
            continue;
        }
        if (line == "s" || line == "S") {
            if (game_.saveCurrent()) {
                std::cout << "存档已保存。\n";
            }
            pause();
            continue;
        }

        int index = 0;
        if (!TextUtil::parseInt(line, index)) {
            std::cout << "请输入关卡编号。\n";
            pause();
            continue;
        }
        const std::vector<LevelDef>& levels = game_.levels().all();
        if (index < 1 || index > static_cast<int>(levels.size())) {
            std::cout << "关卡编号超出范围。\n";
            pause();
            continue;
        }
        const LevelDef& level = levels[static_cast<std::size_t>(index - 1)];
        if (!game_.levels().isUnlocked(level.id, game_.saveData().cleared)) {
            std::cout << "该关卡尚未解锁。\n";
            pause();
            continue;
        }
        game_.playLevel(level.id);
    }
}

void ConsoleUI::teamEdit() {
    while (true) {
        printHeader("编队");
        std::vector<std::string> ids = game_.roster().allIds();
        for (std::size_t i = 0; i < ids.size(); ++i) {
            bool inTeam = false;
            for (std::size_t j = 0; j < game_.roster().team().size(); ++j) {
                if (game_.roster().team()[j] == ids[i]) {
                    inTeam = true;
                }
            }
            std::cout << (i + 1) << ". " << CharacterFactory::displayName(ids[i])
                      << "  Lv." << game_.roster().levelOf(ids[i])
                      << (inTeam ? "  ★" : "") << "\n";
        }
        std::cout << "\n当前队伍：" << game_.roster().teamSummary() << "\n";
        std::cout << "输入上阵角色编号（最多 3 个，空格分隔；B 返回）\n";

        std::string line = Console::readLine("> ");
        if (line.empty() && Console::eof()) {
            return;
        }
        if (line == "b" || line == "B") {
            return;
        }

        std::vector<std::string> parts = TextUtil::split(line, ' ');
        std::vector<std::string> team;
        bool valid = true;
        for (std::size_t i = 0; i < parts.size(); ++i) {
            if (parts[i].empty()) {
                continue;
            }
            int number = 0;
            if (!TextUtil::parseInt(parts[i], number) || number < 1 ||
                number > static_cast<int>(ids.size())) {
                valid = false;
                break;
            }
            team.push_back(ids[static_cast<std::size_t>(number - 1)]);
        }

        if (!valid || team.empty() || team.size() > 3) {
            std::cout << "编队无效：需要 1-3 个有效角色编号。\n";
            pause();
            continue;
        }
        if (!game_.roster().setTeam(team)) {
            std::cout << "编队失败：角色不存在或重复。\n";
            pause();
            continue;
        }
        game_.saveCurrent();
        std::cout << "编队已更新：" << game_.roster().teamSummary() << "\n";
        pause();
    }
}

void ConsoleUI::showCharacterDetails(const std::string& id) {
    std::unique_ptr<Character> character = CharacterFactory::create(id);
    if (!character) {
        return;
    }
    character->applyLevel(game_.roster().levelOf(id));
    std::cout << "\n【" << character->name() << "】 "
              << ElementRules::name(character->element()) << "  Lv." << character->level() << "\n";
    std::cout << "ATK " << character->atk() << "  HP " << character->maxHp()
              << "  DFS " << character->dfs() << "\n";
    std::cout << "普攻：" << character->normalName() << "\n";
    std::cout << "战技：" << character->skillName() << "\n";
    std::cout << "大招：" << character->ultName() << "（" << character->ultDescription() << "）\n";
    std::cout << "充能：" << character->ultThreshold() << " 次事件\n";
}

void ConsoleUI::showEnemyDetails(const std::string& type) {
    std::unique_ptr<Enemy> enemy = EnemyFactory::create(type, 1);
    if (!enemy) {
        return;
    }
    std::cout << "\n【" << enemy->name() << "】 " << ElementRules::name(enemy->element()) << "\n";
    std::cout << "ATK " << enemy->atk() << "  HP " << enemy->maxHp()
              << "  DFS " << enemy->dfs() << "\n";
    std::cout << "普攻：" << enemy->normalName() << "\n";
    std::cout << "战技：" << enemy->skillName() << "\n";
    if (enemy->isBoss()) {
        std::cout << "大招：" << enemy->ultName() << "（" << enemy->ultDescription() << "）\n";
    }
}

void ConsoleUI::codex() {
    while (true) {
        printHeader("图鉴");
        std::vector<std::string> characterIds = CharacterFactory::allIds();
        std::vector<std::string> enemyTypes = EnemyFactory::allTypes();
        for (std::size_t i = 0; i < characterIds.size(); ++i) {
            std::cout << (i + 1) << ". [角色] " << CharacterFactory::displayName(characterIds[i]) << "\n";
        }
        for (std::size_t i = 0; i < enemyTypes.size(); ++i) {
            std::cout << (characterIds.size() + i + 1) << ". [敌人] "
                      << EnemyFactory::displayName(enemyTypes[i]) << "\n";
        }
        std::cout << "B. 返回\n";

        std::string line = Console::readLine("> ");
        if (line.empty() && Console::eof()) {
            return;
        }
        if (line == "b" || line == "B") {
            return;
        }
        int index = 0;
        if (!TextUtil::parseInt(line, index)) {
            std::cout << "输入无效。\n";
            pause();
            continue;
        }
        if (index >= 1 && index <= static_cast<int>(characterIds.size())) {
            showCharacterDetails(characterIds[static_cast<std::size_t>(index - 1)]);
        } else if (index > static_cast<int>(characterIds.size()) &&
                   index <= static_cast<int>(characterIds.size() + enemyTypes.size())) {
            showEnemyDetails(enemyTypes[static_cast<std::size_t>(index - characterIds.size() - 1)]);
        } else {
            std::cout << "编号超出范围。\n";
        }
        pause();
    }
}

void ConsoleUI::showStory(const std::string& title, const std::string& text) {
    int width = Console::width() - 4;
    if (width > 100) {
        width = 100;
    }
    if (width < 40) {
        width = 40;
    }

    const std::size_t pageSize = 18;
    std::vector<std::vector<std::string>> pages;
    std::vector<std::string> current;
    std::vector<std::string> paragraphs = TextUtil::split(text, '\n');

    for (std::size_t i = 0; i < paragraphs.size(); ++i) {
        std::string paragraph = paragraphs[i];
        if (TextUtil::trim(paragraph) == "- （翻页）") {
            if (!current.empty()) {
                pages.push_back(current);
                current.clear();
            }
            continue;
        }
        if (paragraph.empty()) {
            if (!current.empty() && current.back() != "") {
                current.push_back("");
            }
            continue;
        }

        std::vector<std::string> wrapped = TextUtil::wrap(paragraph, width);
        for (std::size_t j = 0; j < wrapped.size(); ++j) {
            if (current.size() >= pageSize) {
                pages.push_back(current);
                current.clear();
            }
            current.push_back(wrapped[j]);
        }
    }
    if (!current.empty()) {
        pages.push_back(current);
    }
    if (pages.empty()) {
        pages.push_back(std::vector<std::string>());
    }

    const std::size_t pageCount = pages.size();
    for (std::size_t page = 0; page < pageCount; ++page) {
        std::string pageTitle = title + "（第 " + std::to_string(page + 1) + "/" +
                                std::to_string(pageCount) + " 页）";
        printHeader(pageTitle);
        for (std::size_t i = 0; i < pages[page].size(); ++i) {
            std::cout << pages[page][i] << "\n";
        }
        if (page + 1 < pageCount) {
            Console::waitEnter("\n按 Enter 翻页...");
        } else {
            Console::waitEnter("\n按 Enter 继续...");
        }
    }
}

void ConsoleUI::renderBattle(Battle& battle) {
    BattleRenderer::render(battle);
}

Unit* ConsoleUI::chooseTarget(Battle& battle, Unit& actor, bool allySide) {
    std::vector<Unit*> targets = allySide ? battle.livingAllies(actor) : battle.livingOpponents(actor);
    if (targets.empty()) {
        std::cout << "没有可选目标。\n";
        pause();
        return nullptr;
    }

    Console::clear();
    BattleRenderer::render(battle);
    std::cout << "\n选择目标：\n";
    for (std::size_t i = 0; i < targets.size(); ++i) {
        std::cout << (i + 1) << ". " << targets[i]->name()
                  << "  " << ElementRules::name(targets[i]->element())
                  << "  HP " << targets[i]->hp() << "/" << targets[i]->maxHp() << "\n";
    }
    std::cout << "B. 返回\n";

    std::string line = Console::readLine("> ");
    if (line.empty() && Console::eof()) {
        return nullptr;
    }
    if (line == "b" || line == "B") {
        return nullptr;
    }
    int index = 0;
    if (!TextUtil::parseInt(line, index) || index < 1 || index > static_cast<int>(targets.size())) {
        std::cout << "目标编号无效。\n";
        pause();
        return nullptr;
    }
    return targets[static_cast<std::size_t>(index - 1)];
}

Action ConsoleUI::chooseBattleAction(Battle& battle, Unit& unit) {
    while (true) {
        Console::clear();
        BattleRenderer::render(battle, &unit);

        Character* character = dynamic_cast<Character*>(&unit);
        std::cout << "\n轮到 " << Console::color(unit.name(), ElementRules::colorCode(unit.element()))
                  << " 行动\n";
        std::cout << "[1] 普攻（" << unit.normalName() << "）\n";

        bool skillReady = unit.skillReady(battle.round());
        std::cout << "[2] 战技（" << unit.skillName() << "）"
                  << (skillReady ? "  可用" : "  冷却中") << "\n";

        bool ultReady = unit.canUseUltimate();
        std::cout << "[3] 大招（" << unit.ultName() << "）"
                  << (ultReady ? "  可用" : "  未充能") << "\n";
        if (character) {
            std::cout << "    充能：" << character->ultGauge() << "/" << character->ultThreshold() << "\n";
        }
        std::cout << "[Q] 退出战斗\n";

        std::string line = Console::readLine("> ");
        if (line.empty() && Console::eof()) {
            battle.requestAbort();
            return Action();
        }
        if (line == "q" || line == "Q") {
            if (confirm("确定退出战斗？")) {
                battle.requestAbort();
                return Action();
            }
            continue;
        }

        int choice = 0;
        if (!TextUtil::parseInt(line, choice) || choice < 1 || choice > 3) {
            std::cout << "输入无效。\n";
            pause();
            continue;
        }

        ActionType type = ActionType::NONE;
        if (choice == 1) {
            type = ActionType::NORMAL;
        } else if (choice == 2) {
            if (!skillReady) {
                std::cout << "战技仍在冷却中。\n";
                pause();
                continue;
            }
            type = ActionType::SKILL;
        } else {
            if (!ultReady) {
                std::cout << "大招尚未充能。\n";
                pause();
                continue;
            }
            type = ActionType::ULTIMATE;
        }

        std::string id = unit.typeId();
        if (type == ActionType::SKILL) {
            switch (unit.element()) {
                case Element::WIND:
                    std::cout << "风：伤害由所有存活敌人均摊。\n";
                    break;
                case Element::ELECTRIC:
                    std::cout << "电：主目标 + 随机三次 0.3 倍伤害。\n";
                    break;
                case Element::ICE:
                    std::cout << "冰：主目标 + 相邻 50% 溅射 + 冻结。\n";
                    break;
                case Element::FIRE:
                    std::cout << "火：主目标 + 燃烧（每回合 5% 最大生命）。\n";
                    break;
                case Element::LIGHT:
                    std::cout << "光：主目标 + 治疗两名血量百分比最低的队友。\n";
                    break;
                case Element::DARK:
                    std::cout << "暗：主目标 + 相邻 60% 溅射。\n";
                    break;
            }
        }

        Unit* target = nullptr;
        if (type == ActionType::NORMAL || type == ActionType::SKILL) {
            target = chooseTarget(battle, unit, false);
            if (target == nullptr) {
                continue;
            }
        } else if (id == "Chen" || id == "DawnSpring") {
            target = chooseTarget(battle, unit, true);
            if (target == nullptr) {
                continue;
            }
        } else if (id == "Winston" || id == "Sun") {
            target = chooseTarget(battle, unit, false);
            if (target == nullptr) {
                continue;
            }
        }

        if (type == ActionType::NORMAL || type == ActionType::SKILL) {
            double rate = 1.0;
            if (type == ActionType::SKILL) {
                switch (unit.element()) {
                    case Element::WIND:
                        rate = Balance::WIND_SKILL_RATE;
                        break;
                    case Element::ELECTRIC:
                        rate = Balance::ELECTRIC_MAIN_RATE;
                        break;
                    case Element::ICE:
                        rate = Balance::ICE_SKILL_RATE;
                        break;
                    case Element::FIRE:
                        rate = Balance::FIRE_SKILL_RATE;
                        break;
                    case Element::LIGHT:
                        rate = Balance::LIGHT_SKILL_RATE;
                        break;
                    case Element::DARK:
                        rate = Balance::DARK_SKILL_RATE;
                        break;
                }
            }
            DamagePreview preview = DamageCalculator::preview(unit, *target, rate, battle);
            std::cout << "预估对 " << target->name() << " 造成约 " << preview.minDamage
                      << " 点伤害。\n";
        } else if (id == "AdlerAsas") {
            std::cout << "大招将对场上所有敌人造成伤害。\n";
        } else if (id == "Algernon") {
            std::cout << "大招将提升全体我方的攻击力。\n";
        }

        if (!confirm("确认行动？")) {
            continue;
        }
        return Action(type, target);
    }
}

void ConsoleUI::showResult(bool victory, const std::vector<std::string>& messages) {
    printHeader(victory ? "战斗胜利" : "战斗失败");
    if (victory) {
        std::cout << "本场战斗结束，队伍获得成长：\n";
    } else {
        std::cout << "我方全体阵亡。\n";
        std::cout << "提示：可重复挑战已通关关卡提升等级，或在关卡页调整队伍。\n";
    }
    for (std::size_t i = 0; i < messages.size(); ++i) {
        std::cout << "  - " << messages[i] << "\n";
    }
    Console::waitEnter("\n按 Enter 返回关卡选择...");
}

int ConsoleUI::chooseSlot() {
    while (true) {
        printHeader("选择存档槽");
        for (int slot = 1; slot <= 3; ++slot) {
            std::cout << slot << ". " << (SaveManager::exists(slot) ? "已有存档" : "空") << "\n";
        }
        std::cout << "B. 返回\n";

        std::string line = Console::readLine("> ");
        if (line.empty() && Console::eof()) {
            return 0;
        }
        if (line == "b" || line == "B") {
            return 0;
        }
        int slot = 0;
        if (!TextUtil::parseInt(line, slot) || slot < 1 || slot > 3) {
            std::cout << "存档槽编号无效。\n";
            pause();
            continue;
        }
        return slot;
    }
}

bool ConsoleUI::confirm(const std::string& prompt) {
    std::string line = Console::readLine(prompt + " (y/n) > ");
    return line == "y" || line == "Y";
}
