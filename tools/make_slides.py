# -*- coding: utf-8 -*-
"""Generate the 10-15 minute presentation for 时钟拾遗."""

import os
from pptx import Presentation
from pptx.util import Inches, Pt
from pptx.dml.color import RGBColor
from pptx.enum.text import PP_ALIGN, MSO_ANCHOR
from pptx.oxml.ns import qn
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ASSETS = os.path.join(ROOT, "slides", "assets")
OUT = os.path.join(ROOT, "slides", "final_presentation.pptx")

NAVY = RGBColor(18, 38, 66)
TEAL = RGBColor(0, 140, 150)
ORANGE = RGBColor(225, 120, 55)
GRAY = RGBColor(90, 100, 110)
LIGHT = RGBColor(245, 247, 250)
WHITE = RGBColor(255, 255, 255)
DARK = RGBColor(35, 40, 48)
FONT = "Microsoft YaHei"


def set_run(run, size, bold=False, color=DARK, font=FONT):
    run.font.size = Pt(size)
    run.font.bold = bold
    run.font.color.rgb = color
    run.font.name = font
    rPr = run._r.get_or_add_rPr()
    ea = rPr.find(qn("a:ea"))
    if ea is None:
        ea = rPr.makeelement(qn("a:ea"), {})
        rPr.append(ea)
    ea.set("typeface", font)


def add_text(slide, text, left, top, width, height, size=20, bold=False,
             color=DARK, align=PP_ALIGN.LEFT, anchor=MSO_ANCHOR.TOP):
    box = slide.shapes.add_textbox(Inches(left), Inches(top), Inches(width), Inches(height))
    tf = box.text_frame
    tf.word_wrap = True
    tf.vertical_anchor = anchor
    p = tf.paragraphs[0]
    p.alignment = align
    run = p.add_run()
    run.text = text
    set_run(run, size, bold, color)
    return box


def add_bullets(slide, items, left, top, width, height, size=19, color=DARK):
    box = slide.shapes.add_textbox(Inches(left), Inches(top), Inches(width), Inches(height))
    tf = box.text_frame
    tf.word_wrap = True
    first = True
    for item in items:
        if isinstance(item, tuple):
            text, level = item
        else:
            text, level = item, 0
        p = tf.paragraphs[0] if first else tf.add_paragraph()
        first = False
        p.level = level
        p.space_after = Pt(7)
        run = p.add_run()
        run.text = ("• " if level == 0 else "– ") + text
        set_run(run, size - level * 2, False, color)
    return box


def add_footer(slide, page):
    add_text(slide, "《时钟拾遗》 | C++ 期末项目", 0.55, 7.05, 7.0, 0.3, 10, False, GRAY)
    add_text(slide, str(page), 12.35, 7.05, 0.5, 0.3, 10, False, GRAY, PP_ALIGN.RIGHT)


def new_slide(prs, title, page):
    slide = prs.slides.add_slide(prs.slide_layouts[6])
    slide.background.fill.solid()
    slide.background.fill.fore_color.rgb = WHITE
    bar = slide.shapes.add_shape(1, Inches(0), Inches(0), Inches(13.333), Inches(0.12))
    bar.fill.solid()
    bar.fill.fore_color.rgb = TEAL
    bar.line.fill.background()
    add_text(slide, title, 0.55, 0.35, 12.2, 0.7, 30, True, NAVY)
    line = slide.shapes.add_shape(1, Inches(0.55), Inches(1.08), Inches(2.2), Inches(0.06))
    line.fill.solid()
    line.fill.fore_color.rgb = ORANGE
    line.line.fill.background()
    add_footer(slide, page)
    return slide


def add_notes(slide, text):
    slide.notes_slide.notes_text_frame.text = text


def add_image_fit(slide, path, left, top, max_w, max_h, border=True):
    with Image.open(path) as im:
        w, h = im.size
    scale = min(max_w / w, max_h / h)
    draw_w, draw_h = w * scale, h * scale
    x = left + (max_w - draw_w) / 2
    y = top + (max_h - draw_h) / 2
    pic = slide.shapes.add_picture(path, Inches(x), Inches(y), Inches(draw_w), Inches(draw_h))
    if border:
        pic.line.color.rgb = RGBColor(210, 216, 222)
        pic.line.width = Pt(0.75)
    return pic


