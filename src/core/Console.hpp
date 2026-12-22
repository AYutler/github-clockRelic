#pragma once

#include <string>

// 控制台初始化 / 清屏 / 颜色 / 输入封装。
class Console {
public:
    static void init();
    static void shutdown();

    static void clear();
    static void setColorEnabled(bool enabled);
    static bool colorEnabled();
    static void setClearEnabled(bool enabled);
    static void setInteractive(bool interactive);
    static bool interactive();

    static std::string readLine(const std::string& prompt);
    static void waitEnter(const std::string& prompt = "按 Enter 继续...");
    static std::string color(const std::string& text, const std::string& code);
    static int width();
    static bool eof();
};
