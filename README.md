# 《时钟拾遗》C++ 期末项目

> 姓名：俞越  
> 学号：2510061 

一个 Windows 命令行回合制战斗游戏，使用 **C++11** 编写，严格离线可编译。项目完整实现《设定集》中的六名角色、七种敌人、六元素克制、状态效果、十一个关卡（含双波次关卡）、角色成长、三槽存档，并已接入 1-1 ~ 3-4 的完整剧情。

![战斗页截图](slides/assets/battle_screen.png)

---

## 1. 功能概览

- **回合制战斗**：普攻 / 战技 / 终结技；行动顺序按 风 > 电 > 冰 > 火 > 光 > 暗；同属性我方优先；同侧按编号。
- **六元素战技**：风（均摊）、火（燃烧）、冰（溅射 + 冻结）、电（随机三段）、暗（溅射）、光（治疗）。
- **状态效果**：燃烧、冻结、升腾、圣光（3 个自己的回合内免疫一次伤害，受击即清除）、缴械、思想罪、艺术。
- **六名角色**：阿德勒·阿萨斯、陈威、王黎、邱翼、柳日成、徐缥；各自独立的终结技充能条件。
- **七种敌人**：草原野兽、发狂的市民、不死泉阴影、戏班打手、丹右卫兵、贵族士兵、布劳苏尔。
- **Boss 机制**：不死泉阴影“替死”自动复活；布劳苏尔“蜕变”召唤贵族士兵（场上最多 5 个）并造成全体伤害。
- **关卡与波次**：1-1 ~ 1-4、2-1 ~ 2-3、3-1 ~ 3-4；2-3 为两波敌人。
- **流程**：主页 → 新游戏/读档 → 关卡页 → 编队 → 剧情（战前）→ 战斗 → 剧情（战后）→ 成长 → 自动存档。
- **存档**：3 个文本存档槽，版本校验、字段校验、临时文件替换；坏档不改变内存状态。
- **成长**：每次通关 3 名参战角色 +1 级，等级上限 30；可重复挑战已通关关卡练级。
- **图鉴 / 伤害预估**：查看角色与敌人技能、属性；战斗中选择目标时显示预估伤害。
- **可复现随机**：每场战斗可用 `--seed` 固定随机种子。

---

## 2. 编译与运行

### 2.1 环境要求

- Windows 10/11
- `g++`（MinGW-w64，支持 C++11；本包使用 `g++ 16.2.0` 验证）
- PowerShell 5.1 或 Windows Terminal
- 不需要任何第三方 C++ 库；不需要联网

### 2.2 一键构建

在项目根目录执行：

```powershell
powershell -ExecutionPolicy Bypass -File .\build.ps1
```

产物：`build\clock_relic.exe`

### 2.3 手动 g++ 命令（C++11）

PowerShell 中：

```powershell
$src = Get-ChildItem -Path .\src -Recurse -Filter *.cpp | ForEach-Object { $_.FullName }
g++ -std=c++11 -O2 -Wall -Wextra `
  -I .\src -I .\src\core -I .\src\model -I .\src\battle `
  -I .\src\game -I .\src\ui -I .\src\data -I .\src\tests `
  -finput-charset=UTF-8 -fexec-charset=UTF-8 `
  -static-libgcc -static-libstdc++ `
  @src -o .\build\clock_relic.exe
