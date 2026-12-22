from pptx import Presentation
import os
import shutil

ROOT = r"D:\materials\C++\final project"
SRC = os.path.join(ROOT, "slides", "final_presentation.pptx")
DST = os.path.join(ROOT, "slides", "final_presentation_en.pptx")

M = {
    # Slide 1
    "《时钟拾遗》": "Clock Relic (时钟拾遗)",
    "C++11 命令行回合制战斗游戏": "C++11 Turn-Based Combat Game (命令行回合制战斗游戏)",
    "期末项目 · 2026-12-13": "Final Project · 2026-12-13",
    "姓名：俞越    学号：2510061": "Name: Yu Yue (俞越)    Student ID: 2510061",
    "10–15 分钟演示": "10–15 Minute Demo",
    "开场：介绍项目名与目标。演示顺序：目标与清单 → 游戏概览 → 完整流程 → 战斗页 → 规则/元素 → 架构 → 存档 → 测试 → 平衡 → AI 使用 → 总结。":
        "Opening: introduce the project name and goals. Demo order: goals and checklist → game overview → full flow → battle page → rules/elements → architecture → saves → testing → balance → AI usage → summary.",

    # Slide 2
    "项目目标：从设定集到基于C++语言的回合制游戏":
        "Project Goal: From the Setting Collection to a C++ Turn-Based Game",
    "《时钟拾遗》 | C++ 期末项目": "Clock Relic (时钟拾遗) | C++ Final Project",
    "• 6 名角色、7 种敌人、11 个关卡（2-3 双波次）、6 种属性、7 种状态、3 槽存档":
        "• 6 characters, 7 enemy types, 11 stages (2-3 double wave), 6 elements, 7 statuses, 3 save slots",
    "• Windows 命令行三部分 UI；纯 C++11，离线可编译；不依赖第三方 C++ 库":
        "• Windows CLI three-panel UI; pure C++11, offline build; no third-party C++ libraries",
    "• 完整 4–6 步操作流：新游戏/读档 → 关卡/编队 → 战斗 → 图鉴/伤害预估 → 保存/重载":
        "• Complete 4–6 step workflow: New Game/Load → Stage/Team → Battle → Codex/Damage Preview → Save/Reload",
    "• 清单：源码、README、类图/职责表、测试报告、AI 记录、个人材料、幻灯片":
        "• Deliverables: source, README, class diagram/responsibility table, test report, AI log, individual materials, slides",
    "• 重点：OOP 设计、可复现测试、可运行演示":
        "• Focus: OOP design, reproducible tests, runnable demo",
    "强调项目是“按教师清单交付”，不是单纯写游戏；每个要求都有对应文件。":
        "Emphasize delivery against the teacher's checklist, not just writing a game; every requirement maps to a file.",

    # Slide 3
    "清单 → 实现": "Checklist → Implementation",
    "清单要求": "Checklist Requirement",
    "实现": "Implementation",
    "证据": "Evidence",
    "4–6 步操作流": "4–6 step workflow",
    "新游戏/读档 → 关卡/编队 → 战斗 → 图鉴/伤害预估 → 保存/重载":
        "New Game/Load → Stage/Team → Battle → Codex/Damage Preview → Save/Reload",
    "README、现场演示": "README, live demo",
    "≥2 个协作类": "≥2 collaborating classes",
    "design/class_diagram.md": "design/class_diagram_en.md",
    "封装/继承/多态/组合": "Encapsulation/Inheritance/Polymorphism/Composition",
    "抽象 Unit、角色/敌人继承、虚函数、unique_ptr 所有权":
        "Abstract Unit, character/enemy inheritance, virtual functions, unique_ptr ownership",
    "类图 + 代码": "Class diagram + code",
    "≥5 个测试用例": "≥5 test cases",
    "18 个流程/边界/异常用例 + 63 项自测": "18 workflow/boundary/exception cases + 63 self-tests",
    "README/类图/测试/AI 记录": "README/class diagram/tests/AI log",
    "全部提供，可一键复现": "All provided; one-command reproduction",
    "提交物索引": "Submission index",
    "10–15 分钟幻灯片": "10–15 minute slides",
    "本 PPT + 现场演示脚本": "This PPT + live demo script",
    "slides/final_presentation.pptx": "slides/final_presentation_en.pptx",
    "逐项对应教师清单；测试与文档不是补出来的，而是开发过程中同步维护。":
        "Map each checklist item; tests and docs were maintained during development, not added at the end.",

    # Slide 4
    "游戏概览：角色、敌人与关卡": "Game Overview: Characters, Enemies, and Stages",
    "角色": "Character",
    "属性": "Element",
    "大招": "Ultimate",
    "充能": "Charge",
    "阿德勒·阿萨斯": "AdlerAsas (阿德勒·阿萨斯)",
    "暗": "Dark (暗)",
    "空间湮灭（全体伤害）": "Space Annihilation (空间湮灭) (AoE damage)",
    "行动 3 次": "3 actions",
    "陈威": "Chen (陈威)",
    "风": "Wind (风)",
    "涡轮（我方拉条）": "Turbine (涡轮) (ally action advance)",
    "战技 1 次": "1 Skill",
    "王黎": "DawnSpring (王黎)",
    "光": "Light (光)",
    "灵魂升华（我方免伤）": "Soul Ascension (灵魂升华) (ally damage immunity)",
    "战技 2 次": "2 Skills",
    "邱翼": "Winston (邱翼)",
    "冰": "Ice (冰)",
    "封冻（敌方缴械）": "Freeze (封冻) (enemy Disarm)",
    "被攻击 3 次": "3 hits taken",
    "柳日成": "Sun (柳日成)",
    "电": "Electric (电)",
    "精神定罪（敌方内讧）": "Spiritual Conviction (精神定罪) (enemy infighting)",
    "击杀 1 名": "1 kill",
    "徐缥": "Algernon (徐缥)",
    "火": "Fire (火)",
    "艺术鼓舞（我方全体增伤）": "Art Inspiration (艺术鼓舞) (team damage up)",
    "连续 3 回合普攻": "3 consecutive Basic Attacks",
    "• 敌人：草原野兽 / 发狂的市民 / 戏班打手 / 丹右卫兵 / 贵族士兵":
        "• Enemies: Lion (草原野兽) / Citizen (发狂的市民) / theaGuard (戏班打手) / boardGuard (丹右卫兵) / nobGuard (贵族士兵)",
    "• Boss：不死泉阴影（替死，每场 1 次）":
        "• Boss: Spring (不死泉阴影) — Death Substitute (替死), once per battle",
    "• Boss：布劳苏尔（蜕变召唤 3 个贵族士兵，场上最多 5 个）":
        "• Boss: Blossom (布劳苏尔) — Metamorphosis (蜕变) summons 3 nobGuard (贵族士兵), max 5",
    "• 关卡：1-1 ~ 1-4、2-1 ~ 2-3、3-1 ~ 3-4；2-3 双波次":
        "• Stages: 1-1 to 1-4, 2-1 to 2-3, 3-1 to 3-4; 2-3 has two waves",
    "• 角色加入：1-4 王黎、2-1 邱翼、2-3 柳日成、3-2 徐缥":
        "• Joins: 1-4 DawnSpring (王黎), 2-1 Winston (邱翼), 2-3 Sun (柳日成), 3-2 Algernon (徐缥)",
    "角色表可以快速带过；重点讲 3 个充能类型：行动/战技/受击/击杀/连续普攻。":
        "Skim the character table; focus on the charge types: action/skill/hit/kill/consecutive Basic Attacks.",

    # Slide 5
    "完整流程：从主页到自动存档": "Full Flow: From Main Menu to Auto-Save",
    "• 主页 → 新游戏 / 读取存档": "• Main Menu → New Game / Load Save",
    "• 关卡页 → 选择关卡 / 编队 / 图鉴 / 保存":
        "• Stage Select → Choose Stage / Team / Codex / Save",
    "• 剧情页（战前，按 Enter 翻页）→ 进入战斗": "• Story (pre-battle, Enter to page) → Battle",
    "• 战斗页：三栏 UI + 行动菜单 + 目标选择 + 伤害预估":
        "• Battle: three-panel UI + action menu + target selection + damage preview",
    "• 胜利 → 战后剧情 → 角色成长 → 自动存档 → 关卡页":
        "• Victory → post-battle story → growth → auto-save → stage select",
    "• 失败 → 提示 → 返回关卡页（不写进度）": "• Defeat → prompt → stage select (no progress written)",
    "• 退出战斗 → 二次确认 → 返回关卡页": "• Quit battle → confirm → stage select",
    "状态": "State",
    "行为": "Behavior",
    "2-3 第一波清空": "2-3 first wave cleared",
    "进入第二波；保留 HP/充能，清状态，重置冷却":
        "Enter second wave; keep HP/charge, clear statuses, reset cooldowns",
    "失败": "Defeat",
    "不写通关进度；可重试或练级": "No clear progress; retry or grind",
    "重复通关": "Repeat clear",
    "仍获得成长；等级上限 30": "Still gains growth; level cap 30",
    "现场演示时先走新游戏 1-1，再读档 3 展示 3-4；说明失败/退出不会写进度。":
        "Live demo: New Game 1-1, then load slot 3 for 3-4; explain failure/quit do not write progress.",

    # Slide 6
    "战斗页：左预览 / 中战场 / 右日志": "Battle Page: Left Preview / Center Field / Right Log",
    "左：当前/下回合行动顺序": "Left: current/next round action order",
    "中：敌方行 / 我方行 / 行动按钮与目标": "Center: enemy row / ally row / action buttons and targets",
    "右：战斗信息日志": "Right: battle log",
    "中文双宽对齐：displayWidth 忽略 ANSI；宽度不足时三栏自适应；--no-color 兜底。":
        "CJK double-width alignment: displayWidth ignores ANSI; three panels adapt when narrow; --no-color fallback.",
    "这是核心页面。指出左/中/右三栏，以及行动按钮在不可用时仍保留占位。":
        "This is the core page. Point out the left/center/right panels and that unavailable action buttons keep their placeholders.",

    # Slide 7
    "回合与行动顺序": "Rounds and Action Order",
    "• 行动顺序：风 > 电 > 冰 > 火 > 光 > 暗；同属性我方先；同侧按编号":
        "• Order: Wind > Electric > Ice > Fire > Light > Dark; same element: player first; same side: lower position first",
    "• “升腾”覆盖为下回合第一个行动；冻结/思想罪跳过或替换行动":
        "• Ascension (升腾) overrides to first action next round; Freeze (冻结)/Thought Crime (思想罪) skip or replace action",
    "• 战技冷却：释放回合 T，T+1/T+2 不可用，T+3 可用；按全体回合计，冻结也算一回合过去":
        "• Skill cooldown: release at T, T+1/T+2 unavailable, T+3 available; global round count, Freeze still counts",
    "• 大招：满足充能后可攒着不放；Boss 充能后最近一次行动释放，优先于战技":
        "• Ultimate: can be held after charge; boss uses at next action, priority over Skill",
    "• 敌方战技：刷新瞬间随机选择“当前及之后 2 回合”中的一回合释放":
        "• Enemy Skill: at refresh, choose one of current/next 2 rounds",
    "• 2-3 波次：第一波清空后进入第二波；保留 HP/充能，清状态，重置冷却":
        "• 2-3 waves: clear first wave → second; keep HP/charge, clear statuses, reset cooldowns",
    "这里回答课堂最常问的规则：冷却、冻结、升腾、Boss 优先级、波次。":
        "Answer the most common rules questions: cooldown, Freeze, Ascension, boss priority, waves.",

    # Slide 8
    "元素与伤害：一套公式，六种战技": "Elements and Damage: One Formula, Six Skills",
    "最终伤害 = floor( atk × 技能倍率 × 属性倍率 × (1 - dfs) )":
        "Final damage = floor( atk × Skill rate × Element multiplier × (1 - dfs) )",
    "元素": "Element",
    "战技效果": "Skill Effect",
    "克制": "Advantage",
    "总出伤平均分给所有存活敌人": "Total damage split among all living enemies",
    "全部 1.0": "All 1.0",
    "单体 + 燃烧（每回合 5% 最大生命，2 回合）":
        "Single target + Burn (燃烧) (5% max HP per turn, 2 turns)",
    "克电 1.25 / 被冰克 0.8": "vs Electric 1.25 / vs Ice 0.8",
    "单体 + 相邻 50% 溅射 + 冻结": "Single target + 50% adjacent splash + Freeze (冻结)",
    "克火 1.25 / 被电克 0.8": "vs Fire 1.25 / vs Electric 0.8",
    "单体 1.0 + 随机 3 次 0.3（可重复）": "Single 1.0 + 3 random 0.3 hits (can repeat)",
    "克冰 1.25 / 被火克 0.8": "vs Ice 1.25 / vs Fire 0.8",
    "单体 + 相邻 60% 溅射": "Single target + 60% adjacent splash",
    "对光 1.6 / 其余 1.25": "vs Light 1.6 / others 1.25",
    "单体 + 治疗两名血量百分比最低队友": "Single target + heal two lowest-HP allies",
    "对暗 2.0 / 其余 0.8": "vs Dark 2.0 / others 0.8",
    "取整：floor；非零伤害至少 1；缴械/圣光为 0；增伤先乘 atk。":
        "Rounding: floor; non-zero damage at least 1; Disarm (缴械)/Holy Light (圣光) = 0; buffs apply to atk first.",
    "强调风均摊、冰/暗溅射先记录相邻再打主目标、电随机可重复；这是实现里最容易错的点。":
        "Highlight wind split, snapshotting adjacent before main-target Ice/Dark splash, and repeatable Electric hits; these are the most error-prone parts.",

    # Slide 9
    "状态与 Boss 机制": "Statuses and Boss Mechanics",
    "效果": "Effect",
    "持续/消耗": "Duration/Consumption",
    "燃烧": "Burn (燃烧)",
    "行动前受到 5% 最大生命伤害": "5% max HP damage before action",
    "2 回合，可刷新": "2 rounds, refreshable",
    "冻结": "Freeze (冻结)",
    "跳过下一次行动": "Skip next action",
    "消耗一次行动": "Consume one action",
    "升腾": "Ascension (升腾)",
    "下回合第一个行动": "First action next round",
    "圣光": "Holy Light (圣光)",
    "3 个自己的回合内免疫一次伤害，受击即清除":
        "Immune to one damage instance within 3 own turns; cleared on hit",
    "一次伤害 / 3 回合": "One hit / 3 turns",
    "缴械": "Disarm (缴械)",
    "下回合造成 0 伤害": "Deal 0 damage next action",
    "思想罪": "Thought Crime (思想罪)",
    "行动时改为攻击相邻友军": "Action becomes attacking adjacent allies",
    "艺术": "Art (艺术)",
    "全体我方攻击 +30%": "All allies +30% ATK",
    "当前 + 下回合": "Current + next round",
    "• 不死泉阴影：受到致命伤害时自动“替死”，恢复 30% 最大生命，每场 1 次，不消耗行动":
        "• Spring (不死泉阴影): on lethal damage, Death Substitute (替死) restores 30% max HP, once per battle, no action cost",
    "• 布劳苏尔：HP < 60% 且释放过 2 次战技后，下一次行动“蜕变”":
        "• Blossom (布劳苏尔): below 60% HP and after 2 Skills, next action uses Metamorphosis (蜕变)",
    "• 蜕变：召唤 3 个贵族士兵（场上最多 5 个）+ 全体高额伤害":
        "• Metamorphosis (蜕变): summon 3 nobGuard (贵族士兵) (max 5) + high AoE damage",
    "• 实现：Spring 重写 onLethal；Blossom 重写 canUseUltimate / fini_tech / onSkillUsed":
        "• Implementation: Spring overrides onLethal; Blossom overrides canUseUltimate / fini_tech / onSkillUsed",
    "Boss 机制是演示亮点：Spring 的自动复活、Blossom 的召唤上限。":
        "Boss mechanics are demo highlights: Spring auto-revive and Blossom summon cap.",

    # Slide 10
    "OOP 架构：单位、战斗、流程分层": "OOP Architecture: Unit, Battle, and Flow Layers",
    "• 封装：数值/状态/冷却私有；Roster 管生命周期；SaveManager 管格式":
        "• Encapsulation: stats/statuses/cooldowns private; Roster manages lifetime; SaveManager manages format",
    "• 继承：Unit → Character → 6 角色；Unit → Enemy → Spring/Blossom":
        "• Inheritance: Unit → Character → 6 characters; Unit → Enemy → Spring/Blossom",
    "• 多态：normal_atk / common_tech / fini_tech；状态钩子；onLethal":
        "• Polymorphism: normal_atk / common_tech / fini_tech; status hooks; onLethal",
    "• 组合：Battle 拥有单位；Unit 拥有状态；Roster 拥有角色":
        "• Composition: Battle owns units; Unit owns statuses; Roster owns characters",
    "• 所有权：unique_ptr + 虚析构 + 删除拷贝；战斗克隆，死亡不销毁名册":
        "• Ownership: unique_ptr + virtual destructor + deleted copy; battle clones, death does not destroy roster",
    "• C++11：enum class / override / STL / function / lambda / mt19937":
        "• C++11: enum class / override / STL / function / lambda / mt19937",
    "对照类图讲三层：Game/Roster 流程层、Battle 战斗层、Unit/Status 模型层。":
        "Walk through three layers with the class diagram: Game/Roster flow, Battle combat, Unit/Status model.",

    # Slide 11
    "存档与成长：可校验、可复现、可练级": "Save and Growth: Validated, Reproducible, Farmable",
    "• 3 个文本存档槽：sample_data/save_slot1~3.txt":
        "• 3 text save slots: sample_data/save_slot1~3.txt",
    "• 字段：version / cleared / team / level.<角色> / story_seen":
        "• Fields: version / cleared / team / level.<character> / story_seen",
    "• 读档校验：版本、角色 id、等级 1–30、队伍 1–3 人、关卡 id；坏档不改变内存状态":
        "• Load validation: version, character id, level 1–30, team 1–3, stage id; bad save leaves memory unchanged",
    "• 写入：先写 .tmp，再 remove + rename；避免半截存档":
        "• Write: .tmp first, then remove + rename; avoids partial saves",
    "• 成长：每次通关 3 名参战角色 +1 级；atk +8%、maxHP +10%、dfs +0.005（上限 0.8）":
        "• Growth: 3 participating characters +1 level per clear; atk +8%, maxHP +10%, dfs +0.005 (cap 0.8)",
    "• 等级上限 30；可重复挑战已通关关卡练级；3-4 需要约 Lv.16 或换队":
        "• Level cap 30; replay cleared stages to grind; 3-4 needs about Lv.16 or a different team",
    "现场可打开 sample_data/save_slot3.txt 展示格式；说明坏档测试。":
        "Open sample_data/save_slot3.txt to show the format; explain the corrupt-save test.",

    # Slide 12
    "测试结果：63 项自测 + 18 个用例": "Test Results: 63 Self-Tests + 18 Cases",
    "测试类型": "Test Type",
    "覆盖": "Coverage",
    "结果": "Result",
    "初始化": "Initialization",
    "新游戏、名册、等级、1-1 解锁": "New game, roster, level, 1-1 unlocked",
    "拒绝操作": "Rejected operations",
    "未解锁关卡、未充能大招、空/重复编队":
        "Locked stage, uncharged Ultimate, empty/duplicate team",
    "存档-重启-读档": "Save–Restart–Load",
    "三槽、字段一致、坏档拒绝": "3 slots, field consistency, corrupt save rejected",
    "边界": "Boundary",
    "伤害恰好致死、HP=0、冷却 T+3、充能 3、召唤上限 5":
        "Exact lethal damage, HP=0, cooldown T+3, charge 3, summon cap 5",
    "非法输入": "Invalid input",
    "非数字菜单、目标 0/99、损坏存档": "Non-numeric menu, target 0/99, corrupt save",
    "属性/状态/Boss": "Element/Status/Boss",
    "6×6 矩阵、7 状态、Spring 替死、Blossom 大招":
        "6×6 matrix, 7 statuses, Spring (不死泉阴影) Death Substitute, Blossom (布劳苏尔) Ultimate",
    "波次/成长/随机": "Waves/Growth/Random",
    "2-3 双波次、升腾时序、30 级上限、同 seed 复现":
        "2-3 double wave, Ascension timing, level 30 cap, same-seed reproducibility",
    "内置自测通过": "Self-tests passed",
    "18 个流程/边界/异常用例": "18 workflow/boundary/exception cases",
    "复现：--selftest / tests\\run_tests.ps1": "Reproduce: --selftest / tests\\run_tests.ps1",
    "展示 tests/test_results.md 的表格；说明同 seed 哈希一致。":
        "Show the table in tests/test_results.md; explain same-seed hash consistency.",

    # Slide 13
    "数值平衡：标准难度与练级曲线": "Balance: Standard Difficulty and Grinding Curve",
    "关卡": "Stage",
    "自动战斗回合": "Auto-Battle Rounds",
    "说明": "Notes",
    "教学关；2 人队伍": "Tutorial; 2-character team",
    "Spring 替死；需要稳定输出": "Spring (不死泉阴影) Death Substitute; needs steady damage",
    "双波次；建议先练级/换队": "Double wave; grind or change team",
    "卫兵小队；元素克制明显": "Guard squad; element advantage matters",
    "最终 Boss；Lv.16 约 80% 自动胜率": "Final boss; ~80% auto win at Lv.16",
    "• 自动进度模拟：10/11 关胜利；3-4 需要约 Lv.16 或重复挑战练级":
        "• Auto progress: 10/11 stages cleared; 3-4 needs about Lv.16 or replay grinding",
    "• 可重复成长 + 等级上限 30：既允许练级，又避免数值无限膨胀":
        "• Repeatable growth + level cap 30: allows grinding without infinite inflation",
    "• 所有数值集中在 Balance.hpp 与 LevelManager 的关卡倍率":
        "• All values centralized in Balance.hpp and LevelManager multipliers",
    "• 测试命令：--progress / --sim / --battle --all --team --level":
        "• Test commands: --progress / --sim / --battle --all --team --level",
    "诚实说明 3-4 的难度尖峰与练级设计；这不是“卡关”，而是可选的成长路径。":
        "Honestly explain the 3-4 difficulty spike and grind design; it is an optional growth path, not a hard block.",

    # Slide 16
    "AI 使用与验证：可解释、可复现": "AI Usage and Verification: Explainable, Reproducible",
    "• 工具：DeepSeek V4 Flash（DSH 会话）；本地 g++ / PowerShell / Python 负责编译与验证":
        "• Tools: DeepSeek V4 Flash (DSH session); local g++ / PowerShell / Python for build and verification",
    "• AI 参与：代码指导与BUG修复、测试脚本、文档与幻灯片初稿":
        "• AI involvement: code guidance and bug fixes, test scripts, documentation and slide drafts",
    "• 学生：设定集、规则裁定、交付范围、验收与演示、人工测试与BUG反馈、部分类与对象设计、剧情设计、文件人工校验与修改":
        "• Student: setting collection, rule decisions, delivery scope, acceptance and demo, manual testing and bug reports, part of class/object design, story design, manual file review and edits",
    "• 验证：-std=c++11 -Wall -Wextra 编译；63 项自测；4 场自动战斗；6 组交互流程；同 seed 复现":
        "• Verification: -std=c++11 -Wall -Wextra build; 63 self-tests; 4 auto battles; 6 interactive flows; same-seed reproducibility",
    "• 记录：ai_source_log.md 逐文件列出参与内容与验证步骤":
        "• Record: ai_source_log.md lists per-file involvement and verification",
    "• 声明：AI 生成代码均经编译/测试/人工检查；能解释关键类与函数":
        "• Statement: AI-generated code was built/tested/manually reviewed; key classes and functions can be explained",
    "按课程要求如实说明 AI 参与；强调不是“复制粘贴”，而是经过验证的工程产物。":
        "Explain AI involvement honestly per course requirements; emphasize verified engineering work, not copy-paste.",

    # Slide 17
    "总结与 Q&A": "Summary and Q&A",
    "• 完成：6 角色 / 7 敌人 / 11 关 / 6 元素 / 7 状态 / 3 槽存档 / 三栏 UI":
        "• Delivered: 6 characters / 7 enemies / 11 stages / 6 elements / 7 statuses / 3 save slots / three-panel UI",
    "• OOP：封装、继承、多态、组合、所有权、异常安全":
        "• OOP: encapsulation, inheritance, polymorphism, composition, ownership, exception safety",
    "• 测试：63 项自测 + 18 个用例；固定 seed 可复现":
        "• Testing: 63 self-tests + 18 cases; fixed-seed reproducible",
    "• 文档：README、类图/职责表、测试报告、AI 记录、个人材料、幻灯片":
        "• Docs: README, class diagram/responsibility table, test report, AI log, individual materials, slides",
    "• 下一步（如有时间）：更多剧情、音效、图形化 UI、更多关卡与角色":
        "• Next (if time): more story, sound, graphical UI, more stages and characters",
    "谢谢！": "Thank you!",
    "欢迎提问": "Questions welcome",
    "现场演示": "Live demo",
    "预留 3-5 分钟提问；如时间不足，直接演示 1-1 与读档 3。":
        "Leave 3–5 minutes for Q&A; if short on time, demo 1-1 and load slot 3.",
}


