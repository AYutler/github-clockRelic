# 《时钟拾遗》设计文档：类图与职责表

![类图](class_diagram.png)

> 图片为概览；完整数据成员、成员函数、职责与协作关系见下表。

---

## 1. 类职责表

| 类 | 关键私有数据 | 关键成员函数 | 职责 | 协作关系 |
|---|---|---|---|---|
| `Unit`（抽象） | `id`、`name`、`element`、`side`、`position`、`atk`、`hp`、`maxHp`、`dfs`、`alive`、`statuses`、`skillReadyRound`、`ultReady` | `normal_atk`、`common_tech`、`fini_tech`（纯虚）、`takeDamage`、`heal`、`onTurnStart`、`onTurnEnd`、`modifyOutgoing`、`modifyIncoming` | 所有战斗单位的公共状态与接口 | 被 `Battle` 以 `unique_ptr` 拥有；被 `TurnManager` / `DamageCalculator` 使用 |
| `Character` | `charId`、`baseAtk`、`baseMaxHp`、`baseDfs`、`level`、`ultGauge`、`ultThreshold`、`normalStreak` | `applyLevel`、`onEvent`、`onUltUsed`、`normal_atk`、`common_tech` | 我方角色通用逻辑、等级成长、大招充能 | 继承 `Unit`；`Roster` 拥有；`CharacterFactory` 创建 |
| `AdlerAsas` | — | `fini_tech`、`ultDescription` | 暗属性：全体较高伤害；行动 3 次充能 | 继承 `Character` |
| `Chen` | — | `fini_tech`、`ultDescription` | 风属性：指定我方“升腾”；释放 1 次战技充能 | 继承 `Character` |
| `DawnSpring` | — | `fini_tech`、`ultDescription` | 光属性：指定我方“圣光”；释放 2 次战技充能 | 继承 `Character` |
| `Winston` | — | `fini_tech`、`ultDescription` | 冰属性：指定敌人“缴械”；被攻击 3 次充能 | 继承 `Character` |
| `Sun` | — | `fini_tech`、`ultDescription` | 电属性：指定敌人“思想罪”；击杀充能 | 继承 `Character` |
| `Algernon` | — | `fini_tech`、`ultDescription` | 火属性：全体“艺术”；连续 3 回合普攻充能 | 继承 `Character` |
| `Enemy` | `enemyId`、`boss`、`skillsUsed`、`scheduledSkillRound` | `normal_atk`、`common_tech`、`planSkill`、`onSkillUsed`、`canUseUltimate` | 敌方通用战斗与技能计划 | 继承 `Unit`；`Battle` 拥有；`EnemyFactory` 创建 |
| `Spring` | `used` | `onLethal`、`ultDescription` | 不死泉阴影：受到致命伤害时自动“替死”，每场 1 次 | 继承 `Enemy` |
| `Blossom` | `blossomSkills`、`blossomUltUsed` | `fini_tech`、`canUseUltimate`、`onSkillUsed`、`ultDescription` | 布劳苏尔：召唤 3 个贵族士兵（最多 5 个）+ 全体伤害 | 继承 `Enemy` |
| `StatusEffect`（抽象） | `type`、`roundsLeft` | `onTurnStart`、`onTurnEnd`、`onActionEnd`、`onRoundStart`、`modifyOutgoing`、`modifyIncoming` | 状态效果基类 | 被 `Unit` 以 `unique_ptr` 拥有 |
| `BurnStatus` | `damagePerTurn`、`sourceId` | `onTurnStart` | 燃烧：行动前扣血 | 继承 `StatusEffect` |
| `FreezeStatus` | — | — | 冻结：跳过下一次行动 | 继承 `StatusEffect` |
| `AscendStatus` | — | `onActionEnd` | 升腾：下回合第一个行动 | 继承 `StatusEffect` |
| `HolyLightStatus` | `used`、`roundsLeft` | `modifyIncoming`、`expired` | 圣光：3 个自己的回合内免疫一次伤害；受击立即清除 | 继承 `StatusEffect` |
| `DisarmStatus` | — | `modifyOutgoing`、`onActionEnd` | 缴械：下一次行动 0 伤害 | 继承 `StatusEffect` |
| `ThoughtCrimeStatus` | — | — | 思想罪：行动时改为攻击相邻友军 | 继承 `StatusEffect` |
| `ArtStatus` | `expireRound` | `modifyOutgoing`、`onRoundStart` | 艺术：攻击力 +30% | 继承 `StatusEffect` |
| `Battle` | `players`、`enemies`、`order`、`log`、`round`、`wave`、`aborted` | `run`、`processTurn`、`executeAction`、`dealDamage`、`spawnWave`、`checkVictory` | 战斗主循环、单位所有权、伤害/治疗、波次、胜负 | 拥有 `Unit`；使用 `TurnManager`、`DamageCalculator`、`EnemyAI`、`SkillResolver` |
| `TurnManager` | — | `buildOrder` | 按属性/阵营/编号排序；升腾优先 | 读 `Unit` 列表 |
| `DamageCalculator` | — | `rawValue`、`rawWithOutgoing`、`mitigate`、`compute`、`preview` | 伤害公式、属性克制、防御、护盾、缴械 | 被 `Battle` / `SkillResolver` 调用 |
| `EnemyAI` | — | `decide` | 敌方大招优先、战技计划、随机目标 | 读 `Battle` 快照 |
| `SkillResolver` | — | `use` | 六元素战技效果 | 被 `Character` / `Enemy` 调用 |
| `Roster` | `characters`、`levels`、`team` | `resetNewGame`、`join`、`setTeam`、`growParticipants`、`createBattleTeam` | 角色名册、等级、编队、战斗克隆 | 被 `Game` 拥有；创建 `Character` |
| `LevelManager` | `levels` | `find`、`isUnlocked`、`all` | 关卡表、波次、解锁规则、敌人倍率 | 被 `Game` / `Battle` 使用 |
| `SaveManager` | — | `save`、`load`、`saveFile`、`loadFile`、`validate` | 文本存档、版本/字段校验、原子写 | 被 `Game` 使用 |
| `StoryRepository` | — | `pre`、`post` | 每关战前/战后剧情（1-1 ~ 3-4 已接入） | 被 `Game` 使用 |
| `ConsoleUI` | `game_` | `mainMenu`、`levelSelect`、`teamEdit`、`codex`、`chooseBattleAction` | 菜单、剧情页、编队、图鉴、战斗输入 | 被 `Game` 使用；调用 `BattleRenderer` |
| `BattleRenderer` | — | `render`、`unitLine` | 三栏战斗页渲染、中文宽度对齐 | 读 `Battle` 快照 |
| `Rng` | `engine`、`seed` | `range`、`chance`、`shuffle` | 可复现随机 | 被 `Battle` / `EnemyAI` 使用 |
| `Game` | `roster`、`levels`、`saveData`、`currentSlot` | `run`、`newGame`、`loadSlot`、`playLevel`、`saveCurrent` | 顶层流程与状态机、成长/自动存档 | 拥有 `Roster` / `LevelManager` / `SaveManager` / `ConsoleUI` |

