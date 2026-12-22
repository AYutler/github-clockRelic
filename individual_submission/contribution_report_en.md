# Individual Contribution Report (Solo Project)

> Project: Clock Relic (时钟拾遗) — C++ Final Project  
> Name: Yu Yue (俞越)  
> Student ID: 2510061  
> Date: December 2026

---

## 1. Project Overview

This project is a Windows command-line turn-based combat game written in C++11. From the main menu, the player enters stage select, chooses a stage, edits the team, reads story pages, and fights turn-based battles. Victory grants character growth and an auto-save. The game contains 6 characters, 7 enemy types, 6 element counters, 7 statuses, 11 stages (including the two-wave stage 2-3), Boss special mechanics, and three save slots; the story for 1-1 to 3-4 is integrated.

The project is a **solo project**, so this report also serves as both "individual contribution statement" and "review/self-review".

---

## 2. Work Breakdown (WBS)

| Phase | Task | Output |
|---|---|---|
| P0 Requirements | Read the teacher's checklist and the setting collection; define rules, UI, saves, growth, and difficulty | `项目规划.md` (project plan), rule decision table |
| P1 Skeleton | Directories, build script, UTF-8 console, base types | `src/core/*`, `build.ps1` |
| P2 Battle Core | Units, statuses, elements, damage, action order, enemy AI, battle loop | `src/model/*`, `src/battle/*` |
| P3 Content | 6 characters, 7 enemies, Ultimates, 11 stages, double waves | `Characters`, `Enemies`, `LevelManager` |
| P4 Outer Layer | Main menu, stage select, story page, team, codex, saves, growth | `Game`, `Roster`, `SaveManager`, `ConsoleUI` |
| P5 Balance/Testing | Numerical simulation, 63 self-tests, 18 workflow cases, bug fixes | `SelfTest`, `tests/*` |
| P6 Documentation/Demo | README, class diagram, test report, AI log, individual materials, slides | `README_en.md`, `design/*`, `slides/*` |

---

## 3. Components I Owned / Implemented

| Component | Files | Contribution |
|---|---|---|
| Rule and balance design | `项目规划.md` (project plan), `src/data/Balance.hpp` | Turned the setting collection into implementable rules; defined cooldowns, damage, statuses, growth, Boss mechanics; participated in difficulty tuning |
| Unit and character system | `src/model/Unit.*`, `Character.*`, `Characters.*` | Designed the `Unit` abstraction, six character Ultimates, charge events; reviewed inheritance/polymorphism/ownership |
| Elements and statuses | `src/model/ElementRules.*`, `StatusEffect.*` | 6×6 counter matrix; Burn (燃烧) / Freeze (冻结) / Ascension (升腾) / Holy Light (圣光) / Disarm (缴械) / Thought Crime (思想罪) / Art (艺术) |
| Battle core | `src/battle/Battle.*`, `TurnManager.*`, `DamageCalculator.*`, `EnemyAI.*`, `SkillResolver.*` | Round loop, action order, damage resolution, enemy plans, six-element Skills, waves, victory/defeat |
| Stages and enemies | `src/model/Enemy.*`, `Enemies.*`, `src/game/LevelManager.*` | 7 enemy types, Spring (不死泉阴影) Death Substitute (替死), Blossom (布劳苏尔) summon/cap, 11 stage configurations and multipliers |
| Roster and growth | `src/game/Roster.*` | Character joining, team editing, levels, participant growth, battle clones |
| Saves | `src/game/SaveManager.*` | Three-slot text saves, version/field validation, atomic write, corrupt-save rejection |
| UI and flow | `src/game/Game.*`, `src/ui/ConsoleUI.*`, `BattleRenderer.*` | Main menu, stage select, story page, team, codex, three-panel battle page, input validation, damage preview |
| Testing | `src/tests/SelfTest.*`, `tests/run_tests.ps1`, `tests/inputs/*` | 63 self-tests + 18 workflow/boundary/exception cases; fixed-seed reproducibility |
| Documentation/Demo | `README_en.md`, `design/class_diagram_en.md`, `tests/test_results.md`, `ai_source_log.md`, `slides/*` | Class diagram/responsibility table, test report, AI log, slides and demo script |

---

## 4. Contribution Statement

### 4.1 Requirements and Design

- Broke the rules in the Setting Collection (设定集) into implementable classes and flows: unit base class, character/enemy inheritance, status hooks, element Skill strategies, and the battle loop.
- Made decisions where the original text was ambiguous (cooldown, splash, randomness, growth cap, wave retention) and recorded each decision in `项目规划.md` (project plan).
- Designed the three-panel battle page, the 4–6 step workflow, three save slots, and sample data.

### 4.2 Code Implementation

