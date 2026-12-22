#pragma once

#include <string>

// 剧情仓库：占位文本，后续只需改这里即可替换每关剧情。
class StoryRepository {
public:
    static std::string pre(const std::string& levelId);
    static std::string post(const std::string& levelId);
};
