#!/usr/bin/env python3
"""Generate clean-room CC0 (Public Domain) controller button prompt textures for Phantasy Star Zero.

Outputs:
  1. Moddable 32x32 RGBA PNGs in port/assets/prompts/{playstation,xbox,switch,keyboard}/
     + port/assets/prompts/LICENSE.txt (CC0 1.0 Universal)
  2. Compiled-in 24x24 RGBA atlas header port/host_mac/psz_prompts.h (for Desktop, Vita, Android)
     and base64 PNG data URLs or raw RGBA for Web.

Zero external dependencies (Python 3 stdlib only: math, struct, zlib).
"""
from __future__ import annotations

import math
import struct
import zlib
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]
OUT_ASSETS = REPO_ROOT / "port" / "prompts"
OUT_HEADER = REPO_ROOT / "port" / "host_mac" / "psz_prompts.h"

PLATFORMS = ("playstation", "xbox", "switch", "keyboard")
# Slot order matches PSZ prompt IDs:
# 0=SOUTH (PS Cross / Xbox A / Switch B / KB Z)
# 1=EAST  (PS Circle / Xbox B / Switch A / KB X)
# 2=WEST  (PS Square / Xbox X / Switch Y / KB A)
# 3=NORTH (PS Triangle / Xbox Y / Switch X / KB S)
# 4=L     (PS L1 / Xbox LB / Switch L / KB Q)
# 5=R     (PS R1 / Xbox RB / Switch R / KB W)
# 6=START (PS OPT / Xbox MENU / Switch + / KB ENT)
# 7=SEL   (PS SHR / Xbox VIEW / Switch - / KB TAB)
ICONS = ("south", "east", "west", "north", "l", "r", "start", "select")

# Compact 5x7 font for clean glyphs inside badges
FONT5X7: dict[str, list[str]] = {
    "A": ["01110", "10001", "10001", "11111", "10001", "10001", "10001"],
    "B": ["11110", "10001", "10001", "11110", "10001", "10001", "11110"],
    "E": ["11111", "10000", "10000", "11110", "10000", "10000", "11111"],
    "L": ["10000", "10000", "10000", "10000", "10000", "10000", "11111"],
    "M": ["10001", "11011", "10101", "10101", "10001", "10001", "10001"],
    "N": ["10001", "11001", "10101", "10011", "10001", "10001", "10001"],
    "O": ["01110", "10001", "10001", "10001", "10001", "10001", "01110"],
    "P": ["11110", "10001", "10001", "11110", "10000", "10000", "10000"],
    "Q": ["01110", "10001", "10001", "10001", "10101", "10010", "01101"],
    "R": ["11110", "10001", "10001", "11110", "10100", "10010", "10001"],
    "S": ["01111", "10000", "10000", "01110", "00001", "00001", "11110"],
    "T": ["11111", "00100", "00100", "00100", "00100", "00100", "00100"],
    "V": ["10001", "10001", "10001", "10001", "10001", "01010", "00100"],
    "W": ["10001", "10001", "10001", "10101", "10101", "11011", "10001"],
    "X": ["10001", "10001", "01010", "00100", "01010", "10001", "10001"],
    "Y": ["10001", "10001", "01010", "00100", "00100", "00100", "00100"],
    "Z": ["11111", "00001", "00010", "00100", "01000", "10000", "11111"],
    "1": ["00100", "01100", "00100", "00100", "00100", "00100", "01110"],
    "+": ["00000", "00100", "00100", "11111", "00100", "00100", "00000"],
    "-": ["00000", "00000", "00000", "11111", "00000", "00000", "00000"],
}


def write_png(path: Path, w: int, h: int, rgba: bytes) -> None:
    def chunk(tag: bytes, data: bytes) -> bytes:
        return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag + data) & 0xFFFFFFFF)

    rows = bytearray()
    stride = w * 4
    for y in range(h):
        rows.append(0)
        rows.extend(rgba[y * stride : (y + 1) * stride])
    ihdr = struct.pack(">IIBBBBB", w, h, 8, 6, 0, 0, 0)
    png = b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", ihdr) + chunk(b"IDAT", zlib.compress(bytes(rows), 9)) + chunk(b"IEND", b"")
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(png)


