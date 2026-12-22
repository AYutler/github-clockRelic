#pragma once

// 所有可调数值集中在这里，方便统一修改。
namespace Balance {

const int MAX_LEVEL = 30;
const int SKILL_COOLDOWN = 3;

// 成长（按基础值线性叠加）
const double GROWTH_ATK = 0.08;
const double GROWTH_HP = 0.10;
const double GROWTH_DFS = 0.005;
const double MAX_DFS = 0.80;

// 战技倍率
const double WIND_SKILL_RATE = 2.40;
const double FIRE_SKILL_RATE = 1.60;
const double ICE_SKILL_RATE = 1.80;
const double ICE_SPLASH_RATIO = 0.50;
const double ELECTRIC_MAIN_RATE = 1.00;
const double ELECTRIC_RANDOM_RATE = 0.30;
const int ELECTRIC_RANDOM_HITS = 3;
const double DARK_SKILL_RATE = 1.70;
const double DARK_SPLASH_RATIO = 0.60;
const double LIGHT_SKILL_RATE = 1.50;
const double LIGHT_HEAL_RATE = 1.50;

// 状态
const double BURN_MAX_HP_RATIO = 0.05;
const double ART_ATK_MULTIPLIER = 1.30;

// 大招
const double ADLER_ULT_RATE = 1.80;
const double BLOSSOM_ULT_RATE = 1.50;
const double THOUGHT_CRIME_RATE = 0.50;
const double SPRING_REVIVE_RATIO = 0.30;
const int BLOSSOM_MAX_GUARDS = 5;
const int BLOSSOM_SUMMON_COUNT = 3;

} // namespace Balance