- Implemented 24 `.cpp` files under C++11 constraints; used `unique_ptr` for units/statuses/roster, virtual destructors, and deleted copies to avoid slicing.
- Decoupled battle logic from UI through `std::function` callbacks, so auto-tests/simulations need no console.
- Centralized all tunable values in `Balance.hpp` and stage multipliers for easy balance adjustments.

### 4.3 Testing and Debugging

- Wrote 63 built-in self-tests: element matrix, damage rounding, action order, statuses, cooldowns, boundaries, charge, Holy Light duration, Algernon (徐缥) charge display, corrupt saves, Spring (不死泉阴影) Death Substitute (替死), Blossom (布劳苏尔) cap, 2-3 waves, Ascension timing, growth, and 1-1 auto-battle.
- Wrote 18 workflow/boundary/exception cases: new game, locked stage, uncharged Ultimate, invalid menu, out-of-range target, sample-save load, Ascension timing, fixed-seed reproducibility, etc.
- Tuned difficulty through auto-progress simulation: early stages are easy; 2-3/3-2/3-4 need grinding or a different team; the final 3-4 has about an 80% auto win rate at Lv.16.

### 4.4 Documentation and Demo

- Wrote README (build/run/controls/testing/saves/troubleshooting), class diagram and responsibility table, test report, and AI usage log.
- Produced the class diagram PNG, battle-page screenshot, 63 self-test screenshot, and a 10–15 minute slide deck.
- Prepared the demo order: New Game → 1-1 → Load Slot 3 → 3-4 Boss → Test Results.

---

## 5. Self-Review / Peer Review

| Check | Result | Notes |
|---|---|---|
| 4–6 step workflow | Yes | New game/load → stage/team → battle → codex/damage preview → save/reload |
| At least two collaborating classes | Yes | `Unit` / `Character` / `Enemy` / `Battle` / `Roster` / `SaveManager` etc. |
| Encapsulation / inheritance / polymorphism / composition | Yes | See `design/class_diagram_en.md` |
| Object ownership and lifetime | Yes | `unique_ptr`, virtual destructor, deleted copies, battle clones |
| At least 5 test cases | Yes | 18 cases + 63 self-tests |
| Covers initialization/rejection/save/boundary/invalid input | Yes | T01–T17 |
| Offline build | Yes | `g++ -std=c++11`, no third-party C++ libraries |
| README/class diagram/test report/AI log | Yes | See submission index |
| Slides | Yes | `slides/final_presentation_en.pptx` |
| Chinese/UTF-8 | Yes | Verified in Windows Terminal; `--no-color` provided |
| Obvious compiler warnings | No | `-Wall -Wextra` produces no warnings |

---

## 6. Time Investment

| Date | Work | Time |
|---|---|---|
| December 2026 | Requirements, rule decisions, project planning | About 8 hours |
| December 2026 | Core implementation and build/debug | About 21 hours |
| December 2026 | Content/stages/balance | About 15 hours |
| December 2026 | Test cases and automation | 1 hour |
| December 2026 | Documentation, class diagram, slides | 1 hour |
| Total | | About 46 hours |

---

## 7. Challenges and Solutions

| Challenge | Solution |
|---|---|
| Windows console CJK/box-drawing width misalignment | Implemented a UTF-8 display-width function that ignores ANSI escapes; switch code page at startup; three panels adapt to width |
| Ice/Dark splash lost when the main target dies | Snapshot adjacent units before dealing main damage; splash still resolves if the main target dies |
| Cooldown/Freeze interaction | Cooldown uses absolute round numbers; Freeze still advances the cooldown; tests cover T+1/T+2/T+3 |
| 2-3 double wave and status cleanup | Preserve HP/charge across waves; clear temporary statuses; reset Skill cooldowns |
| Corrupt save must not damage memory | Parse into a temporary object and validate; assign only after success; temporary file + replacement |
| Late-game numerical inflation/difficulty spike | Stage enemy multipliers + repeatable growth + level cap 30; tune with auto-simulation |
| Randomness makes tests flaky | All randomness goes through `Rng`; tests fix the seed; same-seed logs have identical hashes |

---

## 8. What I Learned

- How to break a setting collection into classes, interfaces, state machines, and data tables.
- C++11 `unique_ptr`, virtual destructors, deleted copies, and `std::function` callback decoupling.
- Turn-based battle timing: round start → statuses → action → damage → death → round end → waves.
- The code logic behind common game status effects.
- How to explain mechanics, boundary conditions, and rules clearly to an AI.
- Basic Markdown document authoring.

---

## 9. AI Usage Statement

This project was completed with AI assistance. See [../ai_source_log.md](../ai_source_log.md) for tools, files, suggestions, and verification steps. AI-generated code and documents were compiled locally, self-tested, auto-battled, and verified through interactive flows; I can explain the submitted class structure, key functions, and test cases.

---

## 10. Signature

I confirm that the above is true and I am willing to explain the project code and tests in class.

Signature: Yu Yue (俞越)  
Date: 2026.12.19
