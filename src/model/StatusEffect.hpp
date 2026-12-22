#pragma once

#include "Types.hpp"

#include <string>

class Unit;
class Battle;

// 状态效果基类。Battle 在对应时机调用钩子，Unit 负责持有与清理。
class StatusEffect {
public:
    StatusEffect(StatusType type, int rounds);
    virtual ~StatusEffect();

    StatusType type() const;
    int roundsLeft() const;
    void setRoundsLeft(int rounds);

    virtual std::string name() const = 0;
    virtual std::string description() const = 0;

    virtual void onTurnStart(Unit& owner, Battle& battle);
    virtual void onTurnEnd(Unit& owner, Battle& battle);
    virtual void onActionEnd(Unit& owner, Battle& battle);
    virtual void onRoundStart(Unit& owner, Battle& battle);

    virtual int modifyOutgoing(int damage, Unit& owner, Battle& battle);
    virtual int modifyIncoming(int damage, Unit& owner, Battle& battle);
    virtual bool grantsPriority(int round) const;

    virtual bool expired() const;

protected:
    StatusType type_;
    int roundsLeft_;
};

// 燃烧：每回合行动前受到固定伤害，持续 2 回合。
class BurnStatus : public StatusEffect {
public:
    BurnStatus(int damagePerTurn, int sourceId);
    std::string name() const override;
    std::string description() const override;
    void onTurnStart(Unit& owner, Battle& battle) override;

private:
    int damagePerTurn_;
    int sourceId_;
};

// 冻结：跳过下一次行动。由 Battle 在回合开始时处理。
class FreezeStatus : public StatusEffect {
public:
    FreezeStatus();
    std::string name() const override;
    std::string description() const override;
};

// 升腾：下回合第一个行动。由 TurnManager 读取。
class AscendStatus : public StatusEffect {
public:
    explicit AscendStatus(int targetRound = 0);
    std::string name() const override;
    std::string description() const override;
    bool grantsPriority(int round) const override;
    void onTurnEnd(Unit& owner, Battle& battle) override;
    void onActionEnd(Unit& owner, Battle& battle) override;

private:
    int targetRound_;
};

// 圣光：在持续期间免疫一次伤害；未受击则最多持续目标自己的 3 个回合。
class HolyLightStatus : public StatusEffect {
public:
    HolyLightStatus();
    std::string name() const override;
    std::string description() const override;
    int modifyIncoming(int damage, Unit& owner, Battle& battle) override;
    bool expired() const override;

private:
    bool used_;
};

// 缴械：下一次行动造成的伤害为 0。
class DisarmStatus : public StatusEffect {
public:
    DisarmStatus();
    std::string name() const override;
    std::string description() const override;
    int modifyOutgoing(int damage, Unit& owner, Battle& battle) override;
    void onTurnEnd(Unit& owner, Battle& battle) override;
    void onActionEnd(Unit& owner, Battle& battle) override;
};

// 思想罪：下一次行动时改为对相邻友军造成伤害。由 Battle 处理。
class ThoughtCrimeStatus : public StatusEffect {
public:
    ThoughtCrimeStatus();
    std::string name() const override;
    std::string description() const override;
    void onTurnEnd(Unit& owner, Battle& battle) override;
};

// 艺术：攻击力提升 30%，持续当前回合和下回合。
class ArtStatus : public StatusEffect {
public:
    explicit ArtStatus(int expireRound);
    std::string name() const override;
    std::string description() const override;
    int modifyOutgoing(int damage, Unit& owner, Battle& battle) override;
    void onRoundStart(Unit& owner, Battle& battle) override;

private:
    int expireRound_;
};
