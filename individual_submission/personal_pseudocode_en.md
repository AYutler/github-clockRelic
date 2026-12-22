# Individual Pseudocode: Core Logic

> Note: This is not full C++ source code, but high-level pseudocode of the core logic, for classroom explanation and teacher review.  
> Corresponding code: `src/battle/*`, `src/model/*`, `src/game/*`.

---

## 1. Battle Main Loop

```text
PROCEDURE Battle.run()
    spawnWave(0)
    round <- 1

    WHILE NOT aborted
        order <- TurnManager.buildOrder(allUnits(), round)
        render()

        IF order is empty THEN
            IF allPlayersDead() THEN RETURN DEFEAT
            RETURN VICTORY
        END IF

        FOR EACH unit IN order
            IF unit is dead THEN CONTINUE

            processTurn(unit)
            cleanupStatuses()

            IF aborted THEN RETURN ABORTED
            IF allPlayersDead() THEN RETURN DEFEAT

            IF allEnemiesDead() THEN
                IF hasMoreWaves() THEN
                    spawnWave(nextWave)
                    order <- empty          // old enemies are destroyed; end this round
                    clearTemporaryStatuses()
                    resetSkillCooldowns()
                    log("第二波敌人出现！")
                    BREAK OUT OF FOR
                ELSE
                    RETURN VICTORY
                END IF
            END IF
        END FOR

        round <- round + 1
        FOR EACH unit IN allUnits()
            unit.onRoundStart(round)
        END FOR

        IF allPlayersDead() THEN RETURN DEFEAT
        IF allEnemiesDead() AND noMoreWaves() THEN RETURN VICTORY
    END WHILE
END PROCEDURE
```

---

## 2. A Single Unit's Turn

```text
PROCEDURE processTurn(unit)
    unit.onTurnStart()                 // Burn (燃烧) and other "before action" effects
    cleanupStatuses()
    IF unit is dead THEN RETURN

    IF unit has FREEZE THEN
        log("被冻结，跳过行动")
        remove FREEZE
        unit.onEvent(TURN_SKIPPED)
        unit.onTurnEnd()
        RETURN
    END IF

    IF unit has THOUGHT_CRIME THEN
        log("受到思想罪影响")
        neighbors <- adjacentLiving(unit)
        raw <- rawWithOutgoing(unit, 0.5)
        FOR EACH n IN neighbors
            dealRawDamage(unit, n, raw, "Thought Crime (思想罪)")
        END FOR
        remove THOUGHT_CRIME
        unit.onEvent(TURN_SKIPPED)
        unit.onTurnEnd()
        RETURN
    END IF

    IF unit is enemy THEN
        action <- EnemyAI.decide(unit, battle)
    ELSE IF autoMode THEN
        action <- autoPlayerAction(unit)
    ELSE
        action <- provider(battle, unit)    // console input
    END IF

    IF action is NONE OR aborted THEN RETURN
    IF action.target is dead THEN retarget(action)
    IF action needs target AND target is null THEN RETURN

    executeAction(unit, action)
    unit.onTurnEnd()
    cleanupStatuses()
END PROCEDURE
```

---

## 3. Action Execution and Ultimate Charge

```text
PROCEDURE executeAction(actor, action)
    SWITCH action.type
        CASE NORMAL:
            actor.normal_atk(action.target)
            actor.onEvent(NORMAL_ATTACK)
            actor.onEvent(ACTION)
        CASE SKILL:
            actor.common_tech(action.target)
            actor.markSkillUsed(currentRound)     // available at currentRound + 3
            actor.onEvent(SKILL)
            actor.onEvent(ACTION)
        CASE ULTIMATE:
            actor.fini_tech(action.target)
            actor.onUltUsed()                     // reset charge/combo
            actor.onEvent(ULTIMATE)
    END SWITCH
    actor.onActionEnd()                           // Disarm (缴械)/Ascension (升腾) cleanup
END PROCEDURE
```

Character charge rules (pseudocode):

