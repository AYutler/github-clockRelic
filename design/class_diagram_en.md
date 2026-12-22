# Clock Relic (时钟拾遗) — Design: Class Diagram and Responsibility Table

![Class diagram](class_diagram_en.png)

> The image is an overview; complete data members, member functions, responsibilities, and collaborations are listed below.

---

## 1. Class Responsibility Table

| Class | Key private data | Key member functions | Responsibility | Collaborations |
|---|---|---|---|---|
| `Unit` (abstract) | `id`, `name`, `element`, `side`, `position`, `atk`, `hp`, `maxHp`, `dfs`, `alive`, `statuses`, `skillReadyRound`, `ultReady` | `normal_atk`, `common_tech`, `fini_tech` (pure virtual), `takeDamage`, `heal`, `onTurnStart`, `onTurnEnd`, `modifyOutgoing`, `modifyIncoming` | Shared state and interface for all combat units | Owned by `Battle` via `unique_ptr`; used by `TurnManager` / `DamageCalculator` |
| `Character` | `charId`, `baseAtk`, `baseMaxHp`, `baseDfs`, `level`, `ultGauge`, `ultThreshold`, `normalStreak` | `applyLevel`, `onEvent`, `onUltUsed`, `normal_atk`, `common_tech` | Common logic for player characters, level growth, Ultimate charge | Inherits `Unit`; owned by `Roster`; created by `CharacterFactory` |
| `AdlerAsas` | — | `fini_tech`, `ultDescription` | Dark: high AoE damage; charges after 3 actions | Inherits `Character` |
| `Chen` | — | `fini_tech`, `ultDescription` | Wind: grants Ascension (升腾) to an ally; charges after 1 Skill | Inherits `Character` |
| `DawnSpring` | — | `fini_tech`, `ultDescription` | Light: grants Holy Light (圣光) to an ally; charges after 2 Skills | Inherits `Character` |
| `Winston` | — | `fini_tech`, `ultDescription` | Ice: Disarm (缴械) an enemy; charges after 3 hits taken | Inherits `Character` |
| `Sun` | — | `fini_tech`, `ultDescription` | Electric: Thought Crime (思想罪) on an enemy; charges on kill | Inherits `Character` |
| `Algernon` | — | `fini_tech`, `ultDescription` | Fire: team-wide Art (艺术); charges after 3 consecutive Basic Attacks | Inherits `Character` |
| `Enemy` | `enemyId`, `boss`, `skillsUsed`, `scheduledSkillRound` | `normal_atk`, `common_tech`, `planSkill`, `onSkillUsed`, `canUseUltimate` | Common enemy combat and Skill scheduling | Inherits `Unit`; owned by `Battle`; created by `EnemyFactory` |
| `Spring` | `used` | `onLethal`, `ultDescription` | Spring (不死泉阴影): Death Substitute (替死) on lethal damage, once per battle | Inherits `Enemy` |
| `Blossom` | `blossomSkills`, `blossomUltUsed` | `fini_tech`, `canUseUltimate`, `onSkillUsed`, `ultDescription` | Blossom (布劳苏尔): summons 3 nobGuard (贵族士兵) (max 5) + AoE damage | Inherits `Enemy` |
| `StatusEffect` (abstract) | `type`, `roundsLeft` | `onTurnStart`, `onTurnEnd`, `onActionEnd`, `onRoundStart`, `modifyOutgoing`, `modifyIncoming` | Base class for status effects | Owned by `Unit` via `unique_ptr` |
| `BurnStatus` | `damagePerTurn`, `sourceId` | `onTurnStart` | Burn (燃烧): damage before action | Inherits `StatusEffect` |
| `FreezeStatus` | — | — | Freeze (冻结): skip the next action | Inherits `StatusEffect` |
| `AscendStatus` | — | `onActionEnd` | Ascension (升腾): first action next round | Inherits `StatusEffect` |
| `HolyLightStatus` | `used`, `roundsLeft` | `modifyIncoming`, `expired` | Holy Light (圣光): immune to one damage instance within 3 own turns; cleared on hit | Inherits `StatusEffect` |
| `DisarmStatus` | — | `modifyOutgoing`, `onActionEnd` | Disarm (缴械): 0 damage on the next action | Inherits `StatusEffect` |
| `ThoughtCrimeStatus` | — | — | Thought Crime (思想罪): action becomes attacking adjacent allies | Inherits `StatusEffect` |
| `ArtStatus` | `expireRound` | `modifyOutgoing`, `onRoundStart` | Art (艺术): ATK +30% | Inherits `StatusEffect` |
| `Battle` | `players`, `enemies`, `order`, `log`, `round`, `wave`, `aborted` | `run`, `processTurn`, `executeAction`, `dealDamage`, `spawnWave`, `checkVictory` | Battle loop, unit ownership, damage/healing, waves, victory | Owns `Unit`; uses `TurnManager`, `DamageCalculator`, `EnemyAI`, `SkillResolver` |
| `TurnManager` | — | `buildOrder` | Order by element/side/position; Ascension priority | Reads `Unit` list |
| `DamageCalculator` | — | `rawValue`, `rawWithOutgoing`, `mitigate`, `compute`, `preview` | Damage formula, element counter, defense, shield, Disarm | Called by `Battle` / `SkillResolver` |
| `EnemyAI` | — | `decide` | Enemy Ultimate priority, Skill plan, random target | Reads `Battle` snapshot |
| `SkillResolver` | — | `use` | Six-element Skill effects | Called by `Character` / `Enemy` |
| `Roster` | `characters`, `levels`, `team` | `resetNewGame`, `join`, `setTeam`, `growParticipants`, `createBattleTeam` | Character roster, levels, team, battle clones | Owned by `Game`; creates `Character` |
| `LevelManager` | `levels` | `find`, `isUnlocked`, `all` | Stage table, waves, unlock rules, enemy multipliers | Used by `Game` / `Battle` |
| `SaveManager` | — | `save`, `load`, `saveFile`, `loadFile`, `validate` | Text save, version/field validation, atomic write | Used by `Game` |
| `StoryRepository` | — | `pre`, `post` | Pre/post-battle story for each stage (1-1 to 3-4 integrated) | Used by `Game` |
| `ConsoleUI` | `game_` | `mainMenu`, `levelSelect`, `teamEdit`, `codex`, `chooseBattleAction` | Menus, story pages, team, codex, battle input | Used by `Game`; calls `BattleRenderer` |
| `BattleRenderer` | — | `render`, `unitLine` | Three-panel battle page and CJK width alignment | Reads `Battle` snapshot |
| `Rng` | `engine`, `seed` | `range`, `chance`, `shuffle` | Reproducible randomness | Used by `Battle` / `EnemyAI` |
| `Game` | `roster`, `levels`, `saveData`, `currentSlot` | `run`, `newGame`, `loadSlot`, `playLevel`, `saveCurrent` | Top-level flow/state machine, growth, auto-save | Owns `Roster` / `LevelManager` / `SaveManager` / `ConsoleUI` |

