# -*- coding: utf-8 -*-
"""Generate diagram and screenshot assets for the 时钟拾遗 deliverable."""

import os
from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FONT_PATH = "C:/Windows/Fonts/simsun.ttc"
ASSETS = os.path.join(ROOT, "slides", "assets")
DESIGN = os.path.join(ROOT, "design")


def font(size, index=1):
    try:
        return ImageFont.truetype(FONT_PATH, size, index=index)
    except Exception:
        return ImageFont.truetype(FONT_PATH, size, index=0)


def clean_text(text):
    return text.replace("\r", "").replace("\f", "")


def render_text_png(text, path, size=20, padding=24, bg=(18, 18, 20), fg=(232, 232, 232)):
    text = clean_text(text).rstrip("\n")
    lines = text.split("\n")
    f = font(size)
    line_height = int(size * 1.45)
    width = int(max(f.getlength(line) for line in lines) + padding * 2)
    height = int(len(lines) * line_height + padding * 2)
    image = Image.new("RGB", (width, height), bg)
    draw = ImageDraw.Draw(image)
    for i, line in enumerate(lines):
        draw.text((padding, padding + i * line_height), line, font=f, fill=fg)
    image.save(path)
    print("wrote", path, image.size)


def extract_battle(text):
    text = clean_text(text)
    idx = text.rfind("《时钟拾遗》")
    if idx < 0:
        return text
    block = text[idx:]
    cut = block.find("\n> 确定退出战斗")
    if cut >= 0:
        block = block[:cut]
    return block.rstrip()


def make_screenshots():
    battle_raw_path = os.path.join(ASSETS, "battle_raw.txt")
    if os.path.exists(battle_raw_path):
        with open(battle_raw_path, "r", encoding="utf-8-sig") as f:
            raw = f.read()
        render_text_png(extract_battle(raw), os.path.join(ASSETS, "battle_screen.png"), size=20)

    selftest_path = os.path.join(ROOT, "tests", "actual", "selftest.log")
    if os.path.exists(selftest_path):
        with open(selftest_path, "r", encoding="utf-8-sig") as f:
            raw = f.read()
        render_text_png(raw, os.path.join(ASSETS, "selftest.png"), size=18)


def draw_box(draw, x, y, w, h, title, lines, fill, outline, title_size=20, body_size=15):
    draw.rounded_rectangle([x, y, x + w, y + h], radius=12, fill=fill, outline=outline, width=3)
    draw.text((x + 14, y + 10), title, font=font(title_size), fill=(20, 20, 20))
    for i, line in enumerate(lines):
        draw.text((x + 14, y + 10 + title_size + 8 + i * (body_size + 5)), line,
                  font=font(body_size), fill=(45, 45, 45))


def arrow(draw, x1, y1, x2, y2, color=(70, 70, 70), width=3):
    draw.line([x1, y1, x2, y2], fill=color, width=width)
    import math
    angle = math.atan2(y2 - y1, x2 - x1)
    length = 12
    left = (x2 - length * math.cos(angle - 0.45), y2 - length * math.sin(angle - 0.45))
    right = (x2 - length * math.cos(angle + 0.45), y2 - length * math.sin(angle + 0.45))
    draw.polygon([(x2, y2), left, right], fill=color)