---

## 2. Mermaid 类图

```mermaid
classDiagram
    class Game {
        -Roster roster
        -LevelManager levels
        -SaveData saveData
        -int currentSlot
        +run()
        +newGame(slot)
        +loadSlot(slot)
        +playLevel(id)
        +saveCurrent()
    }

    class Roster {
        -characters
        -levels
        -team
        +join(id)
        +setTeam(ids)
        +growParticipants()
        +createBattleTeam()
    }

    class LevelManager {
        -levels
        +find(id)
        +isUnlocked(id, cleared)
    }

    class SaveManager {
        +save(slot, data, error)
        +load(slot, data, error)
        +validate(data, error)
    }

    class ConsoleUI {
        -Game& game
        +mainMenu()
        +levelSelect()
        +chooseBattleAction(battle, unit)
    }

    class Battle {
        -players
        -enemies
        -order
        -int round
        -int wave
        +run()
        +processTurn(unit)
        +executeAction(actor, action)
        +dealDamage(attacker, target, rate, name)
        +spawnWave(index)
    }

    class Unit {
        <<abstract>>
        -int id
        -string name
        -Element element
        -int atk
        -int hp
        -double dfs
        -statuses
        +normal_atk(battle, target)
        +common_tech(battle, target)
        +fini_tech(battle, target)
        +takeDamage(damage)
        +onTurnStart(battle)
    }

    class Character {
        -string charId
        -int level
        -int ultGauge
        +applyLevel(level)
        +onEvent(event, battle, source)
    }

    class Enemy {
        -string enemyId
        -bool boss
        -int scheduledSkillRound
        +planSkill(round, rng)
        +onSkillUsed()
    }

    class StatusEffect {
        <<abstract>>
        -StatusType type
        -int roundsLeft
        +onTurnStart(owner, battle)
        +onTurnEnd(owner, battle)
        +modifyOutgoing(damage, owner, battle)
        +modifyIncoming(damage, owner, battle)
    }

    class TurnManager {
        +buildOrder(units, round)
    }
    class DamageCalculator {
        +rawValue(attacker, rate)
        +mitigate(raw, attacker, defender, battle, consume)
        +compute(attacker, defender, rate, battle)
        +preview(attacker, defender, rate, battle)
    }
    class EnemyAI {
        +decide(self, battle)
    }
    class SkillResolver {
        +use(caster, target, battle)
    }
    class Rng {
        +range(lo, hi)
        +chance(p)
    }

    Game *-- Roster
    Game *-- LevelManager
    Game *-- SaveManager
    Game *-- ConsoleUI
    Game --> Battle : playLevel
    Roster *-- Character
    Battle *-- Unit
    Battle *-- TurnManager
    Battle *-- DamageCalculator
    Battle *-- EnemyAI
    Battle *-- SkillResolver
    Battle *-- Rng
    Unit <|-- Character
    Unit <|-- Enemy
    Character <|-- AdlerAsas
    Character <|-- Chen
    Character <|-- DawnSpring
    Character <|-- Winston
    Character <|-- Sun
    Character <|-- Algernon
    Enemy <|-- Spring
    Enemy <|-- Blossom
    Unit *-- StatusEffect
    StatusEffect <|-- BurnStatus
    StatusEffect <|-- FreezeStatus
    StatusEffect <|-- AscendStatus
    StatusEffect <|-- HolyLightStatus
    StatusEffect <|-- DisarmStatus
    StatusEffect <|-- ThoughtCrimeStatus
    StatusEffect <|-- ArtStatus
```

