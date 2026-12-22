#pragma once

#include <map>
#include <set>
#include <string>
#include <vector>

struct SaveData {
    int version;
    std::set<std::string> cleared;
    std::vector<std::string> team;
    std::map<std::string, int> levels;
    std::set<std::string> storySeen;

    SaveData() : version(1) {
    }
};

// 文本存档：版本校验、字段校验、临时文件 + 替换，避免写坏原档。
class SaveManager {
public:
    static std::string slotPath(int slot);
    static bool exists(int slot);
    static bool save(int slot, const SaveData& data, std::string& error);
    static bool load(int slot, SaveData& data, std::string& error);
    static bool saveFile(const std::string& path, const SaveData& data, std::string& error);
    static bool loadFile(const std::string& path, SaveData& data, std::string& error);
    static bool validate(const SaveData& data, std::string& error);
};