```

> 如果使用 CMD，可先执行 `for /r src %f in (*.cpp) do @echo %f` 查看源文件，再把它们逐个列在 `g++` 后面。

### 2.4 运行

```powershell
.\build\clock_relic.exe
```

建议在 **Windows Terminal** 或字体支持中文/制表符的控制台中运行。程序启动时会自动把控制台切到 UTF-8；如遇乱码，可使用：

```powershell
.\build\clock_relic.exe --no-color
```

### 2.5 命令行参数

| 参数 | 说明 |
|---|---|
| `--no-color` | 关闭 ANSI 颜色，兼容旧控制台 |
| `--no-clear` | 不清屏，便于抓取完整输出 |
| `--seed <N>` | 指定随机种子（`--battle` / `--sim` 使用） |
| `--selftest` | 运行 63 项内置自测并退出 |
| `--battle <关卡id>` | 直接跑一场自动战斗并输出日志 |
| `--all` | `--battle` / `--sim` 时加入全部 6 名角色 |
| `--team a,b,c` | 指定上阵队伍 |
| `--level <N>` | 指定全队等级（测试/平衡用） |
| `--sim <关卡id> <场数>` | 批量模拟胜率 |
| `--progress` | 从初始队伍开始，自动按关卡顺序模拟 |

示例：

```powershell
.\build\clock_relic.exe --selftest
.\build\clock_relic.exe --battle 1-1 --seed 42
.\build\clock_relic.exe --battle 3-4 --all --team AdlerAsas,Winston,Sun --level 20
.\build\clock_relic.exe --sim 3-4 20 --all --team AdlerAsas,Chen,DawnSpring --level 20
.\build\clock_relic.exe --progress --seed 7
```

---

## 3. 操作说明

| 场景 | 输入 |
|---|---|
| 主菜单 / 关卡页 / 图鉴 | 数字选择，`B` 返回 |
| 编队 | 输入 1-3 个角色编号，空格分隔；`B` 返回 |
| 剧情页 | 按 Enter 翻页 / 继续 |
| 战斗行动 | `1` 普攻，`2` 战技，`3` 大招，`Q` 退出战斗 |
| 选择目标 | 输入目标编号；`B` 返回 |
| 确认 | `y` / `n` |
| 存档槽 | `1` / `2` / `3`；`B` 返回 |

战斗页分为三栏：

- **左**：当前回合与下回合行动预览；
- **中**：敌方行（上）、我方行（下），显示名字、元素、攻击、防御、当前生命/生命上限；底部为行动菜单；
- **右**：战斗信息日志。

---

## 4. 存档与示例数据

| 文件 | 内容 |
|---|---|
| `sample_data/save_slot1.txt` | 新游戏初始状态（阿德勒、陈威，Lv.1） |
| `sample_data/save_slot2.txt` | 已通关 1-1 ~ 2-2，队伍阿德勒/陈威/王黎，Lv.8/8/6 |
| `sample_data/save_slot3.txt` | 全部关卡通关，6 名角色 Lv.30（满级），队伍阿德勒/邱翼/柳日成 |

存档为纯文本 `key=value` 格式，详见 [sample_data/README.md](sample_data/README.md)。读取时会校验版本、角色 id、等级范围、队伍人数/重复、关卡 id；非法存档会报错且不改变内存状态。

> 演示建议：先“新游戏”展示 1-1，再通过“读取存档 → 存档 3”展示 3-4 Boss 与完整流程。

---

## 5. 测试与复现

### 5.1 内置自测

```powershell
.\build\clock_relic.exe --selftest
```

覆盖：元素 6×6 矩阵、伤害取整、行动顺序、状态增删、战技冷却、生命边界、大招充能、圣光持续/免疫、徐缥充能显示、损坏存档拒绝、Spring 替死、Blossom 召唤上限、2-3 波次、升腾时序、成长上限、1-1 自动战斗。当前结果：**63/63 通过**。

### 5.2 自动化测试脚本

```powershell
powershell -ExecutionPolicy Bypass -File .\tests\run_tests.ps1
```

脚本会构建、运行自测、四场自动战斗和六组交互流程，日志写入 `tests/actual/`。当前结果：**ALL TESTS PASS**。

> 脚本对原生程序输出使用 `cmd` 原始重定向（而不是 PowerShell 管道 + `Out-File`），避免不同 PowerShell/代码页把 UTF-8 中文日志解码成乱码后导致“中文断言找不到”。

### 5.3 测试文档

完整测试用例、起始状态、输入、预期/实际结果与判定见：

- [tests/test_results.md](tests/test_results.md)
- [tests/actual/](tests/actual/)（实际运行日志）

### 5.4 可复现性

```powershell
.\build\clock_relic.exe --battle 1-1 --seed 42 --no-color
```

同一 seed 的日志哈希一致；不同 seed 结果不同。测试只断言确定性结果，随机部分由 seed 固定。

---

## 6. 项目结构

```
final project/
├── build/               clock_relic.exe
├── src/
│   ├── main.cpp
│   ├── core/            Types.hpp  Rng.hpp  TextUtil.hpp  Console.hpp
│   ├── model/           Unit.hpp  ElementRules.hpp  StatusEffect.hpp  Character.hpp  Characters.hpp
│   │                    Enemy.hpp  Enemies.hpp
│   ├── battle/          Battle.hpp  TurnManager.hpp  DamageCalculator.hpp  EnemyAI.hpp  SkillResolver.hpp
│   ├── game/            Game.hpp  Roster.hpp  LevelManager.hpp  SaveManager.hpp  StoryRepository.hpp
│   ├── ui/              ConsoleUI.hpp  BattleRenderer.hpp
│   ├── data/            Balance.hpp
│   └── tests/           SelfTest.hpp
├── sample_data/         示例存档 + 格式说明
├── design/              类图 PNG + 职责表
├── tests/               测试报告 + 自动化脚本 + 输入/日志
├── slides/              演示幻灯片 + 截图素材
├── individual_submission/  个人伪代码 + 贡献报告
├── build.ps1
├── README.md
├── README_en.md
├── ai_source_log.md
├── ai_source_log_en.md
├── 设定集.md
└── 项目规划.md
```

### 6.1 剧情维护

- 剧情文本位于 [src/game/StoryRepository.cpp](src/game/StoryRepository.cpp)。
- 1-1 ~ 3-4 的 `pre` / `post` 已接入；剧情页按 18 行/页自动分页，`- （翻页）` 标记会强制翻页。
- 新剧情直接替换对应 `kPreXX` / `kPostXX` 字符串即可；剧情页会自动按页宽/行数分页，按 Enter 翻页。
- 每关剧情独立，不写死在 UI 中。

---

## 7. 设计要点（OOP / C++11）

- **封装**：`Unit` 的数值、状态、冷却均为私有/受控访问；`Roster` 管理角色生命周期；`Battle` 管理战斗单位。
- **继承**：`Unit` → `Character` → 6 个角色子类；`Unit` → `Enemy` → `BossEnemy` → `Spring` / `Blossom`。
- **多态**：`normal_atk` / `common_tech` / `fini_tech` 虚函数；`StatusEffect` 钩子；`onLethal` / `canUseUltimate` 重写。
- **组合与所有权**：`Battle` 以 `std::vector<std::unique_ptr<Unit>>` 拥有战斗单位；`Roster` 拥有角色；`Unit` 拥有状态；虚析构 + 删除拷贝，避免切片。
- **生命周期**：战斗从名册克隆角色（满血），战斗结束把成长写回名册；死亡不会销毁名册。
- **C++11**：`enum class`、`override`、`unique_ptr`、STL 容器/算法、`std::function`、lambda、`std::mt19937`、`std::to_string`；不使用 C++14/17 特性。
- **设计模式**：Strategy（元素战技）、State（状态）、Template Method（回合阶段）、Factory（单位创建）、Facade（`ConsoleUI`）。

详细类职责表、Mermaid 类图与时序图见 [design/class_diagram.md](design/class_diagram.md)。

---

## 8. 数值与难度

- 角色成长按基础值线性叠加：`atk = base × (1 + 0.08 × (L-1))`，`maxHp = base × (1 + 0.10 × (L-1))`，`dfs = min(0.8, base + 0.005 × (L-1))`；等级上限 30。
- 标准难度按“不刷级首次通关”平衡；自动进度模拟可通关 10/11 关，3-4 需要约 Lv.16 或重复挑战已通关关卡练级。
- 所有可调数值集中在 `src/data/Balance.hpp` 与 `src/game/LevelManager.cpp` 的关卡倍率中。
- 自动模拟示例：

```powershell
.\build\clock_relic.exe --progress --seed 7
.\build\clock_relic.exe --sim 3-4 20 --all --team AdlerAsas,Chen,DawnSpring --level 20
```

---

## 9. AI 使用说明

本项目在 AI 辅助下完成，具体工具、参与文件、建议内容与验证步骤见 [ai_source_log.md](ai_source_log.md)。所有 AI 生成的代码均经过本地编译（`-std=c++11 -Wall -Wextra`）、自测、自动战斗与交互流程测试；个人贡献说明见 [individual_submission/contribution_report.md](individual_submission/contribution_report.md)。

---

## 10. 常见问题

**Q：中文显示为乱码？**  
A：程序启动时会调用 `SetConsoleOutputCP(CP_UTF8)`；如仍乱码，使用 Windows Terminal，或加 `--no-color`。不要用旧版 CMD 的默认字体。

**Q：战斗页边框错位？**  
A：控制台宽度建议 ≥ 120 列；程序会在宽度不足时缩窄三栏。等宽中文字体（如 NSimSun）效果最好。

**Q：双击 exe 后立即退出？**  
A：请在项目根目录运行，确保 `sample_data/` 存在；或在 PowerShell 中执行 `.\build\clock_relic.exe`。

**Q：3-4 打不过？**  
A：这是最终 Boss。可重复挑战已通关关卡练级，或在关卡页编队中换用邱翼/柳日成/徐缥等角色，并利用元素克制与状态。

**Q：存档坏了怎么办？**  
A：读档会校验并拒绝非法存档；可删除对应 `sample_data/save_slotN.txt` 后新建游戏，或使用 `sample_data/` 中的示例存档。

---

## 11. 已知限制

- 纯命令行 UI，无图形/音效；1-1 ~ 3-4 剧情已接入；剧情页按 Enter 分页阅读。
- 敌方 AI 为规则型随机决策，不追求最优解。
- 标准难度下部分后期关卡需要练级或换队；这是“可重复刷成长”设计的一部分。
- 仅针对 Windows 控制台做 UTF-8/颜色适配；其他平台需自行调整 `Console.cpp` 的平台分支。

---

## 12. 提交物索引

| 教师要求 | 文件 |
|---|---|
| 源码 | `src/` |
| 示例数据 | `sample_data/` |
| 构建说明 | `README.md`、`build.ps1` |
| 类图/职责表 | `design/class_diagram.md`、`design/class_diagram.png` |
| 测试结果 | `tests/test_results.md`、`tests/run_tests.ps1`、`tests/actual/` |
| AI 记录 | `ai_source_log.md` |
| 幻灯片 | `slides/final_presentation.pptx`、`slides/final_presentation.pdf`、`slides/demo_script.md` |
| 个人伪代码 | `individual_submission/personal_pseudocode.md` |
| 个人贡献 | `individual_submission/contribution_report.md` |