---

## 3. 战斗回合时序

```mermaid
sequenceDiagram
    participant B as Battle
    participant T as TurnManager
    participant U as Unit
    participant A as EnemyAI
    participant D as DamageCalculator
    participant S as StatusEffect

    B->>T: buildOrder(units, round)
    T-->>B: order
    loop 每个存活单位
        B->>U: onTurnStart(battle)
        U->>S: 燃烧/状态钩子
        alt 冻结 / 思想罪
            B->>U: 跳过或特殊行动
        else 正常行动
            alt 敌方
                B->>A: decide(self, battle)
                A-->>B: Action
            else 我方
                B->>B: provider(battle, unit)
            end
            B->>U: normal_atk / common_tech / fini_tech
            U->>D: compute / mitigate
            D-->>U: 最终伤害
            B->>U: onEvent(HIT/KILL/SKILL/...)
        end
        B->>U: onTurnEnd(battle)
        B->>B: cleanup / checkVictory / checkDefeat
    end
    B-->>B: 下一回合或波次
```

---

## 4. 存档时序

```mermaid
sequenceDiagram
    participant G as Game
    participant R as Roster
    participant S as SaveManager
    participant F as 文件系统

    G->>R: team() / allIds() / levelOf()
    G->>G: 组装 SaveData
    G->>S: save(slot, data, error)
    S->>S: validate(data)
    S->>F: 写 .tmp
    S->>F: remove + rename
    S-->>G: true/false

    G->>S: load(slot, data, error)
    S->>F: 读取文本
    S->>S: 解析 + validate
    alt 校验失败
        S-->>G: false + error（内存状态不变）
    else 校验通过
        S-->>G: true + data
        G->>R: resetNewGame / join / setLevel / setTeam
    end
```

---

## 5. OOP 与生命周期说明

### 5.1 封装

- `Unit` 的 `atk/hp/dfs/statuses` 等全部私有或受保护；外部通过 `atk()`、`hp()`、`takeDamage()`、`addStatus()` 访问。
- `Roster` 隐藏角色容器与等级表；`SaveManager` 隐藏文件格式；`Battle` 隐藏回合细节。
- 输入解析、存档校验、边界检查都封装在各自类中，UI 不直接改数值。

### 5.2 继承与多态

- `Unit` 是抽象基类，`normal_atk` / `common_tech` / `fini_tech` 为纯虚函数；`Character` 与 `Enemy` 实现通用逻辑，具体角色/Boss 重写大招。
- `StatusEffect` 是抽象基类，七种状态重写不同钩子；`Unit` 只持有基类指针，调用时自动分派。
- `Enemy::canUseUltimate` / `onLethal` 为虚函数，`Spring` / `Blossom` 重写特殊机制。

### 5.3 所有权与对象生命周期