---

## 2. Mermaid Class Diagram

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

## 3. Battle Round Sequence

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
    loop each living unit
        B->>U: onTurnStart(battle)
        U->>S: Burn/status hooks
        alt Freeze / Thought Crime
            B->>U: skip or special action
        else normal action
            alt enemy
                B->>A: decide(self, battle)
                A-->>B: Action
            else player
                B->>B: provider(battle, unit)
            end
            B->>U: normal_atk / common_tech / fini_tech
            U->>D: compute / mitigate
            D-->>U: final damage
            B->>U: onEvent(HIT/KILL/SKILL/...)
        end
        B->>U: onTurnEnd(battle)
        B->>B: cleanup / checkVictory / checkDefeat
    end
    B-->>B: next round or wave
```

---

## 4. Save/Load Sequence

```mermaid
sequenceDiagram
    participant G as Game
    participant R as Roster
    participant S as SaveManager
    participant F as File system

    G->>R: team() / allIds() / levelOf()
    G->>G: assemble SaveData
    G->>S: save(slot, data, error)
    S->>S: validate(data)
    S->>F: write .tmp
    S->>F: remove + rename
    S-->>G: true/false

    G->>S: load(slot, data, error)
    S->>F: read text
    S->>S: parse + validate
    alt validation failed
        S-->>G: false + error (memory unchanged)
    else validation passed
        S-->>G: true + data
        G->>R: resetNewGame / join / setLevel / setTeam
    end
