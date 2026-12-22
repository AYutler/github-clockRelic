# 10–15 分钟演示脚本

> 配套：`final_presentation.pptx` / `final_presentation.pdf`  
> 演示前：在项目根目录打开 Windows Terminal，确认 `.\build\clock_relic.exe` 可运行。

---

## 0. 演示前检查（30 秒）

```powershell
.\build\clock_relic.exe --selftest
```

确认最后输出 `SELFTEST PASS`。  
如果终端中文乱码，使用 Windows Terminal；必要时加 `--no-color`。

---

## 1. 开场（0:00–1:00）

- 项目名：《时钟拾遗》。
- C++11 命令行回合制战斗游戏，6 角色 / 7 敌人 / 11 关 / 6 元素 / 7 状态 / 3 槽存档。
- 说明：单人项目；按教师清单交付源码、README、类图、测试、AI 记录、个人材料、幻灯片。

**讲稿**：  
“我的项目把《设定集》的回合制战斗完整实现为一个 Windows 命令行游戏。重点不是画面，而是规则、OOP 设计、可复现测试和可交付文档。”

---

## 2. 清单与架构（1:00–3:00）

- 对照 PPT 第 3 页：4–6 步操作流、≥2 个协作类、≥5 个测试、文档、幻灯片。
- 对照第 10 页类图：
  - 流程层：`Game` / `Roster` / `LevelManager` / `SaveManager` / `ConsoleUI`。
  - 战斗层：`Battle` / `TurnManager` / `DamageCalculator` / `EnemyAI` / `SkillResolver`。
  - 模型层：`Unit` → `Character` / `Enemy`；`StatusEffect` 七种状态。
- 强调：`unique_ptr` 所有权、虚析构、删除拷贝、战斗克隆，避免切片和悬空指针。

**可能提问**：为什么 `Battle` 要克隆角色？  
**回答**：死亡不销毁名册；战斗结束统一把成长写回 `Roster`。

---

## 3. 现场演示：新游戏 1-1（3:00–7:00）

1. 运行：

```powershell
.\build\clock_relic.exe
```

2. 主页选 `1`（新游戏）→ 存档槽 `1` → 如有覆盖提示输入 `y`。
3. 关卡页选 `1`（1-1）→ 剧情页按 Enter。
4. 战斗页讲解三栏：
   - 左：当前/下回合行动顺序；
   - 中：敌方行、我方行、HP/ATK/DFS；
   - 右：战斗日志。
5. 选择 `1` 普攻 → 目标 `1` → 确认 `y`。
6. 展示伤害预估、元素颜色、敌方行动、日志滚动。
7. 可以故意选 `3` 大招，展示“未充能”拒绝；或选 `2` 战技展示冷却。
8. 战斗胜利后：战后剧情 → 成长 → 自动存档 → 回到关卡页。

**讲稿**：  
“注意战技和大招不可用时按钮仍然显示，只是标注冷却/未充能；这是为了保留 UI 位置，也方便玩家理解。”

---

## 4. 现场演示：读档 3 与 3-4 Boss（7:00–10:00）

1. 返回主页（关卡页 `B`）。
2. 主页选 `3`（读取存档）→ 存档槽 `3` → 按 Enter。
3. 关卡页选 `11`（3-4）→ 剧情页 Enter。
4. 展示：
   - 布劳苏尔 HP 11900（关卡倍率 1.40）；
   - 队伍阿德勒/邱翼/柳日成 Lv.30（满级）；
   - 布劳苏尔“蜕变”召唤贵族士兵（最多 5 个）；
   - 邱翼“封冻”缴械、柳日成“精神定罪”等状态。
5. 可让自动战斗演示胜利，或手动打一回合。
6. 退出战斗：`Q` → `y`，回到关卡页。

**讲稿**：  
“3-4 是最终 Boss；标准难度下约 Lv.16 有 80% 自动胜率。玩家可以重复挑战已通关关卡练级，也可以换队利用元素克制。”

---

## 5. 测试与平衡（10:00–12:00）

- 展示 `tests/test_results.md`：
  - 63/63 自测；
  - 18 个流程/边界/异常用例；
  - `ALL TESTS PASS`。
- 终端运行：

```powershell
.\build\clock_relic.exe --selftest
.\build\clock_relic.exe --battle 2-3 --all --team AdlerAsas,Chen,DawnSpring --level 12 --seed 5
```

- 说明固定 seed 可复现；同 seed 日志哈希一致。
- 展示 `tests/actual/` 日志。

**可能提问**：为什么 3-4 有时候打不过？  
**回答**：标准难度按“不刷级首次通关”平衡，后期需要练级或换队；这是“可重复成长”设计的一部分，不是 bug。

---

## 6. AI 使用与个人贡献（12:00–14:00）

- 展示 `ai_source_log.md`：
  - 工具：DeepSeek V4 Flash（DSH 会话）；
  - AI 参与代码初稿、测试脚本、文档/幻灯片初稿；
  - 学生提供设定、规则裁定、验收与演示；
  - 验证：编译、63 项自测、4 场自动战斗、6 组交互流程、固定 seed。
- 展示 `individual_submission/`：
  - 个人伪代码；
  - 贡献报告与自审。
  - 能解释关键类与函数；

---

## 7. 总结与 Q&A（14:00–15:00）

- 已完成：6 角色 / 7 敌人 / 11 关 / 6 元素 / 7 状态 / 3 槽存档 / 三栏 UI。
- 亮点：OOP 分层、可复现测试、三栏中文 UI、Boss 特殊机制、存档校验。
- 下一步：更多剧情、音效、图形化 UI、更多关卡与角色。
- 欢迎提问。

---

## 8. 演示失败时的兜底

| 问题 | 处理 |
|---|---|
| 中文乱码 | 使用 Windows Terminal；加 `--no-color`；不要用旧 CMD 默认字体 |
| exe 不存在 | 运行 `powershell -ExecutionPolicy Bypass -File .\build.ps1` |
| 存档被覆盖 | 使用 `sample_data/save_slot3.txt` 备份恢复；或重新生成 |
| 3-4 打不过 | 读档 3（Lv.30 满级）演示；或改打 1-1/2-3 |
| 时间不够 | 只演示 1-1 + 测试结果；3-4 用 PPT 截图 |
| 时间富余 | 演示 2-3 双波次、1-4 Spring 替死、编队/图鉴 |

---

## 9. 快速命令卡

```powershell
# 构建
powershell -ExecutionPolicy Bypass -File .\build.ps1

# 运行
.\build\clock_relic.exe

# 自测
.\build\clock_relic.exe --selftest

# 自动战斗
.\build\clock_relic.exe --battle 1-1 --seed 42
.\build\clock_relic.exe --battle 1-4 --all --team AdlerAsas,Chen,DawnSpring --level 10 --seed 3
.\build\clock_relic.exe --battle 2-3 --all --team AdlerAsas,Chen,DawnSpring --level 12 --seed 5
.\build\clock_relic.exe --battle 3-4 --all --team AdlerAsas,Winston,Sun --level 20 --seed 9

# 完整测试
powershell -ExecutionPolicy Bypass -File .\tests\run_tests.ps1
```
