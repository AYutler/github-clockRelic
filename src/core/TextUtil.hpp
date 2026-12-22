#pragma once

#include <string>
#include <vector>

// UTF-8 文本工具。Windows 控制台里中文占两列，所有排版都必须按显示宽度计算。
namespace TextUtil {

std::size_t utf8Length(const std::string& text);
int displayWidth(const std::string& text);
std::string truncate(const std::string& text, int width);
std::string padRight(const std::string& text, int width);
std::string padLeft(const std::string& text, int width);
std::string repeat(const std::string& text, int times);
std::vector<std::string> wrap(const std::string& text, int width);
std::string trim(const std::string& text);
bool parseInt(const std::string& text, int& value);
std::vector<std::string> split(const std::string& text, char delimiter);
std::string join(const std::vector<std::string>& parts, const std::string& separator);

} // namespace TextUtil
