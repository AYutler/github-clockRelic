# AI 使用与来源记录（ai_source_log.md）

> 本文件按课程要求记录 AI 工具、参与任务、建议内容与验证步骤，供教师检查。  
> 项目：《时钟拾遗》C++ 期末项目  
> 日期：2026-12  
> 学生：俞越
> 学号：2510061

---

## 1. 使用的 AI 工具

| 工具/模型 | 版本/入口 | 用途 |
|---|---|---|
| DeepSeek V4 Flash | DeepSeek Harness（DSH）会话 | 需求拆解、C++11 代码初稿、测试脚本、文档与幻灯片初稿 |
| 本地 `g++` | 16.2.0 (MinGW-w64) | 编译、警告检查、运行验证（非 AI） |
| PowerShell 5.1 | Windows 10/11 | 构建与自动化测试（非 AI） |
| Python 3.11 + python-pptx / Pillow | 随 DSH 运行时提供 | 生成类图 PNG、终端截图、PPTX（非 AI 代码生成） |

没有使用其他在线代码生成服务；没有把课程提供的私有代码/数据上传到外部网络。

---

## 2. AI 参与的任务与文件

| 文件/模块 | AI 参与内容 | 学生确认的内容 |
|---|---|---|
| `项目规划.md` | 根据《项目大纲.md》《设定集.md》整理任务边界、规则裁定、阶段计划 | 规则编号、优先级、交付物范围 |
| `src/core/*` | `Types`、`Rng`、`TextUtil`、`Console` Debug | UTF-8/中文宽度、Windows 控制台行为 |
| `src/model/Unit.*`、`StatusEffect.*` | 单位基类、七种状态、冷却/充能接口 | 状态时机、冷却语义（按全体回合计） |
| `src/model/Character.*`、`Characters.*` | 成长公式、大招充能 | 角色 id、技能名、充能条件 |
| `src/model/Enemy.*`、`Enemies.*` | Boss 特殊机制 | Boss 条件、召唤上限、技能名 |
| `src/battle/Battle.*` | 回合循环、伤害/治疗、波次、胜负、重定向 | 行动顺序、冻结/思想罪处理、波次保留规则 |
| `src/battle/TurnManager.*` | 行动顺序排序 | 风 > 电 > 冰 > 火 > 光 > 暗；升腾优先 |
| `src/battle/DamageCalculator.*` | 伤害公式、属性倍率、防御 | 取整、最低伤害、缴械/圣光 |
| `src/battle/EnemyAI.*` | 敌方大招优先、战技三回合内随机计划 | 随机目标、Boss 优先级 |
| `src/battle/SkillResolver.*` | 六元素战技效果 | 风均摊、火燃烧、冰/暗溅射、电随机、光治疗 |
| `src/game/Game.*` | 顶层流程、成长、自动存档 | 新游戏/读档/关卡/剧情/结算 |
| `src/game/Roster.*` | 名册、编队、等级、战斗克隆 | 队伍上限 3、只给参战角色成长 |
| `src/game/LevelManager.*` | 11 个关卡、2-3 双波次、敌人倍率 | 关卡数量和配置、角色加入节点 |
| `src/game/SaveManager.*` | 三槽文本存档、校验、原子写 | 存档字段、坏档行为 |
| `src/game/StoryRepository.*` | 1-1 ~ 3-4 剧情文本 | 每关独立键、可编辑位置 |
| `src/ui/ConsoleUI.*`、`BattleRenderer.*` | 菜单、三栏战斗页、输入校验 | 中文宽度、按钮可用状态、目标选择 |
| `src/tests/SelfTest.*` | 63 项自测 | 断言是否覆盖课程要求 |
| `tests/run_tests.ps1`、`tests/inputs/*` | 自动化测试脚本与输入 | 用例是否可复现、日志是否正确 |
| `README.md`、`design/class_diagram.md`、`tests/test_results.md` | 文档初稿 | 内容与代码一致、无夸大 |
| `slides/final_presentation.pptx` | 幻灯片初稿 | 演示顺序、时间控制、截图 |
| `individual_submission/*` | 个人伪代码/贡献报告初稿 | 补充贡献与反思 |

---

## 3. 需求与提示词摘要

学生提供的原始材料：

1. `项目大纲.md`：教师对单人项目的提交要求（4–6 步操作流、至少两个协作类、至少五个测试用例、README、类图/职责表、测试报告、AI 记录、幻灯片、个人材料）。
2. `设定集.md`：游戏主题、六元素、六角色、七敌人、关卡、UI 与流程、角色加入顺序。

