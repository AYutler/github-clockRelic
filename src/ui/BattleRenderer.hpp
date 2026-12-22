#pragma once

#include <string>

class Battle;
class Unit;

// 三栏战斗页：左行动预览、中战场、右战斗信息。
class BattleRenderer {
public:
    static void render(Battle& battle, Unit* acting = nullptr);
    static std::string unitLine(Unit& unit, int width);
};