def set_paragraph(p, text):
    if not text:
        return
    if p.runs:
        p.runs[0].text = text
        for run in p.runs[1:]:
            run._r.getparent().remove(run._r)
    else:
        p.add_run().text = text


def translate_shape(shape):
    if shape.has_text_frame:
        for p in shape.text_frame.paragraphs:
            if p.text in M:
                set_paragraph(p, M[p.text])
    if shape.has_table:
        for row in shape.table.rows:
            for cell in row.cells:
                for p in cell.text_frame.paragraphs:
                    if p.text in M:
                        set_paragraph(p, M[p.text])


def main():
    shutil.copyfile(SRC, DST)
    prs = Presentation(DST)
    for slide in prs.slides:
        for shape in slide.shapes:
            translate_shape(shape)
        if slide.has_notes_slide:
            notes = slide.notes_slide.notes_text_frame
            if notes.text in M:
                notes.text = M[notes.text]
    prs.save(DST)
    print("wrote", DST)

    # report remaining CJK text
    prs = Presentation(DST)
    remaining = []
    for idx, slide in enumerate(prs.slides, 1):
        for shape in slide.shapes:
            if shape.has_text_frame:
                for p in shape.text_frame.paragraphs:
                    if any("\u4e00" <= ch <= "\u9fff" for ch in p.text):
                        remaining.append((idx, shape.name, p.text))
            if shape.has_table:
                for row in shape.table.rows:
                    for cell in row.cells:
                        for p in cell.text_frame.paragraphs:
                            if any("\u4e00" <= ch <= "\u9fff" for ch in p.text):
                                remaining.append((idx, shape.name, p.text))
        if slide.has_notes_slide:
            notes = slide.notes_slide.notes_text_frame.text
            if any("\u4e00" <= ch <= "\u9fff" for ch in notes):
                remaining.append((idx, "NOTES", notes))
    print("remaining CJK paragraphs:", len(remaining))
    for item in remaining:
        print(item)


if __name__ == "__main__":
    main()
