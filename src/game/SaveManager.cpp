#include "SaveManager.hpp"

#include "../core/TextUtil.hpp"
#include "../data/Balance.hpp"
#include "../model/Characters.hpp"
#include "LevelManager.hpp"

#include <cstdio>
#include <fstream>
#include <set>
#include <sstream>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace {

std::string joinSet(const std::set<std::string>& values) {
    std::string result;
    for (std::set<std::string>::const_iterator it = values.begin(); it != values.end(); ++it) {
        if (!result.empty()) {
            result += ",";
        }
        result += *it;
    }
    return result;
}

std::string joinVector(const std::vector<std::string>& values) {
    std::string result;
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i > 0) {
            result += ",";
        }
        result += values[i];
    }
    return result;
}

std::set<std::string> parseSet(const std::string& text) {
    std::set<std::string> result;
    if (text.empty()) {
        return result;
    }
    std::string current;
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (text[i] == ',') {
            if (!current.empty()) {
                result.insert(current);
            }
            current.clear();
        } else {
            current.push_back(text[i]);
        }
    }
    if (!current.empty()) {
        result.insert(current);
    }
    return result;
}

std::vector<std::string> parseVector(const std::string& text) {
    std::vector<std::string> result;
    if (text.empty()) {
        return result;
    }
    std::string current;
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (text[i] == ',') {
            if (!current.empty()) {
                result.push_back(current);
            }
            current.clear();
        } else {
            current.push_back(text[i]);
        }
    }
    if (!current.empty()) {
        result.push_back(current);
    }
    return result;
}

std::set<std::string> knownCharacters() {
    std::vector<std::string> ids = CharacterFactory::allIds();
    return std::set<std::string>(ids.begin(), ids.end());
}

} // namespace

std::string SaveManager::slotPath(int slot) {
    if (slot < 1 || slot > 3) {
        return "";
    }
    return "sample_data/save_slot" + std::to_string(slot) + ".txt";
}

bool SaveManager::exists(int slot) {
    std::string path = slotPath(slot);
    if (path.empty()) {
        return false;
    }
    std::ifstream input(path.c_str());
    return input.is_open();
}

bool SaveManager::save(int slot, const SaveData& data, std::string& error) {
    std::string path = slotPath(slot);
    if (path.empty()) {
        error = "存档槽编号必须是 1-3";
        return false;
    }
    return saveFile(path, data, error);
}

bool SaveManager::saveFile(const std::string& path, const SaveData& data, std::string& error) {
    error.clear();
    if (path.empty()) {
        error = "存档路径为空";
        return false;
    }

#ifdef _WIN32
    CreateDirectoryA("sample_data", nullptr);
#endif

    std::string tempPath = path + ".tmp";
    std::ofstream output(tempPath.c_str(), std::ios::out | std::ios::trunc);
    if (!output.is_open()) {
        error = "无法打开存档文件：" + tempPath;
        return false;
    }

    output << "version=" << data.version << "\n";
    output << "cleared=" << joinSet(data.cleared) << "\n";
    output << "team=" << joinVector(data.team) << "\n";
    for (std::map<std::string, int>::const_iterator it = data.levels.begin(); it != data.levels.end(); ++it) {
        output << "level." << it->first << "=" << it->second << "\n";
    }
    output << "story_seen=" << joinSet(data.storySeen) << "\n";

    if (!output.good()) {
        output.close();
        std::remove(tempPath.c_str());
        error = "写入存档失败";
        return false;
    }
    output.close();

    std::remove(path.c_str());
    if (std::rename(tempPath.c_str(), path.c_str()) != 0) {
        std::remove(tempPath.c_str());
        error = "替换存档文件失败";
        return false;
    }
    return true;
}

bool SaveManager::load(int slot, SaveData& data, std::string& error) {
    std::string path = slotPath(slot);
    if (path.empty()) {
        error = "存档槽编号必须是 1-3";
        return false;
    }
    return loadFile(path, data, error);
}

bool SaveManager::loadFile(const std::string& path, SaveData& data, std::string& error) {
    error.clear();
    if (path.empty()) {
        error = "存档路径为空";
        return false;
    }

    std::ifstream input(path.c_str());
    if (!input.is_open()) {
        error = "存档不存在：" + path;
        return false;
    }

    SaveData temp;
    std::string line;
    bool hasVersion = false;
    while (std::getline(input, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);
        }
        if (line.empty()) {
            continue;
        }
        std::size_t equal = line.find('=');
        if (equal == std::string::npos) {
            error = "存档格式错误：缺少 '='";
            return false;
        }
        std::string key = line.substr(0, equal);
        std::string value = line.substr(equal + 1);
        if (key == "version") {
            int version = 0;
            if (!TextUtil::parseInt(value, version)) {
                error = "存档版本号非法";
                return false;
            }
            temp.version = version;
            hasVersion = true;
        } else if (key == "cleared") {
            temp.cleared = parseSet(value);
        } else if (key == "team") {
            temp.team = parseVector(value);
        } else if (key == "story_seen") {
            temp.storySeen = parseSet(value);
        } else if (key.compare(0, 6, "level.") == 0) {
            int level = 0;
            if (!TextUtil::parseInt(value, level)) {
                error = "角色等级非法：" + key;
                return false;
            }
            temp.levels[key.substr(6)] = level;
        }
    }

    if (!hasVersion) {
        error = "存档缺少版本号";
        return false;
    }
    if (!validate(temp, error)) {
        return false;
    }

    for (std::size_t i = 0; i < temp.team.size(); ++i) {
        if (temp.levels.find(temp.team[i]) == temp.levels.end()) {
            temp.levels[temp.team[i]] = 1;
        }
    }
    data = temp;
    return true;
}

bool SaveManager::validate(const SaveData& data, std::string& error) {
    error.clear();
    if (data.version != 1) {
        error = "不支持的存档版本";
        return false;
    }
    if (data.team.empty() || data.team.size() > 3) {
        error = "队伍人数必须在 1-3 之间";
        return false;
    }

    std::set<std::string> characters = knownCharacters();
    std::set<std::string> teamSet;
    for (std::size_t i = 0; i < data.team.size(); ++i) {
        if (characters.find(data.team[i]) == characters.end()) {
            error = "队伍中有未知角色：" + data.team[i];
            return false;
        }
        if (!teamSet.insert(data.team[i]).second) {
            error = "队伍中有重复角色";
            return false;
        }
    }

    for (std::map<std::string, int>::const_iterator it = data.levels.begin(); it != data.levels.end(); ++it) {
        if (characters.find(it->first) == characters.end()) {
            error = "存档中有未知角色：" + it->first;
            return false;
        }
        if (it->second < 1 || it->second > Balance::MAX_LEVEL) {
            error = "角色等级超出范围：" + it->first;
            return false;
        }
    }

    for (std::set<std::string>::const_iterator it = data.cleared.begin(); it != data.cleared.end(); ++it) {
        if (!LevelManager::isValidId(*it)) {
            error = "存档中有未知关卡：" + *it;
            return false;
        }
    }
    return true;
}
