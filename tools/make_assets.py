#!/usr/bin/env python3
"""Builds the Vircon32 textures of Checkers from the Playdate version's colour graphics, with the GP2X
version's board and pieces.

The Playdate version's screens are 320x240 (its 400 wide title and credits pictures are drawn 40 pixels
to the left). Vircon32's screen is 640x360: every picture is scaled 1.5 times (to 360 high) with a
smooth filter, so a 30 pixel square becomes 45, and the 480 pixel wide game screen gets an 80 pixel
wooden bar on either side, like the Puzzle Land port has.

Writes assets/graphics/textureN.png (at most 1024x1024 each, the most Vircon32 takes) and
src/images.h with every picture's texture, region and size.

usage: python tools/make_assets.py
"""
import os
from PIL import Image, ImageDraw, ImageEnhance

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "assets", ".original", "graphics")
# the GP2X version's board and pieces, which are blue and red (the Playdate version's colour ones grey)
GP2X = os.path.join(ROOT, "assets", ".original", "gp2x")
OUT = os.path.join(ROOT, "assets", "graphics")
HEADER = os.path.join(ROOT, "src", "images.h")
SCALE = 1.5
TEX = 1024


def scaled(name):
    path = os.path.join(GP2X, name + ".png")
    if not os.path.exists(path):
        path = os.path.join(SRC, name + ".png")
    im = Image.open(path).convert("RGBA")
    w, h = round(im.width * SCALE), round(im.height * SCALE)
    return im.resize((w, h), Image.LANCZOS)


