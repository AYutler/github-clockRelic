#include "BattleRenderer.hpp"

#include "../battle/Battle.hpp"
#include "../core/Console.hpp"
#include "../core/TextUtil.hpp"
#include "../model/ElementRules.hpp"
#include "../model/Unit.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

std::string fit(const std::string& text, int width) {
    return TextUtil::padRight(TextUtil::truncate(text, width), width);
}

std::string repeat(const std::string& text, int times) {
    return TextUtil::repeat(text, times);
}

} // namespace

std::string BattleRenderer::unitLine(Unit& unit, int width) {
    std::ostringstream out;
    out << "[" << unit.position() << "] " << unit.name() << " "
        << ElementRules::name(unit.element())
        << " HP " << unit.hp() << "/" << unit.maxHp()
        << " ATK " << unit.atk()
        << " DFS " << std::fixed << std::setprecision(2) << unit.dfs();
    if (!unit.alive()) {
        out << " 已阵亡";
    }
    if (unit.canUseUltimate()) {
        out << " ★";
    }
    std::string statuses = unit.statusText();
    if (statuses != "—") {
        out << " [" << statuses << "]";
    }

    std::string line = TextUtil::truncate(out.str(), width);
    if (!unit.alive()) {
        return Console::color(line, "90");
    }
    return Console::color(line, ElementRules::colorCode(unit.element()));
}

void BattleRenderer::render(Battle& battle, Unit* acting) {
    Console::clear();

    int left = 22;
    int mid = 64;
    int right = 26;
    if (Console::width() < left + mid + right + 4) {
        left = 18;
        mid = 52;
        right = 20;
    }

    std::vector<std::string> leftLines;
    std::vector<std::string> midLines;
    std::vector<std::string> rightLines;

    leftLines.push_back("行动预览");
    leftLines.push_back("第 " + std::to_string(battle.round()) + " 回合");
    const std::vector<Unit*>& order = battle.currentOrder();
    for (std::size_t i = 0; i < order.size(); ++i) {
        leftLines.push_back(std::to_string(i + 1) + " " + order[i]->name());
    }
    leftLines.push_back("");
    leftLines.push_back("第 " + std::to_string(battle.round() + 1) + " 回合");
    std::vector<Unit*> nextOrder = battle.nextRoundOrder();
    for (std::size_t i = 0; i < nextOrder.size(); ++i) {
        leftLines.push_back(std::to_string(i + 1) + " " + nextOrder[i]->name());
    }

    midLines.push_back("── 敌方 ──");
    const std::vector<std::unique_ptr<Unit>>& enemies = battle.enemies();
    for (std::size_t i = 0; i < enemies.size(); ++i) {
        midLines.push_back(unitLine(*enemies[i], mid));
    }
    midLines.push_back("");
    midLines.push_back("── 我方 ──");
    const std::vector<std::unique_ptr<Unit>>& players = battle.players();
    for (std::size_t i = 0; i < players.size(); ++i) {
        midLines.push_back(unitLine(*players[i], mid));
    }

    if (acting != nullptr) {
        midLines.push_back("");
        midLines.push_back("── 行动 ──");
        bool skillReady = acting->skillReady(battle.round());
        bool ultReady = acting->canUseUltimate();
        std::string actions = "[1] 普攻  [2] 战技";
        if (!skillReady) {
            actions += "(冷却)";
        }
        actions += "  [3] 大招";
        if (!ultReady) {
            actions += "(未充能)";
        }
        midLines.push_back(actions);
    }

    rightLines.push_back("战斗信息");
    const std::vector<std::string>& logs = battle.log();
    std::size_t begin = logs.size() > 12 ? logs.size() - 12 : 0;
    for (std::size_t i = begin; i < logs.size(); ++i) {
        std::vector<std::string> wrapped = TextUtil::wrap(logs[i], right);
        for (std::size_t j = 0; j < wrapped.size(); ++j) {
            rightLines.push_back(wrapped[j]);
        }
    }

    std::size_t rows = std::max(leftLines.size(), std::max(midLines.size(), rightLines.size()));
    std::string horizontal = repeat("─", left);
    std::string midHorizontal = repeat("─", mid);
    std::string rightHorizontal = repeat("─", right);

    std::cout << Console::color("《时钟拾遗》", "1;36") << "  第 " << battle.round() << " 回合\n";
    std::cout << "┌" << horizontal << "┬" << midHorizontal << "┬" << rightHorizontal << "┐\n";
    for (std::size_t i = 0; i < rows; ++i) {
        std::string leftText = i < leftLines.size() ? fit(leftLines[i], left) : std::string(static_cast<std::size_t>(left), ' ');
        std::string midText = i < midLines.size() ? TextUtil::padRight(midLines[i], mid) : std::string(static_cast<std::size_t>(mid), ' ');
        std::string rightText = i < rightLines.size() ? fit(rightLines[i], right) : std::string(static_cast<std::size_t>(right), ' ');
        std::cout << "│" << leftText << "│" << midText << "│" << rightText << "│\n";
    }
    std::cout << "└" << horizontal << "┴" << midHorizontal << "┴" << rightHorizontal << "┘\n";
    std::cout.flush();
}
