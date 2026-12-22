#include "Game.hpp"

#include "../battle/Battle.hpp"
#include "../core/Console.hpp"
#include "../core/Rng.hpp"
#include "../model/Characters.hpp"
#include "../model/Unit.hpp"
#include "StoryRepository.hpp"
#include "../ui/ConsoleUI.hpp"

#include <iostream>
#include <string>
#include <vector>

Game::Game()
    : roster_(),
      levels_(),
      saveData_(),
      currentSlot_(1),
      hasProgress_(false),
      ui_(nullptr) {
}

void Game::run() {
    ConsoleUI ui(*this);
    ui_ = &ui;
    ui.mainMenu();
    ui_ = nullptr;
}

bool Game::newGame(int slot) {
    if (slot < 1 || slot > 3) {
        return false;
    }
    roster_.resetNewGame();
    saveData_ = SaveData();
    currentSlot_ = slot;
    saveData_.team = roster_.team();
    saveCurrent();
    hasProgress_ = true;

    Console::clear();
    std::cout << "新游戏已创建（存档槽 " << slot << "）。\n";
    std::cout << "初始队伍：" << roster_.teamSummary() << "\n";
    Console::waitEnter("按 Enter 开始...");
    return true;
}

bool Game::loadSlot(int slot) {
    SaveData data;
    std::string error;
    if (!SaveManager::load(slot, data, error)) {
        Console::clear();
        std::cout << "读取存档失败：" << error << "\n";
        Console::waitEnter("按 Enter 继续...");
        return false;
    }

    roster_.resetNewGame();
    for (std::map<std::string, int>::const_iterator it = data.levels.begin(); it != data.levels.end(); ++it) {
        if (!roster_.has(it->first)) {
            roster_.join(it->first);
        }
        roster_.setLevel(it->first, it->second);
    }
    if (!roster_.setTeam(data.team)) {
        Console::clear();
        std::cout << "读取存档失败：队伍数据无效。\n";
        Console::waitEnter("按 Enter 继续...");
        return false;
    }

    saveData_ = data;
    currentSlot_ = slot;
    hasProgress_ = true;

    Console::clear();
    std::cout << "读取存档成功。\n";
    std::cout << "当前队伍：" << roster_.teamSummary() << "\n";
    Console::waitEnter("按 Enter 继续...");
    return true;
}

bool Game::saveCurrent() {
    SaveData data = saveData_;
    data.team = roster_.team();
    data.levels.clear();
    std::vector<std::string> ids = roster_.allIds();
    for (std::size_t i = 0; i < ids.size(); ++i) {
        data.levels[ids[i]] = roster_.levelOf(ids[i]);
    }

    std::string error;
    if (!SaveManager::save(currentSlot_, data, error)) {
        Console::clear();
        std::cout << "保存失败：" << error << "\n";
        Console::waitEnter("按 Enter 继续...");
        return false;
    }
    saveData_ = data;
    return true;
}

void Game::playLevel(const std::string& levelId) {
    const LevelDef* level = levels_.find(levelId);
    if (level == nullptr || ui_ == nullptr) {
        return;
    }

    ui_->showStory(levelId + " 战前", StoryRepository::pre(levelId));

    Rng rng(0);
    Battle::PlayerActionProvider provider = [this](Battle& battle, Unit& unit) {
        return ui_->chooseBattleAction(battle, unit);
    };
    Battle::RenderCallback renderer = [this](Battle& battle) {
        ui_->renderBattle(battle);
    };

    Battle battle(roster_, *level, rng, false, provider, renderer, true);
    BattleResult result = battle.run();

    if (result == BattleResult::ABORTED) {
        return;
    }
    if (result == BattleResult::DEFEAT) {
        ui_->showResult(false, std::vector<std::string>());
        return;
    }

    saveData_.cleared.insert(levelId);
    std::vector<std::string> messages;
    if (!level->joinCharacter.empty()) {
        if (roster_.join(level->joinCharacter)) {
            messages.push_back(CharacterFactory::displayName(level->joinCharacter) + " 加入了队伍！");
        }
    }
    std::vector<std::string> growth = roster_.growParticipants();
    messages.insert(messages.end(), growth.begin(), growth.end());
    if (levelId == "3-4") {
        messages.push_back("全部关卡通关！");
    }

    ui_->showStory(levelId + " 战后", StoryRepository::post(levelId));
    saveCurrent();
    ui_->showResult(true, messages);
}

bool Game::hasProgress() const {
    return hasProgress_;
}

int Game::currentSlot() const {
    return currentSlot_;
}

void Game::setCurrentSlot(int slot) {
    currentSlot_ = slot;
}

Roster& Game::roster() {
    return roster_;
}

const Roster& Game::roster() const {
    return roster_;
}

LevelManager& Game::levels() {
    return levels_;
}

const LevelManager& Game::levels() const {
    return levels_;
}

SaveData& Game::saveData() {
    return saveData_;
}

const SaveData& Game::saveData() const {
    return saveData_;
}
