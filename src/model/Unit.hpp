#pragma once

#include "ElementRules.hpp"
#include "Types.hpp"

#include <memory>
#include <string>
#include <vector>

class Battle;
class StatusEffect;

// 所有战斗单位的抽象基类：保存公共数值、状态、冷却与大招充能状态。
class Unit {
public:
    Unit(int id, const std::string& name, Element element, Side side, int position,
         int atk, int maxHp, double dfs, bool hasUltimate,
         const std::string& normalName, const std::string& skillName, const std::string& ultName);
    virtual ~Unit();

    Unit(const Unit&) = delete;
    Unit& operator=(const Unit&) = delete;

    int id() const;
    const std::string& name() const;
    const std::string& normalName() const;
    const std::string& skillName() const;
    const std::string& ultName() const;
    Element element() const;
    Side side() const;
    int position() const;
    int atk() const;
    int maxHp() const;
    int hp() const;
    double dfs() const;
    bool alive() const;
    bool isPlayer() const;
    bool isEnemy() const;
    bool hasUltimate() const;
    virtual bool canUseUltimate() const;

    void setUltReady(bool ready);
    void setId(int id);
    void setPosition(int position);
    void setAlive(bool alive);
    void setHp(int hp);
    void takeDamage(int damage);
    void heal(int amount);
    void scaleStats(double atkMultiplier, double hpMultiplier);

    bool skillReady(int round) const;
    void markSkillUsed(int round);
    void resetSkillCooldown();

    void addStatus(std::unique_ptr<StatusEffect> status);
    bool hasStatus(StatusType type) const;
    StatusEffect* getStatus(StatusType type);
    void removeStatus(StatusType type);
    void clearStatuses();
    void cleanupStatuses();
    std::string statusText() const;
    bool hasAscendPriority(int round) const;

    void onTurnStart(Battle& battle);
    void onTurnEnd(Battle& battle);
    void onActionEnd(Battle& battle);
    void onRoundStart(Battle& battle);
    int modifyOutgoing(int damage, Battle& battle);
    int modifyIncoming(int damage, Battle& battle);

    virtual void normal_atk(Battle& battle, Unit* target) = 0;
    virtual void common_tech(Battle& battle, Unit* target) = 0;
    virtual void fini_tech(Battle& battle, Unit* target) = 0;

    virtual void onEvent(CharacterEvent event, Battle& battle, Unit* source = nullptr);
    virtual void onUltUsed();
    virtual bool onLethal(Battle& battle);
    virtual bool isBoss() const;
    virtual std::string typeId() const = 0;
    virtual std::string ultDescription() const;

protected:
    int id_;
    std::string name_;
    Element element_;
    Side side_;
    int position_;
    int atk_;
    int maxHp_;
    int hp_;
    double dfs_;
    bool alive_;
    bool hasUltimate_;
    bool ultReady_;
    int skillReadyRound_;
    std::string normalName_;
    std::string skillName_;
    std::string ultName_;
    std::vector<std::unique_ptr<StatusEffect>> statuses_;
};