def add_table(slide, headers, rows, left, top, width, height, font_size=13, col_widths=None):
    shape = slide.shapes.add_table(len(rows) + 1, len(headers), Inches(left), Inches(top),
                                   Inches(width), Inches(height))
    table = shape.table
    table.first_row = True
    table.horz_banding = True
    if col_widths:
        for i, cw in enumerate(col_widths):
            table.columns[i].width = Inches(cw)
    for j, header in enumerate(headers):
        cell = table.cell(0, j)
        cell.text = header
        cell.fill.solid()
        cell.fill.fore_color.rgb = NAVY
        cell.vertical_anchor = MSO_ANCHOR.MIDDLE
        for p in cell.text_frame.paragraphs:
            p.alignment = PP_ALIGN.CENTER
            for r in p.runs:
                set_run(r, font_size, True, WHITE)
    for i, row in enumerate(rows):
        for j, value in enumerate(row):
            cell = table.cell(i + 1, j)
            cell.text = str(value)
            cell.fill.solid()
            cell.fill.fore_color.rgb = LIGHT if i % 2 == 0 else WHITE
            cell.vertical_anchor = MSO_ANCHOR.MIDDLE
            for p in cell.text_frame.paragraphs:
                p.alignment = PP_ALIGN.LEFT if j == 1 else PP_ALIGN.CENTER
                for r in p.runs:
                    set_run(r, font_size, False, DARK)
    return table


