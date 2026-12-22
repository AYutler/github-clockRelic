#pragma once

#include "Types.hpp"

#include <functional>
#include <memory>
#include <string>
#include <vector>

class Unit;
class Roster;
class Rng;
struct LevelDef;

// 战斗主循环：拥有双方单位，按回合驱动行动、伤害、状态、波次与胜负。
class Battle {
public:
    typedef std::function<Action(Battle&, Unit&)> PlayerActionProvider;
    typedef std::function<void(Battle&)> RenderCallback;

    Battle(Roster& roster, const LevelDef& level, Rng& rng,
           bool autoPlayer, PlayerActionProvider provider, RenderCallback renderer,
           bool waitEnemy);
    ~Battle();

    Battle(const Battle&) = delete;
    Battle& operator=(const Battle&) = delete;

    BattleResult run();

    int round() const;
    Rng& rng();
    const LevelDef& level() const;
    const std::vector<std::unique_ptr<Unit>>& players() const;
    const std::vector<std::unique_ptr<Unit>>& enemies() const;

    std::vector<Unit*> livingPlayers();
    std::vector<Unit*> livingEnemies();
    std::vector<Unit*> livingOpponents(Unit& unit);
    std::vector<Unit*> livingAllies(Unit& unit);
    std::vector<Unit*> adjacentLiving(Unit& target);
    Unit* randomLivingOpponent(Unit& unit);
    Unit* lowestHpPercentOpponent(Unit& unit);
    Unit* findUnitById(int id);

    const std::vector<std::string>& log() const;
    const std::vector<Unit*>& currentOrder() const;
    std::vector<Unit*> nextRoundOrder();
    bool isAborted() const;
    void requestAbort();

    void logMessage(const std::string& message);
    void dealDamage(Unit& attacker, Unit& target, double rate, const std::string& skillName);
    void dealRawDamage(Unit& attacker, Unit& target, int raw, const std::string& skillName);
    void dealIndirectDamage(Unit& target, int damage, int sourceId, const std::string& sourceName);
    void heal(Unit& target, int amount, const std::string& sourceName);

    void addEnemy(std::unique_ptr<Unit> enemy);
    int nextEnemyPosition() const;
    int countEnemiesOfType(const std::string& type) const;

    bool hasMoreWaves() const;
    bool checkVictory();
    bool checkDefeat();

private:
    void spawnWave(int index);
    void buildTurnOrder();
    void processTurn(Unit& unit);
    void executeAction(Unit& actor, const Action& action);
    void applyDamage(Unit& attacker, Unit& target, int damage, const std::string& skillName);
    void handleDeath(Unit& target, Unit* killer);
    void cleanup();
    void render();
    Action autoPlayerAction(Unit& unit);
    std::vector<Unit*> allUnits();

    Roster& roster_;
    const LevelDef* level_;
    Rng& rng_;
    bool autoPlayer_;
    PlayerActionProvider provider_;
    RenderCallback renderer_;
    bool waitEnemy_;

    std::vector<std::unique_ptr<Unit>> players_;
    std::vector<std::unique_ptr<Unit>> enemies_;
    std::vector<Unit*> order_;
    std::vector<std::string> log_;

    int round_;
    int wave_;
    bool aborted_;
    int nextUnitId_;
};