学生确认的关键决策：

- 标题《时钟拾遗》。
- 中文三栏制表符界面 + 颜色；UTF-8。
- 3 个存档槽；可重复刷成长；等级上限 30；只给 3 名参战角色成长。
- 剧情：1-1 ~ 3-4 已接入；3-3 / 3-4 的 `- （翻页）` 作为强制分页标记。
- 标准难度；敌人普攻随机选择存活我方。
- 制作 `.pptx` + 类图 PNG。
- 规则调整：战技冷却按全体回合计；邱翼“被攻击”计数包含间接伤害。

AI 在这些约束下生成初稿；学生逐项确认规则与交付范围。

---

## 4. 哪些是 AI 生成，哪些由学生提供

### 4.1 学生提供

- 游戏主题、角色、敌人、关卡、元素关系、技能名、大招条件等**设定内容**。
- 规则裁定中的关键语义（冷却、被攻击计数、成长上限、可重玩等）。
- 交付物范围、演示形式、界面语言。
- 类结构初步逻辑想法与C++实现，交由AI优化与debug。
- 最终验收：编译、试玩、测试结果确认、课堂演示。

### 4.2 AI 生成

- 在上述设定基础上的部分 C++11 代码初稿和部分优化debug（战斗循环、UI、存档、测试）。
- 文档与幻灯片的文字初稿、类图绘制脚本、终端截图脚本。
- 测试用例的初稿与自动化脚本。

---

## 5. 验证与测试步骤

### 5.1 编译验证

```powershell
powershell -ExecutionPolicy Bypass -File .\build.ps1
```

- 使用 `-std=c++11 -O2 -Wall -Wextra`。
- 24 个 `.cpp` 文件全部编译通过，无警告。
- 产物：`build\clock_relic.exe`。

### 5.2 自测

```powershell
.\build\clock_relic.exe --selftest
```

实际结果：`通过 63/63 项`，`SELFTEST PASS`。覆盖元素矩阵、伤害、行动顺序、状态、冷却、边界、充能、圣光持续、徐缥充能显示、坏档、Spring 替死、Blossom 上限、波次、升腾时序、成长、自动战斗。

### 5.3 自动战斗

```powershell
.\build\clock_relic.exe --battle 1-1 --seed 42
.\build\clock_relic.exe --battle 1-4 --all --team AdlerAsas,Chen,DawnSpring --level 10 --seed 3
.\build\clock_relic.exe --battle 2-3 --all --team AdlerAsas,Chen,DawnSpring --level 12 --seed 5
.\build\clock_relic.exe --battle 3-4 --all --team AdlerAsas,Winston,Sun --level 20 --seed 9
```

四场均胜利；1-4 日志包含“替死”，2-3 日志包含“第二波”。

### 5.4 交互流程

```powershell
powershell -ExecutionPolicy Bypass -File .\tests\run_tests.ps1
```

覆盖：新游戏、未解锁关卡、未充能大招、非法菜单、越界目标、示例存档 3 读档。实际结果：`ALL TESTS PASS`。

### 5.5 可复现性

- 同 seed 两次 1-1 日志 SHA256 一致。
- 不同 seed 结果不同。
- 测试脚本不依赖网络；所有输入/输出在 `tests/` 下。

### 5.6 人工试玩

- 在 Windows Terminal 中完成：新游戏 → 1-1 → 战斗胜利 → 战后剧情 → 成长 → 自动存档。
- 读取 `sample_data/save_slot3.txt`，进入 3-4，验证 Boss 召唤/大招、三栏 UI、目标选择、退出战斗。
- 检查中文对齐、颜色开关、`--no-color` 兜底。

---

## 6. 完全未使用 AI 的部分

- 游戏设定、角色/敌人/关卡内容。
- 编译、运行、测试执行、试玩验收。
- 课堂演示、答疑、个人贡献说明。

---

## 7. 学术诚信声明

- 本记录如实说明 AI 工具的参与范围；没有隐瞒 AI 生成内容。
- AI 辅助的代码/文档均经过本地编译、测试与人工检查。
- 引用/参考的外部资料：C++11 标准库文档、`python-pptx` 文档、Windows 控制台 API 文档；未复制未注明来源的代码。

学生签名：俞越 
日期：2026.12.19
