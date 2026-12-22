#pragma once

class Unit;
class Battle;

// 六种元素的战技效果。角色与敌人都复用同一套规则。
class SkillResolver {
public:
    static void use(Unit& caster, Unit* target, Battle& battle);
};
