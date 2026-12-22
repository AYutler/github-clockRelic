#pragma once

#include "Unit.hpp"

#include <string>

// 我方角色基类：负责等级成长、大招充能与六种充能事件。
class Character : public Unit {
public:
    Character(const std::string& id, const std::string& name, Element element,
              int baseAtk, int baseMaxHp, double baseDfs,
              const std::string& normalName, const std::string& skillName,
              const std::string& ultName, int ultThreshold);
    virtual ~Character();

    void applyLevel(int level);
    int level() const;
    const std::string& charId() const;

    int ultGauge() const;
    int ultThreshold() const;
    bool ultReady() const;

    void normal_atk(Battle& battle, Unit* target) override;
    void common_tech(Battle& battle, Unit* target) override;
    void onEvent(CharacterEvent event, Battle& battle, Unit* source = nullptr) override;
    void onUltUsed() override;
    std::string typeId() const override;

protected:
    std::string charId_;
    int baseAtk_;
    int baseMaxHp_;
    double baseDfs_;
    int level_;
    int ultGauge_;
    int ultThreshold_;
    int normalStreak_;
};
