# AI Usage and Source Log (ai_source_log.md)

> This file records the AI tools, tasks involved, suggested content, and verification steps according to course requirements, for the instructor to review.  
> Project: Clock Relic C++ Final Project  
> Date: 2026-12  
> Student: Yu Yue
> Student ID: 2510061

---

## 1. AI Tools Used

| Tool/Model | Version/Entry | Purpose |
|---|---|---|
| DeepSeek V4 Flash | DeepSeek Harness (DSH) session | Requirements breakdown, C++11 code drafts, test scripts, documentation and slide drafts |
| Local `g++` | 16.2.0 (MinGW-w64) | Compilation, warning checks, runtime verification (non-AI) |
| PowerShell 5.1 | Windows 10/11 | Build and automated testing (non-AI) |
| Python 3.11 + python-pptx / Pillow | Provided with the DSH runtime | Generate class diagram PNG, terminal screenshots, PPTX (non-AI code generation) |

No other online code generation services were used; no private course code/data was uploaded to external networks.

---

## 2. Tasks and Files Involving AI

| File/Module | AI Involvement | Student-Confirmed Content |
|---|---|---|
| `项目规划.md` | Organized task boundaries, rule adjudication, and phase plan based on `项目大纲.md` and `设定集.md` | Rule numbering, priorities, deliverable scope |
| `src/core/*` | `Types`, `Rng`, `TextUtil`, `Console` Debug | UTF-8/Chinese width, Windows console behavior |
| `src/model/Unit.*`, `StatusEffect.*` | Unit base class, seven status effects, cooldown/charge interfaces | Status timing, cooldown semantics (counted by full rounds) |
| `src/model/Character.*`, `Characters.*` | Growth formula, ultimate charge | Character IDs, skill names, charge conditions |
| `src/model/Enemy.*`, `Enemies.*` | Boss special mechanics | Boss conditions, summon cap, skill names |
| `src/battle/Battle.*` | Turn loop, damage/healing, waves, victory/defeat, redirection | Action order, Freeze/Thought Crime handling, wave retention rules |
| `src/battle/TurnManager.*` | Action order sorting | Wind > Electric > Ice > Fire > Light > Dark; Ascension takes priority |
| `src/battle/DamageCalculator.*` | Damage formula, element multipliers, defense | Rounding, minimum damage, Disarm/Holy Light |
| `src/battle/EnemyAI.*` | Enemy ultimate priority, random skill plan within three turns | Random targets, Boss priority |
| `src/battle/SkillResolver.*` | Six-element skill effects | Wind even split, Fire burn, Ice/Dark splash, Electric random, Light healing |
| `src/game/Game.*` | Top-level flow, growth, auto-save | New Game/Load/Level/Story/Results |
| `src/game/Roster.*` | Roster, formation, levels, battle cloning | Team cap 3, only participating characters grow |
| `src/game/LevelManager.*` | 11 levels, 2-3 double waves, enemy multipliers | Number/config of levels, character join points |
| `src/game/SaveManager.*` | Three-slot text saves, validation, atomic writes | Save fields, corrupted-save behavior |
| `src/game/StoryRepository.*` | Story text for 1-1 to 3-4 | Independent key per level, editable locations |
| `src/ui/ConsoleUI.*`, `BattleRenderer.*` | Menus, three-column battle page, input validation | Chinese width, button enabled state, target selection |
| `src/tests/SelfTest.*` | 63 self-tests | Whether assertions cover course requirements |
| `tests/run_tests.ps1`, `tests/inputs/*` | Automated test scripts and inputs | Whether cases are reproducible and logs are correct |
| `README.md`, `design/class_diagram.md`, `tests/test_results.md` | Documentation drafts | Content consistent with code, no exaggeration |
| `slides/final_presentation.pptx` | Slide drafts | Presentation order, timing, screenshots |
| `individual_submission/*` | Individual pseudocode/contribution report drafts | Add contributions and reflections |

---

## 3. Requirements and Prompt Summary

Original materials provided by the student:

1. `项目大纲.md`: the instructor's submission requirements for the individual project (4–6-step operation flow, at least two collaborating classes, at least five test cases, README, class diagram/responsibility table, test report, AI log, slides, individual materials).
2. `设定集.md`: game theme, six elements, six characters, seven enemies, levels, UI and flow, character join order.