def build():
    prs = Presentation()
    prs.slide_width = Inches(13.333)
    prs.slide_height = Inches(7.5)

    # 1. Title
    slide = prs.slides.add_slide(prs.slide_layouts[6])
    slide.background.fill.solid()
    slide.background.fill.fore_color.rgb = NAVY
    accent = slide.shapes.add_shape(1, Inches(0.9), Inches(1.55), Inches(0.12), Inches(3.9))
    accent.fill.solid()
    accent.fill.fore_color.rgb = ORANGE
    accent.line.fill.background()
    add_text(slide, "《时钟拾遗》", 1.25, 1.25, 10.5, 1.2, 48, True, WHITE)
    add_text(slide, "C++11 命令行回合制战斗游戏", 1.28, 2.65, 10.0, 0.7, 24, False, RGBColor(190, 220, 230))
    add_text(slide, "期末项目 · 单人项目 · 2026-12-13", 1.28, 3.35, 9.0, 0.5, 16, False, RGBColor(170, 185, 205))
    add_text(slide, "姓名：________________    学号：________________", 1.28, 4.15, 9.0, 0.5, 15, False, RGBColor(170, 185, 205))
    add_text(slide, "10–15 分钟演示", 1.28, 6.35, 5.0, 0.4, 13, False, RGBColor(130, 150, 175))
    add_notes(slide, "开场：介绍项目名与目标。演示顺序：目标与清单 → 游戏概览 → 完整流程 → 战斗页 → 规则/元素 → 架构 → 存档 → 测试 → 平衡 → AI 使用 → 总结。")

    # 2. 项目目标
    slide = new_slide(prs, "项目目标：把设定集做成可交付的游戏", 2)
    add_bullets(slide, [
        "6 名角色、7 种敌人、11 个关卡（2-3 双波次）、6 元素、7 种状态、3 槽存档",
        "Windows 命令行三栏 UI；纯 C++11，离线可编译；不依赖第三方 C++ 库",
        "完整 4–6 步操作流：新游戏/读档 → 关卡/编队 → 战斗 → 图鉴/伤害预估 → 保存/重载",
        "教师清单全部交付：源码、README、类图/职责表、测试报告、AI 记录、个人材料、幻灯片",
        "重点：OOP 设计、可复现测试、可运行演示，而不是只写“能跑”的代码",
    ], 0.8, 1.55, 11.8, 4.9, 20)
    add_notes(slide, "强调项目是“按教师清单交付”，不是单纯写游戏；每个要求都有对应文件。")

    # 3. 清单映射
    slide = new_slide(prs, "教师清单 → 实现与证据", 3)
    add_table(slide, ["清单要求", "实现", "证据"], [
        ["4–6 步操作流", "新游戏/读档 → 关卡/编队 → 战斗 → 图鉴/伤害预估 → 保存/重载", "README、现场演示"],
        ["≥2 个协作类", "Unit / Character / Enemy / Battle / Roster / SaveManager", "design/class_diagram.md"],
        ["封装/继承/多态/组合", "抽象 Unit、角色/敌人继承、虚函数、unique_ptr 所有权", "类图 + 代码"],
        ["≥5 个测试用例", "18 个流程/边界/异常用例 + 63 项自测", "tests/test_results.md"],
        ["README/类图/测试/AI 记录", "全部提供，可一键复现", "提交物索引"],
        ["10–15 分钟幻灯片", "本 PPT + 现场演示脚本", "slides/final_presentation.pptx"],
    ], 0.65, 1.55, 12.0, 4.9, 13, [2.6, 5.7, 3.7])
    add_notes(slide, "逐项对应教师清单；测试与文档不是补出来的，而是开发过程中同步维护。")

    # 4. 游戏概览
    slide = new_slide(prs, "游戏概览：角色、敌人与关卡", 4)
    add_table(slide, ["角色", "属性", "大招", "充能"], [
        ["阿德勒·阿萨斯", "暗", "空间湮灭（全体伤害）", "行动 3 次"],
        ["陈威", "风", "涡轮（我方升腾）", "战技 1 次"],
        ["王黎", "光", "灵魂升华（我方圣光）", "战技 2 次"],
        ["邱翼", "冰", "封冻（敌方缴械）", "被攻击 3 次"],
        ["柳日成", "电", "精神定罪（思想罪）", "击杀 1 名"],
        ["徐缥", "火", "艺术鼓舞（全体增攻）", "连续 3 回合普攻"],
    ], 0.55, 1.5, 7.1, 4.9, 12, [1.8, 0.6, 2.6, 2.1])
    add_bullets(slide, [
        "敌人：草原野兽 / 发狂的市民 / 戏班打手 / 丹右卫兵 / 贵族士兵",
        "Boss：不死泉阴影（替死，每场 1 次）",
        "Boss：布劳苏尔（蜕变召唤 3 个贵族士兵，场上最多 5 个）",
        "关卡：1-1 ~ 1-4、2-1 ~ 2-3、3-1 ~ 3-4；2-3 双波次",
        "角色加入：1-4 王黎、2-1 邱翼、2-3 柳日成、3-2 徐缥",
    ], 7.9, 1.65, 5.0, 4.6, 14)
    add_notes(slide, "角色表可以快速带过；重点讲 3 个充能类型：行动/战技/受击/击杀/连续普攻。")

    # 5. 完整流程
    slide = new_slide(prs, "完整流程：从主页到自动存档", 5)
    flow = [
        "主页 → 新游戏 / 读取存档",
        "关卡页 → 选择关卡 / 编队 / 图鉴 / 保存",
        "剧情页（战前，按 Enter 翻页）→ 进入战斗",
        "战斗页：三栏 UI + 行动菜单 + 目标选择 + 伤害预估",
        "胜利 → 战后剧情 → 角色成长 → 自动存档 → 关卡页",
        "失败 → 提示 → 返回关卡页（不写进度）",
        "退出战斗 → 二次确认 → 返回关卡页",
    ]
    add_bullets(slide, flow, 0.9, 1.6, 7.2, 4.8, 19)
    add_table(slide, ["状态", "行为"], [
        ["2-3 第一波清空", "进入第二波；保留 HP/充能，清状态，重置冷却"],
        ["失败", "不写通关进度；可重试或练级"],
        ["重复通关", "仍获得成长；等级上限 30"],
    ], 8.2, 1.75, 4.7, 3.6, 12, [1.7, 3.0])
    add_notes(slide, "现场演示时先走新游戏 1-1，再读档 3 展示 3-4；说明失败/退出不会写进度。")

    # 6. 战斗页
    slide = new_slide(prs, "战斗页：左预览 / 中战场 / 右日志", 6)
    add_image_fit(slide, os.path.join(ASSETS, "battle_screen.png"), 0.45, 1.35, 12.45, 4.15)
    add_text(slide, "左：当前/下回合行动顺序", 0.6, 5.7, 3.5, 0.4, 13, True, TEAL)
    add_text(slide, "中：敌方行 / 我方行 / 行动按钮与目标", 4.1, 5.7, 5.0, 0.4, 13, True, TEAL)
    add_text(slide, "右：战斗信息日志", 9.3, 5.7, 3.3, 0.4, 13, True, TEAL)
    add_text(slide, "中文双宽对齐：displayWidth 忽略 ANSI；宽度不足时三栏自适应；--no-color 兜底。",
             0.6, 6.25, 12.0, 0.5, 12, False, GRAY)
    add_notes(slide, "这是核心页面。指出左/中/右三栏，以及行动按钮在不可用时仍保留占位。")

    # 7. 回合与行动顺序
    slide = new_slide(prs, "回合与行动顺序", 7)
    add_bullets(slide, [
        "行动顺序：风 > 电 > 冰 > 火 > 光 > 暗；同属性我方先；同侧按编号",
        "“升腾”覆盖为下回合第一个行动；冻结/思想罪跳过或替换行动",
        "战技冷却：释放回合 T，T+1/T+2 不可用，T+3 可用；按全体回合计，冻结也算一回合过去",
        "大招：满足充能后可攒着不放；Boss 充能后最近一次行动释放，优先于战技",
        "敌方战技：刷新瞬间随机选择“当前及之后 2 回合”中的一回合释放",
        "2-3 波次：第一波清空后进入第二波；保留 HP/充能，清状态，重置冷却",
    ], 0.85, 1.55, 11.8, 4.9, 19)
    add_notes(slide, "这里回答课堂最常问的规则：冷却、冻结、升腾、Boss 优先级、波次。")

    # 8. 元素与伤害
    slide = new_slide(prs, "元素与伤害：一套公式，六种战技", 8)
    add_text(slide, "最终伤害 = floor( atk × 技能倍率 × 属性倍率 × (1 - dfs) )", 0.75, 1.45, 11.9, 0.5,
             20, True, NAVY)
    add_table(slide, ["元素", "战技效果", "克制"], [
        ["风", "总出伤平均分给所有存活敌人", "全部 1.0"],
        ["火", "单体 + 燃烧（每回合 5% 最大生命，2 回合）", "克电 1.25 / 被冰克 0.8"],
        ["冰", "单体 + 相邻 50% 溅射 + 冻结", "克火 1.25 / 被电克 0.8"],
        ["电", "单体 1.0 + 随机 3 次 0.3（可重复）", "克冰 1.25 / 被火克 0.8"],
        ["暗", "单体 + 相邻 60% 溅射", "对光 1.6 / 其余 1.25"],
        ["光", "单体 + 治疗两名血量百分比最低队友", "对暗 2.0 / 其余 0.8"],
    ], 0.6, 2.05, 12.1, 4.2, 12, [0.8, 6.3, 5.0])
    add_text(slide, "取整：floor；非零伤害至少 1；缴械/圣光为 0；增伤先乘 atk。",
             0.7, 6.5, 12.0, 0.4, 12, False, GRAY)
    add_notes(slide, "强调风均摊、冰/暗溅射先记录相邻再打主目标、电随机可重复；这是实现里最容易错的点。")

    # 9. 状态与 Boss
    slide = new_slide(prs, "状态与 Boss 机制", 9)
    add_table(slide, ["状态", "效果", "持续/消耗"], [
        ["燃烧", "行动前受到 5% 最大生命伤害", "2 回合，可刷新"],
        ["冻结", "跳过下一次行动", "消耗一次行动"],
        ["升腾", "下回合第一个行动", "消耗一次行动"],
        ["圣光", "3 个自己的回合内免疫一次伤害，受击即清除", "一次伤害 / 3 回合"],
        ["缴械", "下回合造成 0 伤害", "消耗一次行动"],
        ["思想罪", "行动时改为攻击相邻友军", "消耗一次行动"],
        ["艺术", "全体我方攻击 +30%", "当前 + 下回合"],
    ], 0.55, 1.5, 7.3, 4.6, 12, [1.4, 4.3, 1.6])
    add_bullets(slide, [
        "不死泉阴影：受到致命伤害时自动“替死”，恢复 30% 最大生命，每场 1 次，不消耗行动",
        "布劳苏尔：HP < 60% 且释放过 2 次战技后，下一次行动“蜕变”",
        "蜕变：召唤 3 个贵族士兵（场上最多 5 个）+ 全体高额伤害",
        "实现：Spring 重写 onLethal；Blossom 重写 canUseUltimate / fini_tech / onSkillUsed",
    ], 8.15, 1.65, 4.75, 4.6, 13)
    add_notes(slide, "Boss 机制是演示亮点：Spring 的自动复活、Blossom 的召唤上限。")

    # 10. OOP 架构
    slide = new_slide(prs, "OOP 架构：单位、战斗、流程分层", 10)
    add_image_fit(slide, os.path.join(ROOT, "design", "class_diagram.png"), 0.35, 1.3, 8.0, 5.4, False)
    add_bullets(slide, [
        "封装：数值/状态/冷却私有；Roster 管生命周期；SaveManager 管格式",
        "继承：Unit → Character → 6 角色；Unit → Enemy → Spring/Blossom",
        "多态：normal_atk / common_tech / fini_tech；状态钩子；onLethal",
        "组合：Battle 拥有单位；Unit 拥有状态；Roster 拥有角色",
        "所有权：unique_ptr + 虚析构 + 删除拷贝；战斗克隆，死亡不销毁名册",
        "C++11：enum class / override / STL / function / lambda / mt19937",
    ], 8.55, 1.55, 4.45, 5.1, 12)
    add_notes(slide, "对照类图讲三层：Game/Roster 流程层、Battle 战斗层、Unit/Status 模型层。")

    # 11. 存档与成长
    slide = new_slide(prs, "存档与成长：可校验、可复现、可练级", 11)
    add_bullets(slide, [
        "3 个文本存档槽：sample_data/save_slot1~3.txt",
        "字段：version / cleared / team / level.<角色> / story_seen",
        "读档校验：版本、角色 id、等级 1–30、队伍 1–3 人、关卡 id；坏档不改变内存状态",
        "写入：先写 .tmp，再 remove + rename；避免半截存档",
        "成长：每次通关 3 名参战角色 +1 级；atk +8%、maxHP +10%、dfs +0.005（上限 0.8）",
        "等级上限 30；可重复挑战已通关关卡练级；3-4 需要约 Lv.16 或换队",
    ], 0.85, 1.55, 11.9, 4.9, 18)
    add_notes(slide, "现场可打开 sample_data/save_slot3.txt 展示格式；说明坏档测试。")

    # 12. 测试结果
    slide = new_slide(prs, "测试结果：63 项自测 + 18 个用例", 12)
    add_table(slide, ["测试类型", "覆盖", "结果"], [
        ["初始化", "新游戏、名册、等级、1-1 解锁", "PASS"],
        ["拒绝操作", "未解锁关卡、未充能大招、空/重复编队", "PASS"],
        ["存档-重启-读档", "三槽、字段一致、坏档拒绝", "PASS"],
        ["边界", "伤害恰好致死、HP=0、冷却 T+3、充能 3、召唤上限 5", "PASS"],
        ["非法输入", "非数字菜单、目标 0/99、损坏存档", "PASS"],
        ["属性/状态/Boss", "6×6 矩阵、7 状态、Spring 替死、Blossom 大招", "PASS"],
        ["波次/成长/随机", "2-3 双波次、升腾时序、30 级上限、同 seed 复现", "PASS"],
    ], 0.55, 1.5, 8.2, 4.8, 12, [2.1, 5.0, 1.1])
    add_text(slide, "63 / 63", 9.35, 1.65, 3.3, 0.8, 40, True, TEAL, PP_ALIGN.CENTER)
    add_text(slide, "内置自测通过", 9.35, 2.45, 3.3, 0.4, 14, False, GRAY, PP_ALIGN.CENTER)
    add_text(slide, "ALL TESTS PASS", 9.15, 3.05, 3.7, 0.6, 22, True, ORANGE, PP_ALIGN.CENTER)
    add_text(slide, "18 个流程/边界/异常用例", 9.15, 3.65, 3.7, 0.4, 13, False, GRAY, PP_ALIGN.CENTER)
    add_text(slide, "复现：--selftest / tests\\run_tests.ps1", 8.95, 5.0, 4.0, 0.5, 12, False, GRAY, PP_ALIGN.CENTER)
    add_notes(slide, "展示 tests/test_results.md 的表格；说明同 seed 哈希一致。")

    # 13. 数值平衡
    slide = new_slide(prs, "数值平衡：标准难度与练级曲线", 13)
    add_table(slide, ["关卡", "自动战斗回合", "说明"], [
        ["1-1", "3", "教学关；2 人队伍"],
        ["1-4", "16", "Spring 替死；需要稳定输出"],
        ["2-3", "17", "双波次；建议先练级/换队"],
        ["3-2", "10", "卫兵小队；元素克制明显"],
        ["3-4", "15–20", "最终 Boss；Lv.16 约 80% 自动胜率"],
    ], 0.6, 1.55, 7.1, 4.2, 13, [1.4, 2.4, 3.3])
    add_bullets(slide, [
        "自动进度模拟：10/11 关胜利；3-4 需要约 Lv.16 或重复挑战练级",
        "可重复成长 + 等级上限 30：既允许练级，又避免数值无限膨胀",
        "所有数值集中在 Balance.hpp 与 LevelManager 的关卡倍率",
        "测试命令：--progress / --sim / --battle --all --team --level",
    ], 8.0, 1.7, 4.9, 4.6, 14)
    add_notes(slide, "诚实说明 3-4 的难度尖峰与练级设计；这不是“卡关”，而是可选的成长路径。")

    # 14. AI 使用与验证
    slide = new_slide(prs, "AI 使用与验证：可解释、可复现", 14)
    add_bullets(slide, [
        "工具：DeepSeek V4 Flash（DSH 会话）；本地 g++ / PowerShell / Python 负责编译与验证",
        "AI 参与：代码初稿、测试脚本、文档与幻灯片初稿",
        "学生提供：设定集、规则裁定、交付范围、验收与演示",
        "验证：-std=c++11 -Wall -Wextra 编译；63 项自测；4 场自动战斗；6 组交互流程；同 seed 复现",
        "记录：ai_source_log.md 逐文件列出参与内容与验证步骤",
        "声明：AI 生成代码均经编译/测试/人工检查；学生能解释关键类与函数",
    ], 0.85, 1.55, 11.9, 4.9, 18)
    add_notes(slide, "按课程要求如实说明 AI 参与；强调不是“复制粘贴”，而是经过验证的工程产物。")

    # 15. 总结与 Q&A
    slide = new_slide(prs, "总结与 Q&A", 15)
    add_bullets(slide, [
        "完成：6 角色 / 7 敌人 / 11 关 / 6 元素 / 7 状态 / 3 槽存档 / 三栏 UI",
        "OOP：封装、继承、多态、组合、所有权、异常安全",
        "测试：63 项自测 + 18 个用例；固定 seed 可复现",
        "文档：README、类图/职责表、测试报告、AI 记录、个人材料、幻灯片",
        "下一步（如有时间）：更多剧情、音效、图形化 UI、更多关卡与角色",
    ], 0.85, 1.4, 7.4, 5.0, 18)
    add_text(slide, "谢谢！", 8.7, 2.1, 3.9, 0.9, 40, True, TEAL, PP_ALIGN.CENTER)
    add_text(slide, "欢迎提问", 8.7, 3.05, 3.9, 0.6, 20, False, GRAY, PP_ALIGN.CENTER)
    add_text(slide, "现场演示：新游戏 1-1 → 读档 3 → 3-4 Boss", 7.0, 4.3, 5.9, 0.6, 14, False, GRAY, PP_ALIGN.CENTER)
    add_notes(slide, "预留 3-5 分钟提问；如时间不足，直接演示 1-1 与读档 3。")

    prs.save(OUT)
    print("wrote", OUT)


if __name__ == "__main__":
    build()