def blend_px(buf: bytearray, w: int, h: int, x: int, y: int, r: int, g: int, b: int, a: float) -> None:
    if x < 0 or y < 0 or x >= w or y >= h or a <= 0.0:
        return
    a = min(1.0, a)
    i = (y * w + x) * 4
    da = buf[i + 3] / 255.0
    out_a = a + da * (1.0 - a)
    if out_a <= 1e-6:
        return
    buf[i + 0] = int(round((r * a + buf[i + 0] * da * (1.0 - a)) / out_a))
    buf[i + 1] = int(round((g * a + buf[i + 1] * da * (1.0 - a)) / out_a))
    buf[i + 2] = int(round((b * a + buf[i + 2] * da * (1.0 - a)) / out_a))
    buf[i + 3] = int(round(out_a * 255.0))


def sd_round_box(px: float, py: float, bx: float, by: float, r: float) -> float:
    qx = abs(px) - bx + r
    qy = abs(py) - by + r
    return math.hypot(max(qx, 0.0), max(qy, 0.0)) + min(max(qx, qy), 0.0) - r


def sd_segment(px: float, py: float, ax: float, ay: float, bx: float, by: float) -> float:
    pax, pay = px - ax, py - ay
    bax, bay = bx - ax, by - ay
    denom = bax * bax + bay * bay
    h = max(0.0, min(1.0, (pax * bax + pay * bay) / denom)) if denom > 1e-9 else 0.0
    return math.hypot(pax - bax * h, pay - bay * h)


def draw_badge(w: int, h: int, shape: str, fill: tuple[int, int, int], rim: tuple[int, int, int]) -> bytearray:
    buf = bytearray(w * h * 4)
    cx, cy = (w - 1) * 0.5, (h - 1) * 0.5
    rad = min(w, h) * 0.44
    for y in range(h):
        for x in range(w):
            dx, dy = x - cx, y - cy
            if shape == "circle":
                d = math.hypot(dx, dy) - rad
                d_sh = math.hypot(dx, dy - 1.0) - rad
            elif shape == "pill":
                d = sd_round_box(dx, dy, w * 0.44, h * 0.30, h * 0.24)
                d_sh = sd_round_box(dx, dy - 1.0, w * 0.44, h * 0.30, h * 0.24)
            else:  # keycap / rounded square
                d = sd_round_box(dx, dy, w * 0.41, h * 0.41, w * 0.14)
                d_sh = sd_round_box(dx, dy - 1.0, w * 0.41, h * 0.41, w * 0.14)
            # Smooth drop shadow
            if d_sh < 1.2:
                sa = max(0.0, min(1.0, (1.2 - d_sh) / 2.2)) * 0.40
                blend_px(buf, w, h, x, y, 0, 0, 0, sa)
            # Smooth anti-aliased rim + inner fill
            if d < 0.8:
                cov = max(0.0, min(1.0, 0.8 - d))
                t = max(0.0, min(1.0, (y / max(1, h - 1))))
                sh = 1.10 - 0.18 * t
                fr = min(255, int(fill[0] * sh))
                fg = min(255, int(fill[1] * sh))
                fb = min(255, int(fill[2] * sh))
                rim_t = max(0.0, min(1.0, (d + 1.8) / 0.8))
                r = int(round(fr * (1.0 - rim_t) + rim[0] * rim_t))
                g = int(round(fg * (1.0 - rim_t) + rim[1] * rim_t))
                b = int(round(fb * (1.0 - rim_t) + rim[2] * rim_t))
                blend_px(buf, w, h, x, y, r, g, b, cov)
    return buf


def draw_ps_symbol(buf: bytearray, w: int, h: int, sym: str, col: tuple[int, int, int]) -> None:
    cx, cy = (w - 1) * 0.5, (h - 1) * 0.5
    r = min(w, h) * 0.19
    thick = max(1.15, w * 0.056)
    for y in range(h):
        for x in range(w):
            dx, dy = x - cx, y - cy
            if sym == "cross":
                d1 = sd_segment(dx, dy, -r, -r, r, r)
                d2 = sd_segment(dx, dy, -r, r, r, -r)
                d = min(d1, d2) - thick
            elif sym == "circle":
                d = abs(math.hypot(dx, dy) - r) - thick
            elif sym == "square":
                s = r * 0.92
                d = abs(max(abs(dx), abs(dy)) - s) - thick
            else:  # triangle
                top = (0.0, -r * 1.05)
                bl = (-r * 1.02, r * 0.82)
                br = (r * 1.02, r * 0.82)
                d = min(
                    sd_segment(dx, dy, top[0], top[1], bl[0], bl[1]),
                    sd_segment(dx, dy, bl[0], bl[1], br[0], br[1]),
                    sd_segment(dx, dy, br[0], br[1], top[0], top[1]),
                ) - thick
            if d < 0.75:
                cov = max(0.0, min(1.0, 0.75 - d))
                blend_px(buf, w, h, x, y, col[0], col[1], col[2], cov)


