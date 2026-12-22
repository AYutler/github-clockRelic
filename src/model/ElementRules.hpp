#pragma once

#include "Types.hpp"

#include <string>

// 元素规则：克制倍率、行动优先级、显示名与颜色。
class ElementRules {
public:
    static double multiplier(Element attacker, Element defender);
    static int priority(Element element);
    static std::string name(Element element);
    static std::string colorCode(Element element);
};
