#include "ElementRules.hpp"

double ElementRules::multiplier(Element attacker, Element defender) {
    // 行：攻击方；列：承受方。顺序 WIND, ELECTRIC, ICE, FIRE, LIGHT, DARK。
    static const double table[6][6] = {
        {1.00, 1.00, 1.00, 1.00, 1.00, 1.00}, // 风：对任何属性均为 1
        {1.00, 1.00, 1.25, 0.80, 1.00, 1.00}, // 电：克冰 1.25，被火克制 0.8
        {1.00, 0.80, 1.00, 1.25, 1.00, 1.00}, // 冰：克火 1.25，被电克制 0.8
        {1.00, 1.25, 0.80, 1.00, 1.00, 1.00}, // 火：克电 1.25，被冰克制 0.8
        {0.80, 0.80, 0.80, 0.80, 0.80, 2.00}, // 光：对暗 2.0，其余 0.8
        {1.25, 1.25, 1.25, 1.25, 1.60, 1.25}  // 暗：对光 1.6，其余 1.25
    };
    int a = static_cast<int>(attacker);
    int d = static_cast<int>(defender);
    if (a < 0 || a > 5 || d < 0 || d > 5) {
        return 1.0;
    }
    return table[a][d];
}

int ElementRules::priority(Element element) {
    return static_cast<int>(element);
}

std::string ElementRules::name(Element element) {
    switch (element) {
        case Element::WIND:
            return "风";
        case Element::ELECTRIC:
            return "电";
        case Element::ICE:
            return "冰";
        case Element::FIRE:
            return "火";
        case Element::LIGHT:
            return "光";
        case Element::DARK:
            return "暗";
    }
    return "?";
}

std::string ElementRules::colorCode(Element element) {
    switch (element) {
        case Element::WIND:
            return "32";
        case Element::ELECTRIC:
            return "33";
        case Element::ICE:
            return "36";
        case Element::FIRE:
            return "31";
        case Element::LIGHT:
            return "37";
        case Element::DARK:
            return "35";
    }
    return "";
}