```text
ON EVENT(ACTION) FOR AdlerAsas:
    gauge <- min(gauge + 1, 3)
    IF gauge == 3 THEN ultReady <- TRUE

ON EVENT(SKILL) FOR Chen OR DawnSpring:
    gauge <- gauge + 1
    IF gauge >= threshold THEN ultReady <- TRUE

ON EVENT(HIT) FOR Winston:
    gauge <- gauge + 1
    IF gauge >= 3 THEN ultReady <- TRUE

ON EVENT(KILL) FOR Sun:
    ultReady <- TRUE

ON EVENT(NORMAL_ATTACK) FOR Algernon:
    IF NOT ultReady THEN
        streak <- streak + 1
        gauge <- streak
        IF streak >= 3 THEN
            streak <- 3
            gauge <- 3
            ultReady <- TRUE
        END IF
    ELSE
        gauge <- 3                  // fully charged: further basic attacks do not increase
    END IF

ON EVENT(SKILL) FOR Algernon:
    IF NOT ultReady THEN
        streak <- 0                 // before full: Skill interrupts the basic-attack streak
        gauge <- 0
    ELSE
        gauge <- 3                  // full charge can be held; Skill does not clear it
    END IF

ON EVENT(TURN_SKIPPED) FOR Algernon:
    IF NOT ultReady THEN
        streak <- 0
        gauge <- 0
    ELSE
        gauge <- 3
    END IF

ON ULT_USED:
    gauge <- 0
    streak <- 0
    ultReady <- FALSE
```

---

## 4. Action Order

```text
FUNCTION buildOrder(units, round)
    alive <- units where alive
    SORT alive BY
        hasAscend DESC,                 // Ascension (升腾) first
        elementPriority ASC,            // Wind 0 > Electric 1 > Ice 2 > Fire 3 > Light 4 > Dark 5
        sidePriority ASC,               // player 0 before enemy 1
        position ASC
    RETURN alive
END FUNCTION
```

---

## 5. Damage Resolution

```text
FUNCTION rawValue(attacker, rate)
    RETURN floor(attacker.atk * rate)
END FUNCTION

FUNCTION mitigate(raw, attacker, defender, consumeShield)
    IF raw <= 0 THEN RETURN 0
    value <- raw
    value <- value * elementMultiplier(attacker.element, defender.element)
    value <- value * (1 - defender.dfs)
    damage <- floor(value)
    IF damage < 1 THEN damage <- 1

    IF consumeShield THEN
        damage <- defender.modifyIncoming(damage)   // Holy Light (圣光) can reduce to 0
    ELSE IF defender has HOLY_LIGHT THEN
        damage <- 0                                 // preview
    END IF
    RETURN max(damage, 0)
END FUNCTION

FUNCTION compute(attacker, defender, rate)
    raw <- rawValue(attacker, rate)
    raw <- attacker.modifyOutgoing(raw)             // Art (艺术) ×1.3 / Disarm (缴械) 0
    RETURN mitigate(raw, attacker, defender, TRUE)
END FUNCTION
```

Six-element Skills (high level):

```text
WIND:
    total <- rawWithOutgoing(caster, 2.4)
    each  <- max(1, total / livingOpponents.count)
    FOR EACH enemy IN livingOpponents:
        dealRawDamage(caster, enemy, each)

FIRE:
    raw <- rawWithOutgoing(caster, 1.6)
    dealRawDamage(caster, target, raw)
    IF target alive:
        burn <- max(1, floor(target.maxHp * 0.05))
        target.addStatus(Burn (燃烧), burn, caster.id, 2 turns)

ICE:
    raw <- rawWithOutgoing(caster, 1.8)
    adjacent <- adjacentLiving(target)              // snapshot adjacent before main target
    dealRawDamage(caster, target, raw)
    splash <- max(1, floor(raw * 0.5))
    FOR EACH a IN adjacent:
        dealRawDamage(caster, a, splash)
    IF target alive: target.addStatus(Freeze (冻结))

ELECTRIC:
    dealDamage(caster, target, 1.0)
    REPEAT 3 TIMES:
        randomEnemy <- randomLivingOpponent(caster)
        IF randomEnemy != null:
            dealDamage(caster, randomEnemy, 0.3)

DARK:
    raw <- rawWithOutgoing(caster, 1.7)
    adjacent <- adjacentLiving(target)
    dealRawDamage(caster, target, raw)
    splash <- max(1, floor(raw * 0.6))
    FOR EACH a IN adjacent:
        dealRawDamage(caster, a, splash)

LIGHT:
    dealDamage(caster, target, 1.5)
    allies <- livingAllies(caster) SORT BY hp/maxHp ASC
    healAmount <- floor(caster.atk * 1.5)
    FOR first 2 allies:
        heal(ally, healAmount)
```

---

## 6. Enemy AI

```text
FUNCTION decide(self, battle)
    IF self.canUseUltimate() THEN
        RETURN ULTIMATE(null)               // Ultimate has priority

    IF self.skillReady(battle.round) THEN
        IF self.scheduledRound < 0 THEN
            self.scheduledRound <- battle.round + random(0..2)
        END IF
        IF battle.round >= self.scheduledRound THEN
            target <- randomLivingOpponent(self)
            IF target != null THEN
                self.markSkillUsed(battle.round)
                self.onSkillUsed()
                self.scheduledRound <- -1
                RETURN SKILL(target)
            END IF
        END IF
    END IF

    RETURN NORMAL(randomLivingOpponent(self))
END FUNCTION
```

