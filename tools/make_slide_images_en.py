from PIL import Image, ImageDraw, ImageFont
import os

ROOT = r"D:\materials\C++\final project"
ASSETS = os.path.join(ROOT, "slides", "assets")
FONT = "C:/Windows/Fonts/arial.ttf"
BOLD = "C:/Windows/Fonts/arialbd.ttf"
BG = (30, 30, 30)
FG = (238, 238, 238)
DIM = (190, 190, 190)
LINE = (90, 90, 90)


def f(size, bold=False):
    try:
        return ImageFont.truetype(BOLD if bold else FONT, size)
    except Exception:
        return ImageFont.truetype("C:/Windows/Fonts/msyh.ttc", size, index=0)


def wrap(draw, text, font, max_width):
    words = text.split()
    lines, current = [], ""
    for word in words:
        trial = (current + " " + word).strip()
        if draw.textlength(trial, font=font) <= max_width:
            current = trial
        else:
            if current:
                lines.append(current)
            current = word
    if current:
        lines.append(current)
    return lines


def make_challenges():
    width, height = 1467, 756
    image = Image.new("RGB", (width, height), BG)
    draw = ImageDraw.Draw(image)
    draw.text((40, 28), "7. Challenges and Solutions", font=f(34, True), fill=FG)

    rows = [
        ("Windows console CJK/box-drawing width misalignment",
         "UTF-8 display-width function ignoring ANSI; switch code page; three panels adapt."),
        ("Ice/Dark splash lost when the main target dies",
         "Snapshot adjacent units before main damage; splash still resolves if the target dies."),
        ("Cooldown/Freeze interaction",
         "Absolute round numbers; Freeze still advances cooldown; tests cover T+1/T+2/T+3."),
        ("2-3 double wave and status cleanup",
         "Keep HP/charge; clear temporary statuses; reset Skill cooldowns."),
        ("Corrupt save must not damage memory",
         "Parse into a temporary object and validate; assign after success; temp file + replacement."),
        ("Late-game numerical inflation / difficulty spike",
         "Stage multipliers + repeatable growth + level cap 30; tune with auto-simulation."),
        ("Randomness makes tests flaky",
         "All randomness through Rng; fixed seed; same-seed log hash matches."),
    ]

    x0, y0 = 40, 92
    c1, c2 = 420, 980
    header_h = 42
    row_h = 78
    draw.rectangle([x0, y0, x0 + c1 + c2, y0 + header_h], fill=(50, 50, 50))
    draw.text((x0 + 12, y0 + 10), "Challenge", font=f(20, True), fill=FG)
    draw.text((x0 + c1 + 12, y0 + 10), "Solution", font=f(20, True), fill=FG)

    y = y0 + header_h
    for i, (left, right) in enumerate(rows):
        if i % 2 == 0:
            draw.rectangle([x0, y, x0 + c1 + c2, y + row_h], fill=(38, 38, 38))
        draw.line([x0, y, x0 + c1 + c2, y], fill=LINE, width=1)
        draw.text((x0 + 12, y + 12), left, font=f(15), fill=FG, spacing=4)
        # wrap right
        lines = wrap(draw, right, f(15), c2 - 24)
        for j, line in enumerate(lines[:2]):
            draw.text((x0 + c1 + 12, y + 12 + j * 20), line, font=f(15), fill=DIM)
        y += row_h

    draw.line([x0, y, x0 + c1 + c2, y], fill=LINE, width=1)
    draw.line([x0, y0, x0, y], fill=LINE, width=1)
    draw.line([x0 + c1, y0, x0 + c1, y], fill=LINE, width=1)
    draw.line([x0 + c1 + c2, y0, x0 + c1 + c2, y], fill=LINE, width=1)
    image.save(os.path.join(ASSETS, "challenges_en.png"))
    print("wrote challenges_en.png")


def make_lessons():
    width, height = 1467, 480
    image = Image.new("RGB", (width, height), BG)
    draw = ImageDraw.Draw(image)
    draw.text((40, 28), "8. What I Learned", font=f(34, True), fill=FG)

    bullets = [
        "How to break a setting collection into classes, interfaces, state machines, and data tables.",
        "C++11 unique_ptr, virtual destructors, deleted copies, and std::function callback decoupling.",
        "Turn-based battle timing: round start → statuses → action → damage → death → round end → waves.",
        "The code logic behind common game status effects.",
        "How to explain mechanics, boundary conditions, and rules clearly to an AI.",
    ]

    y = 105
    for bullet in bullets:
        lines = wrap(draw, bullet, f(24), width - 110)
        draw.text((52, y), "•", font=f(24, True), fill=FG)
        for j, line in enumerate(lines):
            draw.text((82, y + j * 34), line, font=f(24), fill=FG)
        y += max(1, len(lines)) * 34 + 16

    image.save(os.path.join(ASSETS, "lessons_en.png"))
    print("wrote lessons_en.png")


if __name__ == "__main__":
    make_challenges()
    make_lessons()
