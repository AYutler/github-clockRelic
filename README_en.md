# Clock Relic (时钟拾遗) — C++ Final Project

> Name: Yu Yue (俞越)  
> Student ID: 2510061  

A Windows command-line turn-based combat game written in **C++11**, fully offline-buildable. The project implements all six characters, seven enemy types, six-element counters, status effects, eleven stages (including the two-wave stage 2-3), character growth, three save slots, and the complete story for 1-1 through 3-4 from the Setting Collection (设定集).

![Battle screen](slides/assets/battle_screen.png)

---

## 1. Feature Overview

- **Turn-based combat**: Basic Attack / Skill / Ultimate; action order is Wind > Electric > Ice > Fire > Light > Dark; same element: player side first; same side: lower position first.
- **Six-element Skills**: Wind (split), Fire (Burn), Ice (splash + Freeze), Electric (three random hits), Dark (splash), Light (healing).
- **Status effects**: Burn (燃烧), Freeze (冻结), Ascension (升腾), Holy Light (圣光; immune to one damage instance within 3 of the target's own turns, cleared on hit), Disarm (缴械), Thought Crime (思想罪), Art (艺术).
- **Six characters**: AdlerAsas (阿德勒·阿萨斯), Chen (陈威), DawnSpring (王黎), Winston (邱翼), Sun (柳日成), Algernon (徐缥); each has its own Ultimate charge condition.
- **Seven enemy types**: Lion (草原野兽), Citizen (发狂的市民), theaGuard (戏班打手), boardGuard (丹右卫兵), nobGuard (贵族士兵), Spring (不死泉阴影), Blossom (布劳苏尔).
- **Boss mechanics**: Spring (不死泉阴影) uses Death Substitute (替死) to revive automatically; Blossom (布劳苏尔) uses Metamorphosis (蜕变) to summon nobGuard (贵族士兵) (max 5) and deal AoE damage.
- **Stages and waves**: 1-1 to 1-4, 2-1 to 2-3, 3-1 to 3-4; 2-3 has two waves.
- **Flow**: Main Menu → New Game / Load Save → Stage Select → Team → Story (pre-battle) → Battle → Story (post-battle) → Growth → Auto-Save.
- **Save system**: 3 text slots, version/field validation, temporary-file replacement; a bad save leaves memory unchanged.
- **Growth**: 3 participating characters gain +1 level per clear, level cap 30; cleared stages can be replayed to grind.
- **Codex / damage preview**: view character and enemy skills/stats; selecting a target shows estimated damage.
- **Reproducible randomness**: every battle can be fixed with `--seed`.

---

## 2. Build and Run

### 2.1 Requirements

- Windows 10/11
- `g++` (MinGW-w64 with C++11 support; verified with `g++ 16.2.0`)
- PowerShell 5.1 or Windows Terminal
- No third-party C++ libraries; no network required

### 2.2 One-Command Build

Run from the project root:

```powershell
powershell -ExecutionPolicy Bypass -File .\build.ps1
```

Output: `build\clock_relic.exe`

### 2.3 Manual g++ Command (C++11)

In PowerShell:

```powershell
$src = Get-ChildItem -Path .\src -Recurse -Filter *.cpp | ForEach-Object { $_.FullName }
g++ -std=c++11 -O2 -Wall -Wextra `
  -I .\src -I .\src\core -I .\src\model -I .\src\battle `
  -I .\src\game -I .\src\ui -I .\src\data -I .\src\tests `
  -finput-charset=UTF-8 -fexec-charset=UTF-8 `
  -static-libgcc -static-libstdc++ `
  @src -o .\build\clock_relic.exe
```

> In CMD, run `for /r src %f in (*.cpp) do @echo %f` first, then list the files after `g++`.

### 2.4 Run

```powershell
.\build\clock_relic.exe
```

Use **Windows Terminal** or a console font that supports Chinese and box-drawing characters. The program switches the console to UTF-8 at startup. If characters are garbled, use:

```powershell
.\build\clock_relic.exe --no-color
```

### 2.5 Command-Line Options

| Option | Description |
|---|---|
| `--no-color` | Disable ANSI colors for legacy consoles |
| `--no-clear` | Do not clear the screen; useful for capturing full output |
| `--seed <N>` | Set the random seed (used by `--battle` / `--sim`) |
| `--selftest` | Run 63 built-in self-tests and exit |
| `--battle <stage-id>` | Run one auto-battle and print the log |
| `--all` | Add all 6 characters for `--battle` / `--sim` |
| `--team a,b,c` | Set the team |
| `--level <N>` | Set the whole team's level (testing/balance) |
| `--sim <stage-id> <count>` | Batch-simulate win rate |
| `--progress` | Simulate stages in order from the initial team |

Examples:

```powershell
.\build\clock_relic.exe --selftest
.\build\clock_relic.exe --battle 1-1 --seed 42
.\build\clock_relic.exe --battle 3-4 --all --team AdlerAsas,Winston,Sun --level 20
.\build\clock_relic.exe --sim 3-4 20 --all --team AdlerAsas,Chen,DawnSpring --level 20
.\build\clock_relic.exe --progress --seed 7
```

---

## 3. Controls

| Context | Input |
|---|---|
| Main menu / Stage select / Codex | Number selection, `B` to go back |
| Team edit | Enter 1–3 character numbers separated by spaces; `B` to go back |
| Story page | Enter to page / continue |
| Battle action | `1` Basic Attack, `2` Skill, `3` Ultimate, `Q` quit battle |
| Target selection | Enter target number; `B` to go back |
| Confirm | `y` / `n` |
| Save slot | `1` / `2` / `3`; `B` to go back |

The battle page has three panels:

- **Left**: current and next round action preview;
- **Center**: enemy row (top) and ally row (bottom), showing name, element, ATK, DFS, current/max HP; action menu at the bottom;
- **Right**: battle log.

---

## 4. Save Files and Sample Data

| File | Content |
|---|---|
| `sample_data/save_slot1.txt` | New-game initial state (AdlerAsas, Chen, Lv.1) |
| `sample_data/save_slot2.txt` | Stages 1-1 to 2-2 cleared; team AdlerAsas / Chen / DawnSpring; Lv.8/8/6 |
| `sample_data/save_slot3.txt` | All stages cleared; all 6 characters Lv.30 (max); team AdlerAsas / Winston / Sun |

Saves are plain-text `key=value` files; see [sample_data/README.md](sample_data/README.md). Loading validates version, character id, level range, team size/duplicates, and stage id; an invalid save reports an error and leaves memory unchanged.

> Demo tip: start with "New Game" for 1-1, then "Load Save → Slot 3" to show the 3-4 Boss and the full flow.

---

## 5. Testing and Reproduction

### 5.1 Built-in Self-Test

```powershell
.\build\clock_relic.exe --selftest
```

Covers: 6×6 element matrix, damage rounding, action order, status add/remove, Skill cooldown, HP boundaries, Ultimate charge, Holy Light duration/immunity, Algernon charge display, corrupt-save rejection, Spring Death Substitute, Blossom summon cap, 2-3 waves, Ascension timing, growth cap, and 1-1 auto-battle. Current result: **63/63 passed**.

### 5.2 Automated Test Script

```powershell
powershell -ExecutionPolicy Bypass -File .\tests\run_tests.ps1
```

The script builds, runs self-tests, four auto-battles, and six interactive flows; logs are written to `tests/actual/`. Current result: **ALL TESTS PASS**.

> Native program output is captured with `cmd` raw redirection instead of a PowerShell pipeline + `Out-File`, so UTF-8 Chinese logs are not decoded as ANSI/GBK on different PowerShell/code-page setups.

### 5.3 Test Documentation

Full test cases, starting states, inputs, expected/actual results, and verdicts:

- [tests/test_results.md](tests/test_results.md)
- [tests/actual/](tests/actual/) (actual run logs)

### 5.4 Reproducibility

```powershell
.\build\clock_relic.exe --battle 1-1 --seed 42 --no-color
```

The same seed produces an identical log hash; different seeds produce different results. Tests assert only deterministic results; randomness is fixed by seed.

---

## 6. Project Structure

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
├── sample_data/         sample saves + format notes
├── design/              class diagram PNG + responsibility table
├── tests/               test report + automation + inputs/logs
├── slides/              presentation + screenshot assets
├── individual_submission/  personal pseudocode + contribution report
├── build.ps1
├── README.md
├── README_en.md
├── ai_source_log.md
├── ai_source_log_en.md
├── 设定集.md
└── 项目规划.md (project plan)
```

### 6.1 Story Maintenance

- Story text is in [src/game/StoryRepository.cpp](src/game/StoryRepository.cpp).
- The `pre` / `post` text for 1-1 to 3-4 is integrated; the story page automatically paginates at 18 lines/page, and `- （翻页）` forces a page break.
- To add new story, replace the corresponding `kPreXX` / `kPostXX` string; the page handles width/line pagination and Enter paging.
- Each stage's story is independent and is not hard-coded in the UI.

---

## 7. Design Highlights (OOP / C++11)

- **Encapsulation**: `Unit` stats, statuses, and cooldowns are private/controlled; `Roster` manages character lifetime; `Battle` manages combat units.
- **Inheritance**: `Unit` → `Character` → 6 character subclasses; `Unit` → `Enemy` → `BossEnemy` → `Spring` / `Blossom`.
- **Polymorphism**: virtual `normal_atk` / `common_tech` / `fini_tech`; `StatusEffect` hooks; overridden `onLethal` / `canUseUltimate`.
- **Composition and ownership**: `Battle` owns combat units via `std::vector<std::unique_ptr<Unit>>`; `Roster` owns characters; `Unit` owns statuses; virtual destructor + deleted copy to avoid slicing.
- **Lifetime**: battles clone characters from the roster at full HP; growth is written back after battle; death does not destroy the roster.
- **C++11**: `enum class`, `override`, `unique_ptr`, STL containers/algorithms, `std::function`, lambdas, `std::mt19937`, `std::to_string`; no C++14/17 features.
- **Patterns**: Strategy (element Skills), State (statuses), Template Method (round phases), Factory (unit creation), Facade (`ConsoleUI`).

See [design/class_diagram_en.md](design/class_diagram_en.md) for the full responsibility table, Mermaid class diagram, and sequence diagrams.

---

## 8. Balance and Difficulty

- Growth is linear from base stats: `atk = base × (1 + 0.08 × (L-1))`, `maxHp = base × (1 + 0.10 × (L-1))`, `dfs = min(0.8, base + 0.005 × (L-1))`; level cap 30.
- Standard difficulty is balanced around a first clear without grinding; auto-progress clears 10/11 stages, and 3-4 needs about Lv.16 or replaying cleared stages.
- All tunable values are centralized in `src/data/Balance.hpp` and the stage multipliers in `src/game/LevelManager.cpp`.
- Auto-simulation examples:

```powershell
.\build\clock_relic.exe --progress --seed 7
.\build\clock_relic.exe --sim 3-4 20 --all --team AdlerAsas,Chen,DawnSpring --level 20
```

---

## 9. AI Usage

This project was completed with AI assistance. See [ai_source_log.md](ai_source_log.md) for tools, files, suggestions, and verification steps. All AI-generated code was compiled locally (`-std=c++11 -Wall -Wextra`), self-tested, auto-battled, and run through interactive flows; see [individual_submission/contribution_report_en.md](individual_submission/contribution_report_en.md) for individual contributions.

---

## 10. FAQ

**Q: Chinese characters are garbled?**  
A: The program calls `SetConsoleOutputCP(CP_UTF8)` at startup. If garbling remains, use Windows Terminal or add `--no-color`. Do not use the legacy CMD default font.

**Q: The battle page border is misaligned?**  
A: Use a console at least 120 columns wide; the three panels shrink when narrow. A monospaced CJK font such as NSimSun works best.

**Q: The executable exits immediately after double-clicking?**  
A: Run it from the project root, ensure `sample_data/` exists, or run `.\build\clock_relic.exe` in PowerShell.

**Q: 3-4 is too hard?**  
A: It is the final boss. Replay cleared stages to grind, or switch to Winston (邱翼) / Sun (柳日成) / Algernon (徐缥) and use element counters and statuses.

**Q: The save is corrupted?**  
A: Loading validates and rejects invalid saves. Delete the corresponding `sample_data/save_slotN.txt` and start a new game, or use a sample save in `sample_data/`.

---

## 11. Known Limitations

- Pure command-line UI; no graphics or sound. The 1-1 to 3-4 story is integrated; story pages are read with Enter.
- Enemy AI is rule-based random decision-making, not optimal play.
- Some late stages require grinding or a different team under standard difficulty; this is part of the repeatable-growth design.
- UTF-8/color handling targets Windows consoles; other platforms need platform-specific changes in `Console.cpp`.

---

## 12. Submission Index

| Requirement | File |
|---|---|
| Source code | `src/` |
| Sample data | `sample_data/` |
| Build instructions | `README_en.md`, `build.ps1` |
| Class diagram / responsibility table | `design/class_diagram_en.md`, `design/class_diagram_en.png` |
| Test results | `tests/test_results.md`, `tests/run_tests.ps1`, `tests/actual/` |
| AI log | `ai_source_log.md` |
| Slides | `slides/final_presentation_en.pptx` |
| Personal pseudocode | `individual_submission/personal_pseudocode_en.md` |
| Individual contribution | `individual_submission/contribution_report_en.md` |