def draw_text_centered(buf: bytearray, w: int, h: int, text: str, col: tuple[int, int, int]) -> None:
    scale = 2 if (w >= 28 and len(text) == 1) else 1
    if w <= 24 and len(text) == 1:
        scale = 2
    cw = 5 * scale
    ch = 7 * scale
    gap = scale
    total_w = len(text) * cw + max(0, len(text) - 1) * gap
    x0 = (w - total_w) // 2
    y0 = (h - ch) // 2
    for idx, ch_c in enumerate(text):
        glyph = FONT5X7.get(ch_c, FONT5X7["X"])
        gx = x0 + idx * (cw + gap)
        for ry, row in enumerate(glyph):
            for rx, bit in enumerate(row):
                if bit == "1":
                    for dy in range(scale):
                        for dx in range(scale):
                            blend_px(buf, w, h, gx + rx * scale + dx, y0 + ry * scale + dy, col[0], col[1], col[2], 1.0)


def render_icon(platform: str, icon: str, size: int) -> bytes:
    dark = (28, 35, 50)
    slate = (38, 48, 68)
    rim_light = (156, 176, 206)
    white = (245, 249, 255)

    if platform == "playstation":
        if icon == "south":
            buf = draw_badge(size, size, "circle", dark, (118, 168, 255))
            draw_ps_symbol(buf, size, size, "cross", (120, 182, 255))
            return bytes(buf)
        if icon == "east":
            buf = draw_badge(size, size, "circle", dark, (248, 114, 114))
            draw_ps_symbol(buf, size, size, "circle", (255, 112, 112))
            return bytes(buf)
        if icon == "west":
            buf = draw_badge(size, size, "circle", dark, (236, 134, 210))
            draw_ps_symbol(buf, size, size, "square", (245, 140, 218))
            return bytes(buf)
        if icon == "north":
            buf = draw_badge(size, size, "circle", dark, (84, 224, 174))
            draw_ps_symbol(buf, size, size, "triangle", (84, 232, 178))
            return bytes(buf)
        lbl = {"l": "L1", "r": "R1", "start": "OPT", "select": "SHR"}[icon]
        buf = draw_badge(size, size, "pill", slate, rim_light)
        draw_text_centered(buf, size, size, lbl, white)
        return bytes(buf)

    if platform == "xbox":
        if icon == "south":
            buf = draw_badge(size, size, "circle", (34, 138, 56), (118, 232, 136))
            draw_text_centered(buf, size, size, "A", white)
            return bytes(buf)
        if icon == "east":
            buf = draw_badge(size, size, "circle", (176, 38, 42), (248, 128, 128))
            draw_text_centered(buf, size, size, "B", white)
            return bytes(buf)
        if icon == "west":
            buf = draw_badge(size, size, "circle", (32, 102, 196), (120, 186, 255))
            draw_text_centered(buf, size, size, "X", white)
            return bytes(buf)
        if icon == "north":
            buf = draw_badge(size, size, "circle", (196, 146, 20), (255, 224, 96))
            draw_text_centered(buf, size, size, "Y", (24, 24, 28))
            return bytes(buf)
        lbl = {"l": "LB", "r": "RB", "start": "MNU", "select": "VW"}[icon]
        buf = draw_badge(size, size, "pill", slate, rim_light)
        draw_text_centered(buf, size, size, lbl, white)
        return bytes(buf)

    if platform == "switch":
        # Super Famicom / Nintendo 4-color face button scheme (A=Red, B=Yellow, Y=Green, X=Blue)
        if icon == "east":
            buf = draw_badge(size, size, "circle", (184, 38, 44), (248, 124, 124))
            draw_text_centered(buf, size, size, "A", white)
            return bytes(buf)
        if icon == "south":
            buf = draw_badge(size, size, "circle", (202, 152, 20), (255, 228, 102))
            draw_text_centered(buf, size, size, "B", (24, 24, 28))
            return bytes(buf)
        if icon == "west":
            buf = draw_badge(size, size, "circle", (32, 144, 62), (116, 232, 140))
            draw_text_centered(buf, size, size, "Y", white)
            return bytes(buf)
        if icon == "north":
            buf = draw_badge(size, size, "circle", (34, 102, 198), (122, 188, 255))
            draw_text_centered(buf, size, size, "X", white)
            return bytes(buf)
        lbl = {"l": "L", "r": "R", "start": "+", "select": "-"}[icon]
        buf = draw_badge(size, size, "pill", (44, 48, 58), (210, 218, 230))
        draw_text_centered(buf, size, size, lbl, white)
        return bytes(buf)

    # keyboard
    lbl = {"south": "Z", "east": "X", "west": "A", "north": "S", "l": "Q", "r": "W", "start": "ENT", "select": "TAB"}[icon]
    buf = draw_badge(size, size, "key", (42, 50, 68), (154, 174, 204))
    draw_text_centered(buf, size, size, lbl, white)
    return bytes(buf)


