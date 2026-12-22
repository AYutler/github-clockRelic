#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>

class Character;

// 角色名册：拥有全部已加入角色，维护等级与上阵队伍。
class Roster {
public:
    Roster();
    ~Roster();

    Roster(const Roster&) = delete;
    Roster& operator=(const Roster&) = delete;

    void resetNewGame();
    bool join(const std::string& id);
    bool has(const std::string& id) const;
    Character* find(const std::string& id);
    const Character* find(const std::string& id) const;

    std::vector<std::string> allIds() const;
    std::size_t size() const;

    bool setTeam(const std::vector<std::string>& ids);
    const std::vector<std::string>& team() const;
    std::string teamSummary() const;

    int levelOf(const std::string& id) const;
    void setLevel(const std::string& id, int level);
    std::vector<std::string> growParticipants();

    std::vector<std::unique_ptr<Character>> createBattleTeam() const;

private:
    std::vector<std::unique_ptr<Character>> characters_;
    std::map<std::string, int> levels_;
    std::vector<std::string> team_;
};