---

## 7. Status Hooks

```text
BURN.onTurnStart(owner):
    dealIndirectDamage(owner, damagePerTurn, sourceId, "Burn (燃烧)")

FREEZE:
    Battle checks at round start: remove and skip action

ASCEND:
    targetRound <- round when Ascension is granted + 1
    grantsPriority(round): RETURN round >= targetRound
    onActionEnd / onTurnEnd:
        only remove when round >= targetRound
        // In the round Chen uses his Ultimate, the target may act once
        // without consuming Ascension.

HOLY_LIGHT:
    roundsLeft <- 3                 // 3 of the target's own turns
    modifyIncoming(damage):
        IF NOT used THEN
            used <- TRUE
            roundsLeft <- 0
            RETURN 0                // first damage is immune
        RETURN damage
    expired(): RETURN used OR roundsLeft <= 0
    onTurnEnd(): roundsLeft <- roundsLeft - 1
        // Freeze/skip also counts as one of the target's turns

DISARM.modifyOutgoing(damage):
    RETURN 0
DISARM.onActionEnd:
    remove

THOUGHT_CRIME:
    Battle handles at round start; remove after processing

ART.modifyOutgoing(damage):
    IF round <= expireRound THEN RETURN floor(damage * 1.3)
    RETURN damage
ART.onRoundStart:
    IF round > expireRound THEN remove
```

---

## 8. Save and Load

```text
FUNCTION save(slot, data)
    path <- "sample_data/save_slot" + slot + ".txt"
    temp <- path + ".tmp"
    OPEN temp FOR WRITE
    WRITE "version=1"
    WRITE "cleared=" + join(data.cleared, ",")
    WRITE "team=" + join(data.team, ",")
    FOR EACH (id, level) IN data.levels:
        WRITE "level." + id + "=" + level
    WRITE "story_seen=" + join(data.storySeen, ",")
    CLOSE
    remove(path)
    rename(temp, path)
END FUNCTION

FUNCTION load(slot)
    temp <- empty SaveData
    FOR EACH line IN file:
        key, value <- split(line, "=")
        SWITCH key:
            "version": temp.version <- int(value)
            "cleared": temp.cleared <- set(value)
            "team": temp.team <- list(value)
            "level.*": temp.levels[role] <- int(value)
            "story_seen": temp.storySeen <- set(value)
    END FOR

    IF NOT validate(temp) THEN
        RETURN error("Invalid save")          // caller's data is unchanged
    END IF
    RETURN temp
END FUNCTION
```

---

## 9. Waves and Victory

```text
FUNCTION spawnWave(index)
    clear enemies
    FOR EACH spawn IN level.waves[index]:
        enemy <- EnemyFactory.create(spawn.type, spawn.position)
        enemy.scaleStats(level.atkScale, level.hpScale)
        addEnemy(enemy)
    END FOR
END FUNCTION

FUNCTION checkVictory()
    RETURN livingEnemies is empty AND noMoreWaves()
END FUNCTION

FUNCTION checkDefeat()
    RETURN livingPlayers is empty
END FUNCTION
```

---

## 10. Important Boundaries

1. **Cooldown counts global rounds**: after release at T, T+1/T+2 are unavailable, T+3 is available; Freeze still counts as a round passing.
2. **Freeze**: if the target has not acted this round, skip this round; if it has already acted, skip the next round.
3. **Ice/Dark splash**: snapshot adjacent units first, then deal main-target damage; splash still resolves if the main target dies.
4. **Wind split**: compute total outgoing damage, split evenly among living enemies; each target applies its own defense/element multiplier.
5. **Electric randomness**: main target 1.0× + three random 0.3× hits; the same target can be hit repeatedly.
6. **Spring (不死泉阴影) Death Substitute (替死)**: on lethal damage, restore 30% max HP, once per battle, no action cost.
7. **Blossom (布劳苏尔) summon**: at most 5 nobGuard (贵族士兵); no further summons at the cap.
8. **Growth**: only the 3 participating characters; level cap 30; replaying cleared stages can continue growth.
9. **Holy Light (圣光)**: immune to one damage instance within 3 of the target's own turns; cleared on the first hit; Freeze/skip counts as one turn.
10. **Algernon (徐缥) charge**: 3 consecutive Basic Attacks; before full, Skill resets; after full, Skill/Basic Attack do not interrupt; Ultimate resets.
