#pragma once

#include <vector>

class Unit;

// 每回合按“风 > 电 > 冰 > 火 > 光 > 暗，同属性我方优先，同侧按编号”排序。
class TurnManager {
public:
    static std::vector<Unit*> buildOrder(const std::vector<Unit*>& units, int round);
};
