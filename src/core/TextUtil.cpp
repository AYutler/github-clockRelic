#include "TextUtil.hpp"

#include <cstdlib>
#include <cctype>

namespace {

// 从 UTF-8 字符串的 position 处解出一个码点；非法字节按单字节处理。
unsigned int decodeUtf8(const std::string& text, std::size_t& position) {
    unsigned char first = static_cast<unsigned char>(text[position]);
    if (first < 0x80) {
        ++position;
        return first;
    }

    int extra = 0;
    unsigned int code = 0;
    if ((first & 0xE0) == 0xC0) {
        extra = 1;
        code = first & 0x1F;
    } else if ((first & 0xF0) == 0xE0) {
        extra = 2;
        code = first & 0x0F;
    } else if ((first & 0xF8) == 0xF0) {
        extra = 3;
        code = first & 0x07;
    } else {
        ++position;
        return 0xFFFD;
    }

    if (position + static_cast<std::size_t>(extra) >= text.size()) {
        ++position;
        return 0xFFFD;
    }
    for (int i = 1; i <= extra; ++i) {
        unsigned char next = static_cast<unsigned char>(text[position + static_cast<std::size_t>(i)]);
        if ((next & 0xC0) != 0x80) {
            ++position;
            return 0xFFFD;
        }
        code = (code << 6) | (next & 0x3F);
    }
    position += static_cast<std::size_t>(extra) + 1;
    return code;
}

int codePointWidth(unsigned int code) {
    if (code == 0) {
        return 0;
    }
    if (code < 32 && code != '\t') {
        return 0;
    }
    if (code == '\t') {
        return 4;
    }
    // 组合字符
    if ((code >= 0x0300 && code <= 0x036F) ||
        (code >= 0x1AB0 && code <= 0x1AFF) ||
        (code >= 0x1DC0 && code <= 0x1DFF) ||
        (code >= 0x20D0 && code <= 0x20FF) ||
        (code >= 0xFE20 && code <= 0xFE2F)) {
        return 0;
    }
    // CJK 与全角字符
    if ((code >= 0x1100 && code <= 0x115F) ||
        (code >= 0x2E80 && code <= 0xA4CF) ||
        (code >= 0xAC00 && code <= 0xD7A3) ||
        (code >= 0xF900 && code <= 0xFAFF) ||
        (code >= 0xFE10 && code <= 0xFE19) ||
        (code >= 0xFE30 && code <= 0xFE6F) ||
        (code >= 0xFF00 && code <= 0xFF60) ||
        (code >= 0xFFE0 && code <= 0xFFE6) ||
        (code >= 0x1F300 && code <= 0x1F64F) ||
        (code >= 0x1F900 && code <= 0x1F9FF) ||
        (code >= 0x20000 && code <= 0x3FFFD)) {
        return 2;
    }
    return 1;
}

} // namespace

namespace TextUtil {

std::size_t utf8Length(const std::string& text) {
    std::size_t count = 0;
    for (std::size_t i = 0; i < text.size();) {
        decodeUtf8(text, i);
        ++count;
    }
    return count;
}

int displayWidth(const std::string& text) {
    int width = 0;
    for (std::size_t i = 0; i < text.size();) {
        unsigned int code = decodeUtf8(text, i);
        if (code == 0x1B) {
            // 跳过 ANSI 颜色序列，避免把转义字符算进显示宽度。
            while (i < text.size() && text[i] != 'm') {
                ++i;
            }
            if (i < text.size()) {
                ++i;
            }
            continue;
        }
        width += codePointWidth(code);
    }
    return width;
}

std::string truncate(const std::string& text, int width) {
    if (width <= 0) {
        return "";
    }
    std::string result;
    int used = 0;
    for (std::size_t i = 0; i < text.size();) {
        std::size_t start = i;
        unsigned int code = decodeUtf8(text, i);
        int w = codePointWidth(code);
        if (used + w > width) {
            break;
        }
        result.append(text, start, i - start);
        used += w;
    }
    return result;
}

std::string padRight(const std::string& text, int width) {
    std::string result = text;
    int current = displayWidth(result);
    if (current < width) {
        result += std::string(static_cast<std::size_t>(width - current), ' ');
    }
    return result;
}

std::string padLeft(const std::string& text, int width) {
    int current = displayWidth(text);
    if (current >= width) {
        return text;
    }
    return std::string(static_cast<std::size_t>(width - current), ' ') + text;
}

std::string repeat(const std::string& text, int times) {
    std::string result;
    for (int i = 0; i < times; ++i) {
        result += text;
    }
    return result;
}

std::vector<std::string> wrap(const std::string& text, int width) {
    std::vector<std::string> lines;
    if (width <= 0) {
        lines.push_back("");
        return lines;
    }

    std::string current;
    int currentWidth = 0;
    for (std::size_t i = 0; i < text.size();) {
        std::size_t start = i;
        unsigned int code = decodeUtf8(text, i);
        if (code == '\n') {
            lines.push_back(current);
            current.clear();
            currentWidth = 0;
            continue;
        }
        int w = codePointWidth(code);
        if (currentWidth + w > width && !current.empty()) {
            lines.push_back(current);
            current.clear();
            currentWidth = 0;
        }
        current.append(text, start, i - start);
        currentWidth += w;
    }
    lines.push_back(current);
    return lines;
}

std::string trim(const std::string& text) {
    std::size_t begin = 0;
    std::size_t end = text.size();
    while (begin < end && std::isspace(static_cast<unsigned char>(text[begin])) != 0) {
        ++begin;
    }
    while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1])) != 0) {
        --end;
    }
    return text.substr(begin, end - begin);
}

bool parseInt(const std::string& text, int& value) {
    std::string cleaned = trim(text);
    if (cleaned.empty()) {
        return false;
    }
    char* end = nullptr;
    long parsed = std::strtol(cleaned.c_str(), &end, 10);
    if (end == cleaned.c_str() || *end != '\0') {
        return false;
    }
    if (parsed < -2147483647L || parsed > 2147483647L) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

std::vector<std::string> split(const std::string& text, char delimiter) {
    std::vector<std::string> parts;
    std::string current;
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (text[i] == delimiter) {
            parts.push_back(current);
            current.clear();
        } else {
            current.push_back(text[i]);
        }
    }
    parts.push_back(current);
    return parts;
}

std::string join(const std::vector<std::string>& parts, const std::string& separator) {
    std::string result;
    for (std::size_t i = 0; i < parts.size(); ++i) {
        if (i > 0) {
            result += separator;
        }
        result += parts[i];
    }
    return result;
}

} // namespace TextUtil
