#pragma once

#include "Unit.hpp"

#include <string>

class Rng;

struct EnemySpec {
    std::string type;
    std::string name;
    Element element;
    int atk;
    int maxHp;
    double dfs;
    std::string normalName;
    std::string skillName;
    std::string ultName;
    bool boss;

    EnemySpec()
        : element(Element::WIND), atk(0), maxHp(1), dfs(0.0), boss(false) {
    }
};

// 敌方单位基类。普通敌人只有普攻/战技，Boss 子类重写大招。
class Enemy : public Unit {
public:
    Enemy(const EnemySpec& spec, int position);
    virtual ~Enemy();

    const std::string& enemyId() const;
    int skillsUsed() const;
    int scheduledSkillRound() const;

    void normal_atk(Battle& battle, Unit* target) override;
    void common_tech(Battle& battle, Unit* target) override;
    void fini_tech(Battle& battle, Unit* target) override;
    bool isBoss() const override;
    bool canUseUltimate() const override;
    virtual void onSkillUsed();
    std::string typeId() const override;

    void planSkill(int round, Rng& rng);
    void setScheduledSkillRound(int round);

protected:
    std::string enemyId_;
    bool boss_;
    int skillsUsed_;
    bool ultUsed_;
    int scheduledSkillRound_;
};
