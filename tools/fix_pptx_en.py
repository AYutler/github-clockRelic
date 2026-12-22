from pptx import Presentation
from pptx.util import Pt
from pptx.enum.shapes import MSO_SHAPE_TYPE
import os

ROOT = r"D:\materials\C++\final project"
PPTX = os.path.join(ROOT, "slides", "final_presentation_en.pptx")


def set_title_size(slide, text, size):
    for shape in slide.shapes:
        if shape.has_text_frame:
            for p in shape.text_frame.paragraphs:
                if p.text == text:
                    for r in p.runs:
                        r.font.size = Pt(size)


def set_table_columns(table, widths):
    for i, w in enumerate(widths):
        table.columns[i].width = w


def set_table_font(table, size):
    for row in table.rows:
        for cell in row.cells:
            for p in cell.text_frame.paragraphs:
                for r in p.runs:
                    r.font.size = Pt(size)


def replace_picture(slide, image_path):
    old = None
    for shape in slide.shapes:
        if shape.shape_type == MSO_SHAPE_TYPE.PICTURE:
            old = shape
            break
    if old is None:
        raise RuntimeError("no picture found")
    left, top, width, height = old.left, old.top, old.width, old.height
    old._element.getparent().remove(old._element)
    slide.shapes.add_picture(image_path, left, top, width=width, height=height)


def main():
    prs = Presentation(PPTX)

    # Slide 2 title: reduce to fit one line
    set_title_size(prs.slides[1], "Project Goal: From the Setting Collection to a C++ Turn-Based Game", 24)

    # Slide 4 table: widen Element column, shrink font
    for shape in prs.slides[3].shapes:
        if shape.has_table:
            set_table_columns(shape.table, [1554480, 822960, 2286000, 1828800])
            set_table_font(shape.table, 11)

    # Slide 8 table: widen Element column
    for shape in prs.slides[7].shapes:
        if shape.has_table:
            set_table_columns(shape.table, [914400, 5577840, 4572000])
            set_table_font(shape.table, 12)

    # Slide 10: English class diagram
    replace_picture(prs.slides[9], os.path.join(ROOT, "design", "class_diagram_en.png"))

    # Slide 11 title: reduce to avoid image overlap
    set_title_size(prs.slides[10], "Save and Growth: Validated, Reproducible, Farmable", 18)

    # Slide 14/15: English images
    replace_picture(prs.slides[13], os.path.join(ROOT, "slides", "assets", "challenges_en.png"))
    replace_picture(prs.slides[14], os.path.join(ROOT, "slides", "assets", "lessons_en.png"))

    prs.save(PPTX)
    print("saved", PPTX)


if __name__ == "__main__":
    main()

