#pragma once

#include <set>
#include <string>
#include <vector>

struct EnemySpawn {
    std::string type;
    int position;

    EnemySpawn() : position(1) {}
    EnemySpawn(const std::string& t, int p) : type(t), position(p) {}
};

struct WaveDef {
    std::vector<EnemySpawn> enemies;
};

struct LevelDef {
    std::string id;
    std::string name;
    std::vector<WaveDef> waves;
    std::string joinCharacter;
    std::string previous;
    double enemyAtkScale;
    double enemyHpScale;

    LevelDef() : enemyAtkScale(1.0), enemyHpScale(1.0) {
    }
};

class LevelManager {
public:
    LevelManager();

    const LevelDef* find(const std::string& id) const;
    const std::vector<LevelDef>& all() const;
    bool isUnlocked(const std::string& id, const std::set<std::string>& cleared) const;
    std::size_t indexOf(const std::string& id) const;

    static bool isValidId(const std::string& id);

private:
    std::vector<LevelDef> levels_;
};
