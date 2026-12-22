# 个人伪代码：核心逻辑

> 说明：以下不是完整 C++ 源码，而是核心逻辑高层伪代码，便于课堂讲解与教师检查。  
> 对应代码：`src/battle/*`、`src/model/*`、`src/game/*`。

---

## 1. 战斗主循环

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
                    order <- empty          // 旧敌已销毁，本轮直接结束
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

## 2. 单个单位回合

```text
PROCEDURE processTurn(unit)
    unit.onTurnStart()                 // 燃烧等“行动前”效果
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
            dealRawDamage(unit, n, raw, "思想罪")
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
        action <- provider(battle, unit)    // 控制台输入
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

## 3. 行动执行与充能

```text
PROCEDURE executeAction(actor, action)
    SWITCH action.type
        CASE NORMAL:
            actor.normal_atk(action.target)
            actor.onEvent(NORMAL_ATTACK)
            actor.onEvent(ACTION)
        CASE SKILL:
            actor.common_tech(action.target)
            actor.markSkillUsed(currentRound)     // 冷却到 currentRound + 3
            actor.onEvent(SKILL)
            actor.onEvent(ACTION)
        CASE ULTIMATE:
            actor.fini_tech(action.target)
            actor.onUltUsed()                     // 重置充能/连击
            actor.onEvent(ULTIMATE)
    END SWITCH
    actor.onActionEnd()                           // 缴械/升腾等清理
END PROCEDURE
```

角色充能规则（伪代码）：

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
        gauge <- 3                  // 已满充，继续普攻不再增加
    END IF

ON EVENT(SKILL) FOR Algernon:
    IF NOT ultReady THEN
        streak <- 0                 // 未满充时战技打断连续普攻
        gauge <- 0
    ELSE
        gauge <- 3                  // 满充可以攒着，战技不清空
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

## 4. 行动顺序

```text
FUNCTION buildOrder(units, round)
    alive <- units where alive
    SORT alive BY
        hasAscend DESC,                 // 升腾优先
        elementPriority ASC,            // 风 0 > 电 1 > 冰 2 > 火 3 > 光 4 > 暗 5
        sidePriority ASC,               // 我方 0 先于敌方 1
        position ASC
    RETURN alive
END FUNCTION
```

---

## 5. 伤害结算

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
        damage <- defender.modifyIncoming(damage)   // 圣光可归零
    ELSE IF defender has HOLY_LIGHT THEN
        damage <- 0                                 // 预览
    END IF
    RETURN max(damage, 0)
END FUNCTION

FUNCTION compute(attacker, defender, rate)
    raw <- rawValue(attacker, rate)
    raw <- attacker.modifyOutgoing(raw)             // 艺术 ×1.3 / 缴械 0
    RETURN mitigate(raw, attacker, defender, TRUE)
END FUNCTION
```

六元素战技（高层）：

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
        target.addStatus(Burn(burn, caster.id, 2 turns))

ICE:
    raw <- rawWithOutgoing(caster, 1.8)
    adjacent <- adjacentLiving(target)              // 先取相邻，再打主目标
    dealRawDamage(caster, target, raw)
    splash <- max(1, floor(raw * 0.5))
    FOR EACH a IN adjacent:
        dealRawDamage(caster, a, splash)
    IF target alive: target.addStatus(Freeze())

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

## 6. 敌方 AI

```text
FUNCTION decide(self, battle)
    IF self.canUseUltimate() THEN
        RETURN ULTIMATE(null)               // 大招优先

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

## 7. 状态钩子

```text
BURN.onTurnStart(owner):
    dealIndirectDamage(owner, damagePerTurn, sourceId, "燃烧")

FREEZE:
    由 Battle 在回合开始检查：移除并跳过行动

ASCEND:
    targetRound <- 得到升腾时的 round + 1
    grantsPriority(round): RETURN round >= targetRound
    onActionEnd / onTurnEnd:
        只有 round >= targetRound 时才允许移除
        // 陈威放大招的当前回合，目标先行动一次也不会消耗升腾

HOLY_LIGHT:
    roundsLeft <- 3                 // 目标自己的 3 个回合
    modifyIncoming(damage):
        IF NOT used THEN
            used <- TRUE
            roundsLeft <- 0
            RETURN 0                // 首次伤害免疫
        RETURN damage
    expired(): RETURN used OR roundsLeft <= 0
    onTurnEnd(): roundsLeft <- roundsLeft - 1
        // 冻结/跳过也算目标的一个回合

DISARM.modifyOutgoing(damage):
    RETURN 0
DISARM.onActionEnd:
    移除

THOUGHT_CRIME:
    由 Battle 在回合开始处理；处理完移除

ART.modifyOutgoing(damage):
    IF round <= expireRound THEN RETURN floor(damage * 1.3)
    RETURN damage
ART.onRoundStart:
    IF round > expireRound THEN 移除
```

---

## 8. 存档与读档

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
        RETURN error("存档非法")          // 不修改调用方数据
    END IF
    RETURN temp
END FUNCTION
```

---

## 9. 波次与胜负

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

## 10. 重点的边界

1. **冷却按全体回合计**：释放后 T+1/T+2 不可用，T+3 可用；被冻结也算一回合过去。
2. **冻结**：如果本回合未行动，本回合跳过；如果已行动，下一回合跳过。
3. **冰/暗溅射**：先记录相邻单位，再对主目标造成伤害；主目标死亡也会正常溅射。
4. **风均摊**：总出伤先算，再平均分给所有存活敌人；每个目标各自计算防御/属性。
5. **电随机**：主目标 1.0 倍 + 3 次 0.3 倍，可重复命中同一目标。
6. **Spring 替死**：致命伤时自动恢复 30% 最大生命，每场 1 次，不消耗行动。
7. **Blossom 召唤**：最多 5 个贵族士兵；达到上限后不再召唤。
8. **成长**：只给 3 名参战角色；等级上限 30；重复挑战可继续成长。
9. **圣光**：目标自己的 3 个回合内免疫一次伤害；首次受伤立即清除；冻结/跳过也计 1 个回合。
10. **徐缥充能**：连续 3 次普攻；未满时战技清零；满充后战技/普攻都不打断，释放大招后清零。