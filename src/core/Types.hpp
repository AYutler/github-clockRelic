#pragma once

#include <string>
#include <vector>

class Unit;
class Battle;
class StatusEffect;

// 六种元素。顺序即行动优先级：风 > 电 > 冰 > 火 > 光 > 暗。
enum class Element {
    WIND = 0,
    ELECTRIC = 1,
    ICE = 2,
    FIRE = 3,
    LIGHT = 4,
    DARK = 5
};

enum class Side {
    PLAYER = 0,
    ENEMY = 1
};

enum class ActionType {
    NONE = 0,
    NORMAL = 1,
    SKILL = 2,
    ULTIMATE = 3
};

// 角色充能事件。不同角色只关心其中一部分。
enum class CharacterEvent {
    ACTION,        // 完成一次普通行动（普攻/战技，不含大招）
    SKILL,         // 释放战技
    HIT,           // 受到一次伤害实例
    KILL,          // 击杀一个单位
    NORMAL_ATTACK, // 完成一次普攻
    TURN_SKIPPED,  // 本回合被冻结/跳过
    ULTIMATE       // 释放大招
};

enum class StatusType {
    BURN,
    FREEZE,
    ASCEND,
    HOLY_LIGHT,
    DISARM,
    THOUGHT_CRIME,
    ART
};

enum class BattleResult {
    VICTORY,
    DEFEAT,
    ABORTED
};

struct Action {
    ActionType type;
    Unit* target;

    Action() : type(ActionType::NONE), target(nullptr) {}
    Action(ActionType t, Unit* u) : type(t), target(u) {}
};

struct DamagePreview {
    int minDamage;
    int maxDamage;

    DamagePreview() : minDamage(0), maxDamage(0) {}
    DamagePreview(int lo, int hi) : minDamage(lo), maxDamage(hi) {}
};
