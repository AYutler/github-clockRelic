#include "LevelManager.hpp"

namespace {

EnemySpawn enemy(const std::string& type, int position) {
    return EnemySpawn(type, position);
}

WaveDef wave1(const std::string& type, int count) {
    WaveDef wave;
    for (int i = 1; i <= count; ++i) {
        wave.enemies.push_back(enemy(type, i));
    }
    return wave;
}

} // namespace

LevelManager::LevelManager() {
    {
        LevelDef level;
        level.id = "1-1";
        level.name = "草原野兽";
        level.waves.push_back(wave1("Lion", 1));
        level.enemyAtkScale = 1.00;
        level.enemyHpScale = 1.00;
        levels_.push_back(level);
    }
    {
        LevelDef level;
        level.id = "1-2";
        level.name = "野兽群";
        level.waves.push_back(wave1("Lion", 3));
        level.enemyAtkScale = 1.05;
        level.enemyHpScale = 1.05;
        levels_.push_back(level);
    }
    {
        LevelDef level;
        level.id = "1-3";
        level.name = "商业区惊魂";
        level.waves.push_back(wave1("Citizen", 2));
        level.enemyAtkScale = 1.05;
        level.enemyHpScale = 1.05;
        levels_.push_back(level);
    }
    {
        LevelDef level;
        level.id = "1-4";
        level.name = "不死泉";
        level.waves.push_back(wave1("Spring", 1));
        level.joinCharacter = "DawnSpring";
        level.enemyAtkScale = 1.00;
        level.enemyHpScale = 0.90;
        levels_.push_back(level);
    }
    {
        LevelDef level;
        level.id = "2-1";
        level.name = "青楼戏班";
        level.waves.push_back(wave1("theaGuard", 1));
        level.joinCharacter = "Winston";
        level.enemyAtkScale = 1.25;
        level.enemyHpScale = 1.20;
        levels_.push_back(level);
    }
    {
        LevelDef level;
        level.id = "2-2";
        level.name = "戏班围场";
        level.waves.push_back(wave1("theaGuard", 4));
        level.enemyAtkScale = 1.30;
        level.enemyHpScale = 1.25;
        levels_.push_back(level);
    }
    {
        LevelDef level;
        level.id = "2-3";
        level.name = "俘虏";
        level.waves.push_back(wave1("theaGuard", 3));
        level.waves.push_back(wave1("theaGuard", 4));
        level.joinCharacter = "Sun";
        level.enemyAtkScale = 1.20;
        level.enemyHpScale = 1.15;
        levels_.push_back(level);
    }
    {
        LevelDef level;
        level.id = "3-1";
        level.name = "越狱";
        level.waves.push_back(wave1("boardGuard", 2));
        level.enemyAtkScale = 1.55;
        level.enemyHpScale = 1.45;
        levels_.push_back(level);
    }
    {
        LevelDef level;
        level.id = "3-2";
        level.name = "冠冕";
        level.waves.push_back(wave1("boardGuard", 3));
        level.joinCharacter = "Algernon";
        level.enemyAtkScale = 1.45;
        level.enemyHpScale = 1.35;
        levels_.push_back(level);
    }
    {
        LevelDef level;
        level.id = "3-3";
        level.name = "议会大厦";
        WaveDef wave;
        wave.enemies.push_back(enemy("boardGuard", 1));
        wave.enemies.push_back(enemy("nobGuard", 2));
        wave.enemies.push_back(enemy("boardGuard", 3));
        wave.enemies.push_back(enemy("nobGuard", 4));
        level.waves.push_back(wave);
        level.enemyAtkScale = 1.55;
        level.enemyHpScale = 1.45;
        levels_.push_back(level);
    }
    {
        LevelDef level;
        level.id = "3-4";
        level.name = "布劳苏尔";
        level.waves.push_back(wave1("Blossom", 1));
        level.enemyAtkScale = 1.55;
        level.enemyHpScale = 1.40;
        levels_.push_back(level);
    }

    for (std::size_t i = 0; i < levels_.size(); ++i) {
        if (i > 0) {
            levels_[i].previous = levels_[i - 1].id;
        }
    }
}

const LevelDef* LevelManager::find(const std::string& id) const {
    for (std::size_t i = 0; i < levels_.size(); ++i) {
        if (levels_[i].id == id) {
            return &levels_[i];
        }
    }
    return nullptr;
}

const std::vector<LevelDef>& LevelManager::all() const {
    return levels_;
}

bool LevelManager::isUnlocked(const std::string& id, const std::set<std::string>& cleared) const {
    const LevelDef* level = find(id);
    if (level == nullptr) {
        return false;
    }
    if (level->previous.empty()) {
        return true;
    }
    return cleared.find(level->previous) != cleared.end();
}

std::size_t LevelManager::indexOf(const std::string& id) const {
    for (std::size_t i = 0; i < levels_.size(); ++i) {
        if (levels_[i].id == id) {
            return i;
        }
    }
    return levels_.size();
}

bool LevelManager::isValidId(const std::string& id) {
    static LevelManager manager;
    return manager.find(id) != nullptr;
}