def make_class_diagram():
    width, height = 1840, 1420
    image = Image.new("RGB", (width, height), (247, 248, 250))
    draw = ImageDraw.Draw(image)

    draw.text((40, 20), "《时钟拾遗》类图（概览）", font=font(36), fill=(20, 30, 45))
    draw.text((40, 72), "详细数据成员、成员函数与协作关系见 design/class_diagram.md", font=font(18),
              fill=(80, 80, 90))
    draw.text((1320, 28), "图例：实线箭头 = 调用/依赖；菱形 = 拥有；空心三角 = 继承", font=font(17),
              fill=(80, 80, 90))

    # Top: Game
    draw_box(draw, 700, 110, 440, 110, "Game", ["顶层流程 / 状态机", "run / newGame / loadSlot / playLevel"],
             (207, 226, 243), (52, 101, 164))

    # Row 2
    draw_box(draw, 80, 290, 320, 140, "Roster", ["角色名册 / 等级 / 队伍", "join / growParticipants",
                                                   "createBattleTeam"],
             (220, 238, 220), (70, 130, 80))
    draw_box(draw, 460, 290, 320, 125, "LevelManager", ["关卡表 / 波次 / 解锁", "find / isUnlocked"],
             (220, 238, 220), (70, 130, 80))
    draw_box(draw, 860, 290, 320, 125, "SaveManager", ["文本存档 / 版本校验", "save / load / validate"],
             (220, 238, 220), (70, 130, 80))
    draw_box(draw, 1260, 290, 320, 125, "ConsoleUI", ["菜单 / 剧情 / 战斗输入", "mainMenu / chooseBattleAction"],
             (220, 238, 220), (70, 130, 80))

    # Battle
    draw_box(draw, 600, 500, 620, 140, "Battle", ["回合循环 / 单位所有权 / 胜负 / 波次",
                                                   "run / processTurn / executeAction"],
             (252, 230, 210), (160, 95, 40))
    arrow(draw, 920, 220, 920, 500)
    for x in (240, 620, 1020, 1420):
        arrow(draw, x, 430, x, 500, color=(150, 150, 160), width=2)

    # Row 4
    draw_box(draw, 100, 720, 300, 115, "TurnManager", ["行动顺序", "buildOrder"], (229, 224, 245), (95, 80, 150))
    draw_box(draw, 440, 720, 300, 115, "DamageCalculator", ["伤害公式 / 属性 / 减伤", "compute / preview"],
             (229, 224, 245), (95, 80, 150))
    draw_box(draw, 780, 720, 300, 115, "EnemyAI", ["敌方决策", "decide / planSkill"], (229, 224, 245), (95, 80, 150))
    draw_box(draw, 1120, 720, 300, 115, "SkillResolver", ["六元素战技效果", "use"], (229, 224, 245), (95, 80, 150))
    for x in (250, 590, 930, 1270):
        arrow(draw, x, 640, x, 720, color=(150, 150, 160), width=2)

    # Unit hierarchy
    draw_box(draw, 80, 920, 360, 140, "Unit (abstract)", ["id / name / element / hp / dfs",
                                                          "normal_atk / common_tech", "fini_tech"],
             (216, 236, 248), (40, 110, 150))
    draw_box(draw, 60, 1110, 270, 105, "Character", ["等级 / 大招充能 / 成长", "applyLevel / onEvent"],
             (255, 241, 210), (150, 110, 30))
    draw_box(draw, 420, 1110, 270, 105, "Enemy", ["技能计划 / Boss", "planSkill / onSkillUsed"],
             (255, 241, 210), (150, 110, 30))
    draw_box(draw, 40, 1270, 300, 100, "6 个角色子类", ["AdlerAsas / Chen / DawnSpring", "Winston / Sun / Algernon"],
             (255, 255, 255), (120, 120, 120), title_size=17, body_size=14)
    draw_box(draw, 400, 1270, 300, 100, "Boss 子类", ["Spring / Blossom"], (255, 255, 255), (120, 120, 120),
             title_size=17, body_size=14)
    arrow(draw, 260, 1060, 195, 1110, color=(80, 80, 80))
    arrow(draw, 400, 1060, 555, 1110, color=(80, 80, 80))
    arrow(draw, 195, 1215, 190, 1270, color=(80, 80, 80))
    arrow(draw, 555, 1215, 550, 1270, color=(80, 80, 80))

    # Status
    draw_box(draw, 820, 920, 420, 120, "StatusEffect (abstract)", ["回合数 / 来源 / 钩子",
                                                                    "onTurnStart / modifyIncoming / ..."],
             (238, 222, 238), (120, 60, 130))
    draw_box(draw, 820, 1070, 420, 100, "7 种状态", ["燃烧 / 冻结 / 升腾 / 圣光", "缴械 / 思想罪 / 艺术"],
             (255, 255, 255), (120, 120, 120), title_size=17, body_size=14)
    arrow(draw, 440, 980, 820, 980, color=(80, 80, 80))
    arrow(draw, 1020, 1040, 1020, 1070, color=(80, 80, 80))

    # ownership labels
    draw.text((980, 235), "拥有", font=font(16), fill=(90, 90, 90))
    draw.text((930, 660), "使用", font=font(16), fill=(90, 90, 90))
    draw.text((460, 955), "拥有", font=font(16), fill=(90, 90, 90))

    image.save(os.path.join(DESIGN, "class_diagram.png"))
    print("wrote", os.path.join(DESIGN, "class_diagram.png"))


if __name__ == "__main__":
    os.makedirs(ASSETS, exist_ok=True)
    os.makedirs(DESIGN, exist_ok=True)
    make_class_diagram()
    make_screenshots()