def main() -> int:
    OUT_ASSETS.mkdir(parents=True, exist_ok=True)
    (OUT_ASSETS / "LICENSE.txt").write_text(
        "Phantasy Star Zero Controller Button Prompt Textures\n"
        "License: CC0 1.0 Universal (Creative Commons Public Domain Dedication)\n"
        "https://creativecommons.org/publicdomain/zero/1.0/\n\n"
        "All button prompt icons in this directory (PlayStation, Xbox, Nintendo Switch,\n"
        "and Keyboard) were procedurally generated cleanly from scratch by\n"
        "tools/port/gen_button_prompts.py and dedicated to the public domain (CC0).\n"
        "You may freely copy, modify, redistribute, or replace them in mods.\n",
        encoding="utf-8",
    )

    # 1. Write 32x32 moddable PNG textures
    for plat in PLATFORMS:
        for ic in ICONS:
            rgba32 = render_icon(plat, ic, 32)
            write_png(OUT_ASSETS / plat / f"{ic}.png", 32, 32, rgba32)

    # 2. Emit compact compiled-in 24x24 ARGB8888 C header for SDL2 / Vita / Android / Web
    sz = 24
    lines = [
        "/* Auto-generated CC0 1.0 (Creative Commons Public Domain) Button Prompt Icons.",
        " * Generated by tools/port/gen_button_prompts.py — zero proprietary assets.",
        " * Platforms: 0=PlayStation, 1=Xbox, 2=Nintendo Switch, 3=Keyboard.",
        " * Icons: 0=South, 1=East, 2=West, 3=North, 4=L, 5=R, 6=Start, 7=Select.",
        " */",
        "#ifndef PSZ_PROMPTS_H",
        "#define PSZ_PROMPTS_H",
        "",
        "#include <stdint.h>",
        "",
        f"#define PSZ_PROMPT_SIZE {sz}",
        "#define PSZ_PROMPT_PLAT_PS     0",
        "#define PSZ_PROMPT_PLAT_XBOX   1",
        "#define PSZ_PROMPT_PLAT_SWITCH 2",
        "#define PSZ_PROMPT_PLAT_KB     3",
        "",
        "#define PSZ_PROMPT_SOUTH  0",
        "#define PSZ_PROMPT_EAST   1",
        "#define PSZ_PROMPT_WEST   2",
        "#define PSZ_PROMPT_NORTH  3",
        "#define PSZ_PROMPT_L      4",
        "#define PSZ_PROMPT_R      5",
        "#define PSZ_PROMPT_START  6",
        "#define PSZ_PROMPT_SELECT 7",
        "",
        f"static const uint32_t k_psz_prompt_argb[4][8][{sz * sz}] = {{",
    ]
    for plat in PLATFORMS:
        lines.append(f"  {{ /* {plat} */")
        for ic in ICONS:
            rgba = render_icon(plat, ic, sz)
            vals = []
            for p in range(0, len(rgba), 4):
                r, g, b, a = rgba[p], rgba[p + 1], rgba[p + 2], rgba[p + 3]
                argb = (a << 24) | (r << 16) | (g << 8) | b
                vals.append(f"0x{argb:08x}u")
            lines.append(f"    {{ /* {ic} */")
            for k in range(0, len(vals), 12):
                lines.append("      " + ",".join(vals[k : k + 12]) + ",")
            lines.append("    },")
        lines.append("  },")
    lines.append("};")
    lines.append("")
    lines.append("#endif /* PSZ_PROMPTS_H */")
    OUT_HEADER.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"[OK] Generated {len(PLATFORMS) * len(ICONS)} CC0 PNGs -> {OUT_ASSETS.relative_to(REPO_ROOT)}")
    print(f"[OK] Generated compiled-in atlas -> {OUT_HEADER.relative_to(REPO_ROOT)} ({OUT_HEADER.stat().st_size / 1024:.1f} KiB)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