Key decisions confirmed by the student:

- Title: Clock Relic.
- Chinese three-column tab-separated interface + colors; UTF-8.
- 3 save slots; repeatable grinding for growth; level cap 30; only the 3 participating characters grow.
- Story: 1-1 to 3-4 integrated; `- （翻页）` in 3-3 / 3-4 is treated as a forced page-break marker.
- Standard difficulty; enemy basic attacks randomly select a living ally.
- Produce `.pptx` + class diagram PNG.
- Rule adjustment: skill cooldown is counted by full rounds; Winston(邱翼)'s "attacked" counter includes indirect damage.

AI generated drafts under these constraints; the student confirmed the rules and deliverable scope item by item.

---

## 4. What Was AI-Generated and What Was Provided by the Student

### 4.1 Student-Provided

- Game theme, characters, enemies, levels, element relationships, skill names, ultimate conditions, and other **setting content**.
- Key semantics in rule adjudication (cooldowns, attacked counter, growth cap, replayability, etc.).
- Deliverable scope, presentation format, interface language.
- Preliminary logical ideas for the class structure and C++ implementation, handed to AI for optimization and debugging.
- Final acceptance: compilation, playtesting, confirmation of test results, classroom presentation.

### 4.2 AI-Generated

- Some C++11 code drafts and some optimization/debugging based on the above settings (battle loop, UI, saves, tests).
- Text drafts for documentation and slides, class diagram drawing scripts, terminal screenshot scripts.
- Drafts of test cases and automation scripts.

---

## 5. Verification and Testing Steps

### 5.1 Compilation Verification

```powershell
powershell -ExecutionPolicy Bypass -File .\build.ps1
```

- Uses `-std=c++11 -O2 -Wall -Wextra`.
- All 24 `.cpp` files compiled successfully with no warnings.
- Artifact: `build\clock_relic.exe`.

### 5.2 Self-Test

```powershell
.\build\clock_relic.exe --selftest
```

Actual result: `63/63 passed`, `SELFTEST PASS`. Covers element matrix, damage, action order, status effects, cooldowns, boundaries, charge, Holy Light duration, Algernon(徐缥) charge display, corrupted saves, Spring death substitution, Blossom cap, waves, Ascension timing, growth, auto battle.

### 5.3 Auto Battle

```powershell
.\build\clock_relic.exe --battle 1-1 --seed 42
.\build\clock_relic.exe --battle 1-4 --all --team AdlerAsas,Chen,DawnSpring --level 10 --seed 3
.\build\clock_relic.exe --battle 2-3 --all --team AdlerAsas,Chen,DawnSpring --level 12 --seed 5
.\build\clock_relic.exe --battle 3-4 --all --team AdlerAsas,Winston,Sun --level 20 --seed 9
```

All four battles were victories; the 1-4 log contains "death substitution", and the 2-3 log contains "second wave".

### 5.4 Interaction Flow

```powershell
powershell -ExecutionPolicy Bypass -File .\tests\run_tests.ps1
```

Covers: New Game, locked level, ultimate not charged, invalid menu, out-of-range target, loading sample save slot 3. Actual result: `ALL TESTS PASS`.

### 5.5 Reproducibility

- Same seed twice: 1-1 logs have identical SHA256.
- Different seeds produce different results.
- Test scripts do not depend on the network; all inputs/outputs are under `tests/`.

### 5.6 Manual Playtest

- Completed in Windows Terminal: New Game → 1-1 → battle victory → post-battle story → growth → auto-save.
- Loaded `sample_data/save_slot3.txt`, entered 3-4, verified Boss summon/ultimate, three-column UI, target selection, and exiting battle.
- Checked Chinese alignment, color toggle, and `--no-color` fallback.

---

## 6. Parts Where AI Was Not Used at All

- Game settings, characters/enemies/levels content.
- Compilation, running, test execution, playtest acceptance.
- Classroom presentation, Q&A, individual contribution statement.

---

## 7. Academic Integrity Statement

- This log truthfully describes the scope of AI tool involvement; no AI-generated content is concealed.
- AI-assisted code/documentation was locally compiled, tested, and manually checked.
- External references: C++11 standard library documentation, `python-pptx` documentation, Windows Console API documentation; no code was copied without attribution.

Student signature: Yu Yue
Date: 2026.12.19