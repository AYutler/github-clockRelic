#pragma once

#include "Types.hpp"

class Unit;
class Battle;

// 伤害结算：基础值 → 增伤/缴械 → 属性克制 → 防御 → 护盾。
class DamageCalculator {
public:
    static int rawValue(const Unit& attacker, double rate);
    static int rawWithOutgoing(Unit& attacker, double rate, Battle& battle);
    static int mitigate(int raw, Unit& attacker, Unit& defender, Battle& battle, bool consume);
    static int compute(Unit& attacker, Unit& defender, double rate, Battle& battle);
    static DamagePreview preview(Unit& attacker, Unit& defender, double rate, Battle& battle);
};