def sidebar(title):
    """An 80x360 wooden bar out of the title screen's wood, darker, with a frame and the pieces on it"""
    wood = title.crop((0, 0, 80, 360)).convert("RGBA")
    wood = ImageEnhance.Brightness(wood).enhance(0.62)
    d = ImageDraw.Draw(wood)
    d.rectangle((0, 0, 79, 359), outline=(60, 30, 8, 255), width=3)
    d.rectangle((3, 3, 76, 356), outline=(190, 120, 50, 255), width=1)
    pieces = ["blue", "red", "blueking", "redking", "blue", "red"]
    for i, p in enumerate(pieces):
        im = scaled(p)
        # the piece without its square: only what is not the dark square's colour
        px = im.load()
        bg = px[1, 1]
        mask = Image.new("L", im.size, 0)
        mp = mask.load()
        cx, cy = im.width / 2, im.height / 2
        for y in range(im.height):
            for x in range(im.width):
                if (x - cx + 0.5) ** 2 + (y - cy + 0.5) ** 2 <= (im.width * 0.47) ** 2:
                    mp[x, y] = 255
        y = 18 + i * 56
        wood.paste(im, (40 - im.width // 2, y), mask)
    return wood


def main():
    images = []  # (name, image)
    names = ["titlescreen", "credits", "panel",
             "black", "white", "blue", "red", "blueking", "redking", "select", "select_move",
             "player", "cpu", "playerwins", "cpuwins", "draw", "confirmquit",
             "play1", "play2", "options1", "options2", "credits1", "credits2",
             "veryeasy1", "veryeasy2", "easy1", "easy2", "hard1", "hard2", "veryhard1", "veryhard2",
             "jumpenabled1", "jumpenabled2", "jumpdisabled1", "jumpdisabled2",
             "musicenabled1", "musicenabled2", "musicdisabled1", "musicdisabled2",
             "soundenabled1", "soundenabled2", "sounddisabled1", "sounddisabled2",
             "boardclassic1", "boardclassic2", "board3d1", "board3d2",
             "menuplay1", "menuplay2", "menuoptions1", "menuoptions2", "menurules1", "menurules2",
             "menucredits1", "menucredits2", "rulesbackground", "rulesmoving", "rulestaking", "ruleswinning",
             "rulesbuttons", "rulesleft", "rulesright",
             "variantenglish", "variantrussian", "variantbrazilian", "variantpool", "variantspanish", "variantczech",
             "rulesenglish1", "rulesenglish2", "rulesrussian1", "rulesrussian2", "rulesbrazilian1", "rulesbrazilian2",
             "rulespool1", "rulespool2", "rulesspanish1", "rulesspanish2", "rulesczech1", "rulesczech2",
             "variantthai", "rulesthai1", "rulesthai2", "variantgerman", "rulesgerman1", "rulesgerman2",
             "giveawayon1", "giveawayon2", "giveawayoff1", "giveawayoff2"]
    for n in names:
        images.append((n, scaled(n)))
    title = dict(images)["titlescreen"]
    left = sidebar(title)
    images.append(("sidebarleft", left))
    images.append(("sidebarright", left.transpose(Image.FLIP_LEFT_RIGHT)))

    # Carra's (Vircon32's) perspective board and tokens, for the 3D board: drawn as they are, not
    # scaled. The tokens come in 8 sizes, one for every row of the board from the back to the front,
    # red ones on the top row of the picture and cream ones below
    carra = os.path.join(ROOT, "assets", ".original", "carra")
    images.append(("board3d", Image.open(os.path.join(carra, "checkers board.png")).convert("RGBA")))
    tokens = Image.open(os.path.join(carra, "checkers tokens.png")).convert("RGBA")
    alpha = tokens.split()[3]
    cols = [x for x in range(tokens.width) if any(alpha.getpixel((x, y)) for y in range(tokens.height))]
    runs = []
    start = prev = cols[0]
    for c in cols[1:]:
        if c != prev + 1:
            runs.append((start, prev))
            start = c
        prev = c
    runs.append((start, prev))
    for colour, (top, bottom) in (("red", (0, 40)), ("cream", (40, 80))):
        for i, (x0, x1) in enumerate(runs):
            t = tokens.crop((x0, top, x1 + 1, bottom))
            images.append(("token%s%d" % (colour, i), t.crop(t.getbbox())))

    # shelf packing, tallest first, a pixel of space around each picture
    order = sorted(range(len(images)), key=lambda i: (-images[i][1].height, -images[i][1].width))
    textures = []
    placed = {}
    for i in order:
        name, im = images[i]
        w, h = im.width + 1, im.height + 1
        done = False
        for t, tex in enumerate(textures):
            for shelf in tex["shelves"]:
                if h <= shelf["h"] and shelf["x"] + w <= TEX:
                    placed[name] = (t, shelf["x"], shelf["y"])
                    shelf["x"] += w
                    done = True
                    break
            if done:
                break
            if tex["y"] + h <= TEX:
                tex["shelves"].append({"y": tex["y"], "h": h, "x": w})
                placed[name] = (t, 0, tex["y"])
                tex["y"] += h
                done = True
                break
        if not done:
            textures.append({"shelves": [{"y": 0, "h": h, "x": w}], "y": h})
            placed[name] = (len(textures) - 1, 0, 0)

    os.makedirs(OUT, exist_ok=True)
    sheets = []
    for t, tex in enumerate(textures):
        used_h = tex["y"]
        used_w = max(s["x"] for s in tex["shelves"])
        sheets.append(Image.new("RGBA", (used_w, used_h), (0, 0, 0, 0)))
    for name, im in images:
        t, x, y = placed[name]
        sheets[t].paste(im, (x, y))
    for f in os.listdir(OUT):
        if f.startswith("texture") and f.endswith(".png"):
            os.remove(os.path.join(OUT, f))
    for t, s in enumerate(sheets):
        s.save(os.path.join(OUT, "texture%d.png" % t))

    lines = ["// made by tools/make_assets.py from the Playdate version's colour graphics, scaled 1.5 times: do not edit",
             "#ifndef IMAGES_H", "#define IMAGES_H", "",
             "#define TEXTURE_COUNT %d" % len(sheets), "#define IMAGE_COUNT %d" % len(images), ""]
    for i, (name, im) in enumerate(images):
        lines.append("#define IMG_%s %d" % (name.upper(), i))
    lines.append("")
    lines.append("//texture, left, top, width and height of every picture, in the order of the IMG_ numbers")
    lines.append("int[IMAGE_COUNT][5] imageRects = {")
    rows = []
    for name, im in images:
        t, x, y = placed[name]
        rows.append("\t{%d, %d, %d, %d, %d}" % (t, x, y, im.width, im.height))
    lines.append(",\n".join(rows))
    lines.append("};")
    lines.append("")
    lines.append("#endif")
    with open(HEADER, "w", newline="\r\n") as f:
        f.write("\n".join(lines) + "\n")
    for t, s in enumerate(sheets):
        print("texture%d.png %dx%d" % (t, s.width, s.height))
    print("%d pictures" % len(images))


if __name__ == "__main__":
    main()
