import os
from PIL import Image, ImageDraw, ImageFont

ROOT = r"D:\materials\C++\final project"
OUT = os.path.join(ROOT, "design", "class_diagram_en.png")
FONT = "C:/Windows/Fonts/arial.ttf"


def font(size, bold=False):
    path = "C:/Windows/Fonts/arialbd.ttf" if bold else FONT
    try:
        return ImageFont.truetype(path, size)
    except Exception:
        return ImageFont.truetype("C:/Windows/Fonts/msyh.ttc", size, index=0)


def box(draw, x, y, w, h, title, lines, fill, outline, ts=20, bs=15):
    draw.rounded_rectangle([x, y, x + w, y + h], radius=12, fill=fill, outline=outline, width=3)
    draw.text((x + 14, y + 10), title, font=font(ts, True), fill=(20, 20, 20))
    for i, line in enumerate(lines):
        draw.text((x + 14, y + 10 + ts + 8 + i * (bs + 5)), line, font=font(bs), fill=(45, 45, 45))


def arrow(draw, x1, y1, x2, y2, color=(80, 80, 90), width=3):
    import math
    draw.line([x1, y1, x2, y2], fill=color, width=width)
    angle = math.atan2(y2 - y1, x2 - x1)
    length = 12
    left = (x2 - length * math.cos(angle - 0.45), y2 - length * math.sin(angle - 0.45))
    right = (x2 - length * math.cos(angle + 0.45), y2 - length * math.sin(angle + 0.45))
    draw.polygon([(x2, y2), left, right], fill=color)


def main():
    width, height = 1840, 1420
    image = Image.new("RGB", (width, height), (247, 248, 250))
    draw = ImageDraw.Draw(image)

    draw.text((40, 20), "Clock Relic — Class Diagram (Overview)", font=font(36, True), fill=(20, 30, 45))
    draw.text((40, 74), "See design/class_diagram_en.md for the full responsibility table.", font=font(18), fill=(80, 80, 90))
    draw.text((1140, 30), "Legend: arrow = call/dependency; diamond = ownership; triangle = inheritance", font=font(16), fill=(80, 80, 90))

    # Game
    box(draw, 700, 115, 440, 110, "Game", ["Top-level flow / state machine", "run / newGame / loadSlot / playLevel"],
        (207, 226, 243), (52, 101, 164))

    # Row 2
    box(draw, 80, 295, 320, 140, "Roster", ["character roster / levels / team", "join / growParticipants", "createBattleTeam"],
        (220, 238, 220), (70, 130, 80))
    box(draw, 460, 295, 320, 125, "LevelManager", ["stage table / waves / unlock", "find / isUnlocked"],
        (220, 238, 220), (70, 130, 80))
    box(draw, 860, 295, 320, 125, "SaveManager", ["text save / validation", "save / load / validate"],
        (220, 238, 220), (70, 130, 80))
    box(draw, 1260, 295, 320, 125, "ConsoleUI", ["menus / story / battle input", "mainMenu / chooseBattleAction"],
        (220, 238, 220), (70, 130, 80))

    # Battle
    box(draw, 600, 505, 620, 140, "Battle", ["round loop / unit ownership / victory / waves",
                                              "run / processTurn / executeAction"],
        (252, 230, 210), (160, 95, 40))
    arrow(draw, 920, 225, 920, 505)
    for x in (240, 620, 1020, 1420):
        arrow(draw, x, 435, x, 505, color=(150, 150, 160), width=2)

    # Row 4
    box(draw, 100, 725, 300, 115, "TurnManager", ["action order", "buildOrder"], (229, 224, 245), (95, 80, 150))
    box(draw, 440, 725, 300, 115, "DamageCalculator", ["damage / element / defense", "compute / preview"],
        (229, 224, 245), (95, 80, 150))
    box(draw, 780, 725, 300, 115, "EnemyAI", ["enemy decisions", "decide / planSkill"], (229, 224, 245), (95, 80, 150))
    box(draw, 1120, 725, 300, 115, "SkillResolver", ["six element Skills", "use"], (229, 224, 245), (95, 80, 150))
    for x in (250, 590, 930, 1270):
        arrow(draw, x, 645, x, 725, color=(150, 150, 160), width=2)

    # Unit hierarchy
    box(draw, 80, 925, 360, 140, "Unit (abstract)", ["id / name / element / hp / dfs",
                                                       "normal_atk / common_tech", "fini_tech"],
        (216, 236, 248), (40, 110, 150))
    box(draw, 60, 1115, 270, 105, "Character", ["level / Ultimate charge / growth", "applyLevel / onEvent"],
        (255, 241, 210), (150, 110, 30))
    box(draw, 420, 1115, 270, 105, "Enemy", ["Skill plan / Boss", "planSkill / onSkillUsed"],
        (255, 241, 210), (150, 110, 30))
    box(draw, 40, 1270, 300, 100, "6 character subclasses",
        ["AdlerAsas / Chen / DawnSpring", "Winston / Sun / Algernon"],
        (255, 255, 255), (120, 120, 120), ts=17, bs=14)
    box(draw, 400, 1270, 300, 100, "Boss subclasses", ["Spring / Blossom"],
        (255, 255, 255), (120, 120, 120), ts=17, bs=14)
    arrow(draw, 260, 1065, 195, 1115)
    arrow(draw, 400, 1065, 555, 1115)
    arrow(draw, 195, 1220, 190, 1270)
    arrow(draw, 555, 1220, 550, 1270)

    # Status
    box(draw, 820, 925, 420, 120, "StatusEffect (abstract)", ["duration / source / hooks",
                                                               "onTurnStart / modifyIncoming / ..."],
        (238, 222, 238), (120, 60, 130))
    box(draw, 820, 1075, 420, 100, "7 statuses",
        ["Burn / Freeze / Ascension / Holy Light", "Disarm / Thought Crime / Art"],
        (255, 255, 255), (120, 120, 120), ts=17, bs=14)
    arrow(draw, 440, 985, 820, 985)
    arrow(draw, 1020, 1045, 1020, 1075)

    draw.text((980, 240), "owns", font=font(16), fill=(90, 90, 90))
    draw.text((930, 665), "uses", font=font(16), fill=(90, 90, 90))
    draw.text((460, 960), "owns", font=font(16), fill=(90, 90, 90))

    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    image.save(OUT)
    print("wrote", OUT, image.size)


if __name__ == "__main__":
    main()
