#pragma once

#include "Types.hpp"

#include <string>
#include <vector>

class Game;
class Battle;
class Unit;

// 所有菜单、剧情页、战斗输入与图鉴。
class ConsoleUI {
public:
    explicit ConsoleUI(Game& game);

    void mainMenu();
    void levelSelect();
    void teamEdit();
    void codex();
    void showStory(const std::string& title, const std::string& text);
    void renderBattle(Battle& battle);
    Action chooseBattleAction(Battle& battle, Unit& unit);
    void showResult(bool victory, const std::vector<std::string>& messages);
    int chooseSlot();
    bool confirm(const std::string& prompt);

private:
    Unit* chooseTarget(Battle& battle, Unit& actor, bool allySide);
    void printHeader(const std::string& title);
    void printLevels();
    void pause();
    void showCharacterDetails(const std::string& id);
    void showEnemyDetails(const std::string& type);

    Game& game_;
};
