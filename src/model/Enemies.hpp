#pragma once

#include "Enemy.hpp"

#include <memory>
#include <string>
#include <vector>

// Boss：不死泉阴影。受到致命伤害时自动触发一次“替死”。
class Spring : public Enemy {
public:
    explicit Spring(int position);
    bool onLethal(Battle& battle) override;
    std::string ultDescription() const override;

private:
    bool used_;
};

// Boss：布劳苏尔。血量低于 60% 且释放过两次战技后，下一次行动召唤并造成全体伤害。
class Blossom : public Enemy {
public:
    explicit Blossom(int position);
    void fini_tech(Battle& battle, Unit* target) override;
    bool canUseUltimate() const override;
    void onSkillUsed() override;
    std::string ultDescription() const override;

private:
    int blossomSkills_;
    bool blossomUltUsed_;
};

class EnemyFactory {
public:
    static std::unique_ptr<Enemy> create(const std::string& type, int position);
    static std::vector<std::string> allTypes();
    static std::string displayName(const std::string& type);
    static Element elementOf(const std::string& type);
};
