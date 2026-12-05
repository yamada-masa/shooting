#!/usr/bin/env python3
"""Asset generator: portraits / tiles / title / bg + SE/BGM(wav).
Run: python raylib_proto/assets/make_assets.py
Output: raylib_proto/assets/img/*.png, raylib_proto/assets/se/*.wav, raylib_proto/assets/bgm/*.wav
No external deps beyond Pillow + numpy (both present). Keeps files small for git.
"""
import math, os, wave, struct, random
from PIL import Image, ImageDraw, ImageFont, ImageFilter

ROOT = os.path.join(os.path.dirname(__file__))
IMG = os.path.join(ROOT, "img")
SE = os.path.join(ROOT, "se")
BGM = os.path.join(ROOT, "bgm")
FONT_TTF = os.path.join(ROOT, "fonts", "MPLUSRounded1c-Bold.ttf")
for d in (IMG, SE, BGM):
    os.makedirs(d, exist_ok=True)

def font(sz):
    try:
        return ImageFont.truetype(FONT_TTF, sz)
    except Exception:
        return ImageFont.load_default()

# ---------- portraits ----------
def draw_rina(expr="normal"):
    S = 512
    im = Image.new("RGBA", (S, S), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    cx, cy = S // 2, S // 2 + 20
    # hair back (bob)
    d.ellipse([cx - 150, cy - 170, cx + 150, cy + 150], fill=(88, 55, 35, 255))
    # face
    d.ellipse([cx - 105, cy - 110, cx + 105, cy + 110], fill=(255, 224, 200, 255))
    # hair front fringe
    d.polygon([(cx - 130, cy - 90), (cx - 100, cy - 170), (cx - 40, cy - 120),
               (cx, cy - 175), (cx + 40, cy - 120), (cx + 100, cy - 170),
               (cx + 130, cy - 90), (cx + 90, cy - 90), (cx + 50, cy - 130),
               (cx, cy - 100), (cx - 50, cy - 130), (cx - 90, cy - 90)], fill=(88, 55, 35, 255))
    # headset
    d.arc([cx - 120, cy - 150, cx + 120, cy + 90], start=200, end=340, fill=(40, 200, 255, 255), width=10)
    d.rectangle([cx + 95, cy + 20, cx + 115, cy + 60], fill=(40, 200, 255, 255))
    d.ellipse([cx + 80, cy + 55, cx + 130, cy + 80], fill=(30, 30, 40, 255))
    # eyes
    ex = 42
    for sx in (-1, 1):
        exx = cx + sx * ex
        d.ellipse([exx - 22, cy - 10, exx + 22, cy + 34], fill=(255, 255, 255, 255))
        d.ellipse([exx - 12, cy + 2, exx + 12, cy + 28], fill=(35, 140, 90, 255))
        d.ellipse([exx - 5, cy + 8, exx + 5, cy + 20], fill=(15, 15, 20, 255))
        d.ellipse([exx - 8, cy + 0, exx - 1, cy + 8], fill=(255, 255, 255, 255))
    # brows / mouth by expr
    if expr == "angry":
        d.polygon([(cx - 70, cy - 45), (cx - 18, cy - 28), (cx - 20, cy - 18), (cx - 68, cy - 33)], fill=(60, 30, 20, 255))
        d.polygon([(cx + 70, cy - 45), (cx + 18, cy - 28), (cx + 20, cy - 18), (cx + 68, cy - 33)], fill=(60, 30, 20, 255))
        d.rectangle([cx - 30, cy + 62, cx + 30, cy + 70], fill=(150, 40, 40, 255))
    elif expr == "smile":
        d.arc([cx - 60, cy - 50, cx - 10, cy - 20, ], 200, 340, fill=(60, 30, 20, 255), width=6)
        d.arc([cx + 10, cy - 50, cx + 60, cy - 20], 200, 340, fill=(60, 30, 20, 255), width=6)
        d.ellipse([cx - 32, cy + 50, cx + 32, cy + 92], fill=(150, 40, 40, 255))
    elif expr == "sad":
        d.polygon([(cx - 70, cy - 28), (cx - 18, cy - 45), (cx - 20, cy - 35), (cx - 68, cy - 18)], fill=(60, 30, 20, 255))
        d.polygon([(cx + 70, cy - 28), (cx + 18, cy - 45), (cx + 20, cy - 35), (cx + 68, cy - 18)], fill=(60, 30, 20, 255))
        d.arc([cx - 30, cy + 60, cx + 30, cy + 100], 200, 340, fill=(150, 40, 40, 255), width=6)
    else:  # normal
        d.rectangle([cx - 62, cy - 42, cx - 16, cy - 34], fill=(60, 30, 20, 255))
        d.rectangle([cx + 16, cy - 42, cx + 62, cy - 34], fill=(60, 30, 20, 255))
        d.arc([cx - 25, cy + 45, cx + 25, cy + 80], 20, 160, fill=(150, 40, 40, 255), width=6)
    # uniform collar
    d.polygon([(cx - 110, S), (cx - 60, cy + 120), (cx + 60, cy + 120), (cx + 110, S)], fill=(20, 40, 80, 255))
    d.polygon([(cx - 30, cy + 120), (cx, cy + 160), (cx + 30, cy + 120)], fill=(40, 200, 255, 255))
    im.save(os.path.join(IMG, f"op_rina_{expr}.png"))

def draw_rival(expr="normal"):
    S = 512
    im = Image.new("RGBA", (S, S), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    cx, cy = S // 2, S // 2 + 10
    # hair: dark long
    d.ellipse([cx - 140, cy - 160, cx + 140, cy + 170], fill=(35, 35, 50, 255))
    d.ellipse([cx - 100, cy - 105, cx + 100, cy + 105], fill=(235, 210, 195, 255))
    d.polygon([(cx - 110, cy - 60), (cx - 90, cy - 160), (cx - 30, cy - 100), (cx, cy - 165),
               (cx + 30, cy - 100), (cx + 90, cy - 160), (cx + 110, cy - 60), (cx + 70, cy - 90),
               (cx, cy - 110), (cx - 70, cy - 90)], fill=(35, 35, 50, 255))
    # sharp eyes (red)
    for sx in (-1, 1):
        exx = cx + sx * 44
        d.polygon([(exx - 26, cy + 5), (exx + 26, cy - 5), (exx + 26, cy + 15), (exx - 26, cy + 22)], fill=(255, 255, 255, 255))
        d.ellipse([exx - 9, cy - 2, exx + 9, cy + 16], fill=(180, 40, 40, 255))
        d.ellipse([exx - 4, cy + 2, exx + 4, cy + 11], fill=(10, 10, 12, 255))
    if expr == "angry":
        d.polygon([(cx - 72, cy - 40), (cx - 16, cy - 18), (cx - 18, cy - 8), (cx - 70, cy - 28)], fill=(20, 20, 25, 255))
        d.polygon([(cx + 72, cy - 40), (cx + 16, cy - 18), (cx + 18, cy - 8), (cx + 70, cy - 28)], fill=(20, 20, 25, 255))
        d.rectangle([cx - 28, cy + 60, cx + 28, cy + 68], fill=(140, 30, 30, 255))
    else:
        d.rectangle([cx - 64, cy - 38, cx - 14, cy - 30], fill=(20, 20, 25, 255))
        d.rectangle([cx + 14, cy - 38, cx + 64, cy - 30], fill=(20, 20, 25, 255))
        d.arc([cx - 22, cy + 48, cx + 22, cy + 78], 20, 160, fill=(140, 30, 30, 255), width=5)
    # scar
    d.line([cx + 58, cy - 20, cx + 78, cy + 30], fill=(200, 130, 130, 255), width=4)
    # dark uniform
    d.polygon([(cx - 115, S), (cx - 55, cy + 125), (cx + 55, cy + 125), (cx + 115, S)], fill=(45, 15, 20, 255))
    d.line([cx, cy + 125, cx, S], fill=(200, 60, 60, 255), width=5)
    im.save(os.path.join(IMG, f"rival_{expr}.png"))

for e in ("normal", "smile", "angry", "sad"):
    draw_rina(e)
draw_rival("normal")
draw_rival("angry")

# ---------- chip tiles (4 colors, glossy) ----------
def chip_tile(base, name):
    W, H = 256, 352
    im = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    # body
    d.rounded_rectangle([4, 4, W - 4, H - 4], radius=22, fill=(13, 20, 42, 255), outline=(230, 230, 240, 255), width=5)
    # top band gradient
    band_h = 84
    for y in range(band_h):
        t = y / band_h
        c = tuple(int(base[i] * (1 - t * 0.45)) for i in range(3))
        d.line([(14, 14 + y), (W - 14, 14 + y)], fill=c + (255,))
    d.rounded_rectangle([4, 4, W - 4, H - 4], radius=22, outline=(255, 255, 255, 90), width=2)
    # gloss (thin top highlight, proper alpha composite)
    gloss = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    gd = ImageDraw.Draw(gloss)
    gd.ellipse([-40, 84, W + 40, 132], fill=(255, 255, 255, 26))
    im = Image.alpha_composite(im, gloss)
    im.save(os.path.join(IMG, name))

chip_tile((214, 60, 65), "tile_red.png")
chip_tile((60, 120, 230), "tile_blue.png")
chip_tile((50, 175, 100), "tile_green.png")
chip_tile((155, 95, 235), "tile_purple.png")

# ---------- title logo ----------
def title_logo():
    W, H = 1024, 256
    im = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    f1 = font(92)
    f2 = font(40)
    d.text((W // 2, 96), "BREAK THROUGH", font=f1, anchor="mm", fill=(255, 255, 255, 255),
           stroke_width=3, stroke_fill=(40, 160, 255, 255))
    d.text((W // 2, 190), "// OVERDRIVE", font=f2, anchor="mm", fill=(255, 215, 100, 255))
    im = im.filter(ImageFilter.GaussianBlur(0.4))
    im.save(os.path.join(IMG, "title_logo.png"))
title_logo()

# ---------- boss flagship ----------
def flagship():
    W, H = 512, 256
    im = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    d.polygon([(20, 120), (380, 60), (470, 128), (380, 196), (20, 150)], fill=(120, 25, 35, 255))
    d.rectangle([60, 118, 360, 148], fill=(190, 60, 70, 255))
    d.ellipse([380, 100, 440, 156], fill=(255, 110, 110, 255))
    d.ellipse([396, 114, 424, 142], fill=(255, 255, 255, 255))
    for i in range(3):
        d.rectangle([90 + i * 90, 160, 130 + i * 90, 220], fill=(70, 25, 35, 255))
    im.save(os.path.join(IMG, "boss_flagship.png"))
flagship()

# ---------- nebula bg ----------
def nebula():
    W, H = 1280, 720
    rng = random.Random(7)
    im = Image.new("RGBA", (W, H), (6, 10, 26, 255))
    ov = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    od = ImageDraw.Draw(ov)
    cols = [(50, 70, 130), (90, 40, 90), (30, 90, 110)]
    for _ in range(26):
        cx, cy = rng.randint(0, W), rng.randint(0, H)
        r = rng.randint(80, 260)
        c = cols[rng.randint(0, 2)]
        od.ellipse([cx - r, cy - r, cx + r, cy + r], fill=c + (26,))
    ov = ov.filter(ImageFilter.GaussianBlur(40))
    im = Image.alpha_composite(im, ov)
    im.save(os.path.join(IMG, "bg_nebula.png"))
nebula()

# ---------- audio ----------
SR = 22050
def wav_write(path, samples):
    xs = [max(-1.0, min(1.0, s)) for s in samples]
    data = struct.pack("<%dh" % len(xs), *[int(s * 32767) for s in xs])
    with wave.open(path, "wb") as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(SR)
        w.writeframes(data)

def tone(freq, dur, vol=0.5, slide=0.0, kind="sine", seed=1):
    n = int(SR * dur)
    out = []
    phase = 0.0
    rnd = random.Random(seed)
    for i in range(n):
        t = i / SR
        f = freq + slide * t
        phase += 2 * math.pi * f / SR
        if kind == "square":
            x = 1.0 if math.sin(phase) >= 0 else -1.0
            x *= 0.6
        elif kind == "saw":
            x = 2 * ((phase / (2 * math.pi)) % 1.0) - 1.0
        else:
            x = math.sin(phase)
        env = math.exp(-3 * t / dur)
        out.append(x * env * vol)
    return out

def noise(dur, vol=0.5, decay=4.0, seed=1):
    n = int(SR * dur)
    rnd = random.Random(seed)
    out = []
    for i in range(n):
        t = i / SR
        out.append(rnd.gauss(0, 1) * math.exp(-decay * t) * vol)
    return out

def concat(*parts):
    out = []
    for p in parts:
        out.extend(p)
    return out

wav_write(os.path.join(SE, "se_decide.wav"), tone(880, 0.09, 0.5))
wav_write(os.path.join(SE, "se_draft.wav"),
          concat(tone(660, 0.07, 0.5), tone(990, 0.09, 0.5)))
d = concat(tone(520, 0.25, 0.5, slide=-260), tone(260, 0.3, 0.4))
wav_write(os.path.join(SE, "se_showdown.wav"), d)
wav_write(os.path.join(SE, "se_laser.wav"), tone(300, 0.28, 0.45, slide=1800, kind="saw"))
wav_write(os.path.join(SE, "se_bomb.wav"),
          concat(tone(120, 0.4, 0.6, slide=-60, kind="square"), noise(0.5, 0.5)))

def midi(m):
    return 440.0 * (2.0 ** ((m - 69) / 12.0))

# BGM: 32s synthwave loop Am-F-C-G, bass arp + pad + kick/hat
def bmg():
    bpm = 112
    beat = 60 / bpm
    bar = beat * 4
    chords = [
        [57, 60, 64],
        [53, 57, 60],
        [48, 52, 55, 60],
        [55, 59, 62],
    ]
    total = bar * 8
    n = int(SR * total)
    out = [0.0] * n
    for rep in range(2):
        for bi, ch in enumerate(chords):
            s0 = int((rep * 4 + bi) * bar * SR)
            for m in ch:
                f = midi(m)
                ln = int(bar * SR)
                for i in range(ln):
                    idx = s0 + i
                    if idx >= n:
                        break
                    tt = i / SR
                    out[idx] += math.sin(2 * math.pi * f * tt) * 0.10 * math.exp(-0.4 * tt / bar)
    arp = [45, 45, 57, 45, 53, 53, 65, 53, 48, 48, 60, 48, 55, 55, 62, 55] * 2
    e8 = beat / 2
    for i, m in enumerate(arp):
        s0 = int(i * e8 * SR)
        ln = int(e8 * 0.95 * SR)
        if s0 >= n:
            break
        f = midi(m) / 2.0
        for k in range(ln):
            idx = s0 + k
            if idx >= n:
                break
            tt = k / SR
            sq = 1.0 if math.sin(2 * math.pi * f * tt) >= 0 else -1.0
            out[idx] += sq * 0.16 * math.exp(-2 * tt / e8)
    rnd = random.Random(3)
    for b in range(int(total / beat)):
        s0 = int(b * beat * SR)
        ln = int(0.12 * SR)
        for k in range(ln):
            idx = s0 + k
            if idx >= n:
                break
            tt = k / SR
            out[idx] += math.sin(2 * math.pi * (120 - 60 * tt / 0.12) * tt) * math.exp(-30 * tt) * 0.5
        h0 = int((b * beat + beat / 2) * SR)
        hl = int(0.05 * SR)
        for k in range(hl):
            idx = h0 + k
            if idx >= n:
                break
            out[idx] += rnd.gauss(0, 1) * 0.08
    peak = max(1.0, max(abs(s) for s in out) * 1.05)
    out = [s / peak for s in out]
    F = int(0.5 * SR)
    for i in range(F):
        out[i] *= i / F
        out[n - 1 - i] *= i / F
    wav_write(os.path.join(BGM, "bgm_main.wav"), out)
bmg()

print("assets done:")
for root, _, files in os.walk(ROOT):
    for f in sorted(files):
        p = os.path.join(root, f)
        if p.endswith((".png", ".wav", ".ttf")):
            print(f"  {os.path.relpath(p, ROOT)}  {os.path.getsize(p)//1024}KB")
