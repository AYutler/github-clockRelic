#pragma once

#include "LevelManager.hpp"
#include "Roster.hpp"
#include "SaveManager.hpp"

#include <string>

class ConsoleUI;

// 顶层状态机：主菜单、新游戏/读档、关卡流程、成长与自动存档。
class Game {
public:
    Game();
    void run();

    bool newGame(int slot);
    bool loadSlot(int slot);
    bool saveCurrent();
    void playLevel(const std::string& levelId);

    bool hasProgress() const;
    int currentSlot() const;
    void setCurrentSlot(int slot);

    Roster& roster();
    const Roster& roster() const;
    LevelManager& levels();
    const LevelManager& levels() const;
    SaveData& saveData();
    const SaveData& saveData() const;

private:
    Roster roster_;
    LevelManager levels_;
    SaveData saveData_;
    int currentSlot_;
    bool hasProgress_;
    ConsoleUI* ui_;
};