- `Battle` 用 `std::vector<std::unique_ptr<Unit>>` 拥有双方单位；`Roster` 用 `std::vector<std::unique_ptr<Character>>` 拥有名册；`Unit` 用 `std::vector<std::unique_ptr<StatusEffect>>` 拥有状态。
- `Unit` 虚析构；拷贝构造/赋值删除，避免对象切片；非拥有关系使用引用/裸指针（如 `Battle` 的 `order_` 只观察）。
- 战斗开始时从 `Roster` 克隆角色并升到当前等级；战斗结束把成长写回 `Roster`，所以角色死亡不会销毁名册。
- 存档使用 RAII 的 `std::ifstream` / `std::ofstream`；写入采用临时文件 + 替换，异常/中途失败不会留下半截正式档。

### 5.4 设计模式

| 模式 | 位置 | 作用 |
|---|---|---|
| Strategy | `SkillResolver` / `ElementRules` | 六种元素战技效果可替换 |
| State | `StatusEffect` 子类 | 状态在回合钩子中改变行为 |
| Template Method | `Battle::processTurn` | 固定“回合开始 → 行动 → 回合结束”骨架 |
| Factory | `CharacterFactory` / `EnemyFactory` | 按 id 创建具体子类 |
| Facade | `ConsoleUI` | 对 `Game` 暴露统一菜单接口 |
| Observer 风格 | `Battle` 的 `RenderCallback` / `PlayerActionProvider` | 战斗逻辑与 UI 解耦 |

### 5.5 C++11 特性清单

- `enum class`（`Element`、`Side`、`ActionType`、`StatusType`、`CharacterEvent`）
- `override` / `final` / 虚析构 / 纯虚函数
- `std::unique_ptr`、`std::vector`、`std::map`、`std::set`、`std::function`
- lambda、`auto`、range-for、`nullptr`、`std::to_string`
- `std::mt19937`、`std::uniform_int_distribution`、`std::shuffle`
- 异常安全：`std::ifstream` / `std::ofstream` RAII；输入用 `strtol` + 完整校验

**未使用**：`std::make_unique`、`std::filesystem`、`std::optional`、`std::string_view`、结构化绑定、`if constexpr`、`std::clamp` 等 C++14/17 特性。

---

## 6. 关键设计决策

| 决策 | 原因 |
|---|---|
| 战斗单位由 `Battle` 克隆而非直接引用名册 | 角色死亡不影响名册；战斗结束统一结算成长 |
| 冷却用“绝对回合数”而非倒计时 | 规则要求按全体回合计；冻结/跳过也照常递减，实现简单且可测试 |
| 伤害拆成“出伤值 → 属性 → 防御 → 护盾” | 风均摊、冰/暗溅射、电随机多段都能复用同一套结算 |
| 敌方技能计划用 `scheduledSkillRound` | 复现“刷新时随机选择近三回合释放”的规则 |
| 存档只存等级，不存派生属性 | 避免成长公式改动后存档与计算不一致 |
| UI 与战斗通过 `std::function` 回调解耦 | 自动测试/模拟不需要控制台，交互 UI 也不污染战斗逻辑 |

---

## 7. 文件职责索引

| 文件 | 职责 |
|---|---|
| `src/core/Types.hpp` | 枚举、`Action`、`DamagePreview` |
| `src/core/Rng.*` | 可复现随机 |
| `src/core/TextUtil.*` | UTF-8 显示宽度、换行、填充、解析 |
| `src/core/Console.*` | UTF-8/颜色/清屏/输入 |
| `src/model/Unit.*` | 单位基类、状态容器、冷却 |
| `src/model/ElementRules.*` | 6×6 克制矩阵、优先级、显示名 |
| `src/model/StatusEffect.*` | 七种状态 |
| `src/model/Character.*` / `Characters.*` | 角色基类、六名角色、工厂 |
| `src/model/Enemy.*` / `Enemies.*` | 敌人基类、Boss、工厂 |
| `src/battle/Battle.*` | 战斗主循环、伤害/治疗、波次 |
| `src/battle/TurnManager.*` | 行动顺序 |
| `src/battle/DamageCalculator.*` | 伤害公式 |
| `src/battle/EnemyAI.*` | 敌方决策 |
| `src/battle/SkillResolver.*` | 六元素战技 |
| `src/game/Game.*` | 顶层流程 |
| `src/game/Roster.*` | 名册/编队/成长 |
| `src/game/LevelManager.*` | 关卡/波次/倍率 |
| `src/game/SaveManager.*` | 存档 |
| `src/game/StoryRepository.*` | 剧情文本（1-1 ~ 3-4） |
| `src/ui/ConsoleUI.*` | 菜单与输入 |
| `src/ui/BattleRenderer.*` | 三栏渲染 |
| `src/tests/SelfTest.*` | 63 项自测 |
| `src/data/Balance.hpp` | 数值常量 |
| `src/main.cpp` | 入口与命令行测试模式 |
