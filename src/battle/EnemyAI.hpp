#pragma once

#include "Types.hpp"

class Enemy;
class Battle;

// 敌方 AI：大招优先，其次按计划释放战技，否则普攻。
class EnemyAI {
public:
    static Action decide(Enemy& self, Battle& battle);
};