```

---

## 5. OOP and Lifetime Notes

### 5.1 Encapsulation

- `Unit` keeps `atk/hp/dfs/statuses` private or protected; outside code uses `atk()`, `hp()`, `takeDamage()`, and `addStatus()`.
- `Roster` hides the character container and level table; `SaveManager` hides the file format; `Battle` hides round details.
- Input parsing, save validation, and boundary checks are encapsulated in their classes; the UI never changes stats directly.

### 5.2 Inheritance and Polymorphism

- `Unit` is abstract; `normal_atk` / `common_tech` / `fini_tech` are pure virtual. `Character` and `Enemy` implement common logic; concrete characters/bosses override their Ultimates.
- `StatusEffect` is abstract; seven statuses override different hooks. `Unit` holds base-class pointers and dispatches automatically.
- `Enemy::canUseUltimate` / `onLethal` are virtual; `Spring` / `Blossom` override special mechanics.

### 5.3 Ownership and Object Lifetime

- `Battle` owns both sides via `std::vector<std::unique_ptr<Unit>>`; `Roster` owns the roster via `std::vector<std::unique_ptr<Character>>`; `Unit` owns statuses via `std::vector<std::unique_ptr<StatusEffect>>`.
- `Unit` has a virtual destructor; copy construction/assignment are deleted to avoid slicing; non-owning relationships use references/raw pointers (e.g., `Battle::order_` only observes).
- At battle start, characters are cloned from `Roster` at full HP; growth is written back after battle, so a character's death never destroys the roster.
- Saves use RAII `std::ifstream` / `std::ofstream`; writes use a temporary file + replacement, so a crash never leaves a half-written official save.

### 5.4 Design Patterns

| Pattern | Location | Purpose |
|---|---|---|
| Strategy | `SkillResolver` / `ElementRules` | Six element Skill effects are replaceable |
| State | `StatusEffect` subclasses | Statuses change behavior through round hooks |
| Template Method | `Battle::processTurn` | Fixed "round start → action → round end" skeleton |
| Factory | `CharacterFactory` / `EnemyFactory` | Create concrete subclasses by id |
| Facade | `ConsoleUI` | Unified menu interface over `Game` |
| Observer-like | `Battle`'s `RenderCallback` / `PlayerActionProvider` | Decouple battle logic from UI |

### 5.5 C++11 Feature List

- `enum class` (`Element`, `Side`, `ActionType`, `StatusType`, `CharacterEvent`)
- `override` / `final` / virtual destructor / pure virtual functions
- `std::unique_ptr`, `std::vector`, `std::map`, `std::set`, `std::function`
- lambdas, `auto`, range-for, `nullptr`, `std::to_string`
- `std::mt19937`, `std::uniform_int_distribution`, `std::shuffle`
- Exception safety: `std::ifstream` / `std::ofstream` RAII; input uses `strtol` + full validation

**Not used**: `std::make_unique`, `std::filesystem`, `std::optional`, `std::string_view`, structured bindings, `if constexpr`, `std::clamp`, and other C++14/17 features.

---

## 6. Key Design Decisions

| Decision | Reason |
|---|---|
| Battle units are cloned by `Battle` instead of referencing the roster | Character death does not affect the roster; growth is settled after battle |
| Cooldowns use absolute round numbers, not countdowns | Rules count global rounds; Freeze/skip still advances the cooldown; simpler and testable |
| Damage is split into "outgoing → element → defense → shield" | Wind split, Ice/Dark splash, and Electric multi-hit all reuse the same pipeline |
| Enemy Skill plan uses `scheduledSkillRound` | Reproduces "choose one of the next three rounds at refresh" |
| Saves store levels, not derived stats | Growth formula changes cannot make saves inconsistent |
| UI and battle communicate through `std::function` callbacks | Auto-tests/simulations need no console; interactive UI does not pollute battle logic |

---

## 7. File Responsibility Index

| File | Responsibility |
|---|---|
| `src/core/Types.hpp` | Enums, `Action`, `DamagePreview` |
| `src/core/Rng.*` | Reproducible randomness |
| `src/core/TextUtil.*` | UTF-8 display width, wrapping, padding, parsing |
| `src/core/Console.*` | UTF-8 / color / clear / input |
| `src/model/Unit.*` | Unit base, status container, cooldown |
| `src/model/ElementRules.*` | 6×6 counter matrix, priority, display names |
| `src/model/StatusEffect.*` | Seven statuses |
| `src/model/Character.*` / `Characters.*` | Character base, six characters, factory |
| `src/model/Enemy.*` / `Enemies.*` | Enemy base, bosses, factory |
| `src/battle/Battle.*` | Battle loop, damage/healing, waves |
| `src/battle/TurnManager.*` | Action order |
| `src/battle/DamageCalculator.*` | Damage formula |
| `src/battle/EnemyAI.*` | Enemy decisions |
| `src/battle/SkillResolver.*` | Six-element Skills |
| `src/game/Game.*` | Top-level flow |
| `src/game/Roster.*` | Roster / team / growth |
| `src/game/LevelManager.*` | Stages / waves / multipliers |
| `src/game/SaveManager.*` | Saves |
| `src/game/StoryRepository.*` | Story text (1-1 to 3-4) |
| `src/ui/ConsoleUI.*` | Menus and input |
| `src/ui/BattleRenderer.*` | Three-panel rendering |
| `src/tests/SelfTest.*` | 63 self-tests |
| `src/data/Balance.hpp` | Balance constants |
| `src/main.cpp` | Entry point and command-line test modes |
