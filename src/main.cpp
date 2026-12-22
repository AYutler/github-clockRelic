#include "battle/Battle.hpp"
#include "core/Console.hpp"
#include "core/Rng.hpp"
#include "core/TextUtil.hpp"
#include "game/Game.hpp"
#include "game/LevelManager.hpp"
#include "game/Roster.hpp"
#include "model/Characters.hpp"
#include "tests/SelfTest.hpp"

#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

namespace {

BattleResult runAutoBattle(const std::string& levelId, int seed, bool printLog,
                           bool allCharacters, const std::vector<std::string>& teamIds,
                           int forcedLevel) {
    Roster roster;
    if (allCharacters) {
        std::vector<std::string> ids = CharacterFactory::allIds();
        for (std::size_t i = 0; i < ids.size(); ++i) {
            roster.join(ids[i]);
        }
    }
    if (!teamIds.empty()) {
        roster.setTeam(teamIds);
    }
    if (forcedLevel > 0) {
        std::vector<std::string> ids = roster.allIds();
        for (std::size_t i = 0; i < ids.size(); ++i) {
            roster.setLevel(ids[i], forcedLevel);
        }
    }

    LevelManager levels;
    const LevelDef* level = levels.find(levelId);
    if (level == nullptr) {
        std::cout << "未知关卡：" << levelId << "\n";
        return BattleResult::ABORTED;
    }

    Rng rng(static_cast<unsigned int>(seed));
    Battle battle(roster, *level, rng, true, nullptr, nullptr, false);
    BattleResult result = battle.run();
    if (printLog) {
        const std::vector<std::string>& log = battle.log();
        for (std::size_t i = 0; i < log.size(); ++i) {
            std::cout << log[i] << "\n";
        }
    }
    return result;
}

} // namespace

int main(int argc, char** argv) {
    Console::init();

    bool selftest = false;
    bool autoBattle = false;
    bool progress = false;
    bool allCharacters = false;
    std::string battleId;
    std::string simId;
    std::vector<std::string> teamIds;
    int simCount = 0;
    int forcedLevel = 0;
    int seed = 0;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--selftest") {
            selftest = true;
        } else if (arg == "--no-color") {
            Console::setColorEnabled(false);
        } else if (arg == "--no-clear") {
            Console::setClearEnabled(false);
        } else if (arg == "--auto") {
            autoBattle = true;
        } else if (arg == "--progress") {
            progress = true;
        } else if (arg == "--all") {
            allCharacters = true;
        } else if (arg == "--team" && i + 1 < argc) {
            teamIds = TextUtil::split(argv[++i], ',');
        } else if (arg == "--level" && i + 1 < argc) {
            forcedLevel = std::atoi(argv[++i]);
        } else if (arg == "--seed" && i + 1 < argc) {
            seed = std::atoi(argv[++i]);
        } else if (arg == "--battle" && i + 1 < argc) {
            battleId = argv[++i];
        } else if (arg == "--sim" && i + 1 < argc) {
            simId = argv[++i];
            if (i + 1 < argc) {
                simCount = std::atoi(argv[++i]);
            }
        }
    }

    if (selftest) {
        int failures = SelfTest::run();
        Console::shutdown();
        return failures == 0 ? 0 : 1;
    }

    if (progress) {
        Roster roster;
        LevelManager levels;
        const std::vector<LevelDef>& allLevels = levels.all();
        int victories = 0;
        for (std::size_t i = 0; i < allLevels.size(); ++i) {
            Rng rng(static_cast<unsigned int>(seed + static_cast<int>(i) + 1));
            Battle battle(roster, allLevels[i], rng, true, nullptr, nullptr, false);
            BattleResult result = battle.run();
            if (result == BattleResult::VICTORY) {
                ++victories;
                if (!allLevels[i].joinCharacter.empty()) {
                    roster.join(allLevels[i].joinCharacter);
                }
                roster.growParticipants();
                std::string levelsText;
                const std::vector<std::string>& team = roster.team();
                for (std::size_t j = 0; j < team.size(); ++j) {
                    if (j > 0) {
                        levelsText += "/";
                    }
                    levelsText += std::to_string(roster.levelOf(team[j]));
                }
                std::cout << allLevels[i].id << " 胜利  回合 " << battle.round()
                          << "  队伍：" << roster.teamSummary() << "  Lv." << levelsText << "\n";
            } else {
                std::cout << allLevels[i].id << " 失败  队伍：" << roster.teamSummary() << "\n";
            }
        }
        std::cout << "\n进度模拟完成：" << victories << "/" << allLevels.size() << " 关胜利\n";
        Console::shutdown();
        return 0;
    }

    if (!battleId.empty()) {
        BattleResult result = runAutoBattle(battleId, seed, true, allCharacters, teamIds, forcedLevel);
        std::cout << "\n战斗结果：";
        if (result == BattleResult::VICTORY) {
            std::cout << "胜利\n";
        } else if (result == BattleResult::DEFEAT) {
            std::cout << "失败\n";
        } else {
            std::cout << "中断\n";
        }
        Console::shutdown();
        return result == BattleResult::VICTORY ? 0 : 1;
    }

    if (!simId.empty()) {
        if (simCount <= 0) {
            simCount = 20;
        }
        int victories = 0;
        for (int i = 0; i < simCount; ++i) {
            BattleResult result = runAutoBattle(simId, seed + i + 1, false, allCharacters, teamIds, forcedLevel);
            if (result == BattleResult::VICTORY) {
                ++victories;
            }
        }
        std::cout << "关卡 " << simId << " 模拟 " << simCount << " 场，胜利 "
                  << victories << " 场，胜率 "
                  << (100.0 * victories / static_cast<double>(simCount)) << "%\n";
        Console::shutdown();
        return 0;
    }

    (void)autoBattle;

    Game game;
    game.run();
    Console::shutdown();
    return 0;
}
