#!/usr/bin/env swift
// Generate clean-room compiled-in PSZ UI skin + SIL OFL 1.1 mixed-case HD font atlases
// from port/ui_svg/*.svg -> port/host_mac/psz_ui_skin.h
// Zero runtime dependencies: RLE-encoded ARGB/A8 textures uploaded once to SDL_Textures.

import Foundation
import AppKit
import CoreGraphics
import CoreText

let repoRoot = URL(fileURLWithPath: CommandLine.arguments[0]).resolvingSymlinksInPath()
    .deletingLastPathComponent().deletingLastPathComponent().deletingLastPathComponent()
let svgDir = repoRoot.appendingPathComponent("port/ui_svg")
let outHeader = repoRoot.appendingPathComponent("port/host_mac/psz_ui_skin.h")

func rasterizeSVG(_ filename: String, width: Int, height: Int) -> [UInt32] {
    let url = svgDir.appendingPathComponent(filename)
    guard let img = NSImage(contentsOf: url) else {
        fputs("ERROR: Failed to load SVG \(url.path)\n", stderr)
        exit(1)
    }
    var buf = [UInt8](repeating: 0, count: width * height * 4)
    let cs = CGColorSpaceCreateDeviceRGB()
    // Straight premultiplied RGBA8, then unpremultiply to ARGB8888 for SDL_PIXELFORMAT_ARGB8888
    guard let ctx = CGContext(
        data: &buf,
        width: width,
        height: height,
        bitsPerComponent: 8,
        bytesPerRow: width * 4,
        space: cs,
        bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue
    ) else {
        fputs("ERROR: CGContext init failed\n", stderr)
        exit(1)
    }
    ctx.interpolationQuality = .high
    ctx.setAllowsAntialiasing(true)
    ctx.setShouldAntialias(true)
    let nsCtx = NSGraphicsContext(cgContext: ctx, flipped: false)
    NSGraphicsContext.saveGraphicsState()
    NSGraphicsContext.current = nsCtx
    img.draw(in: NSRect(x: 0, y: 0, width: width, height: height),
             from: .zero, operation: .copy, fraction: 1.0)
    NSGraphicsContext.restoreGraphicsState()

    var argb = [UInt32](repeating: 0, count: width * height)
    for i in 0..<(width * height) {
        let rP = Int(buf[i * 4 + 0])
        let gP = Int(buf[i * 4 + 1])
        let bP = Int(buf[i * 4 + 2])
        let a  = Int(buf[i * 4 + 3])
        if a == 0 {
            argb[i] = 0
        } else if a == 255 {
            argb[i] = (255 << 24) | UInt32((rP << 16) | (gP << 8) | bP)
        } else {
            let r = min(255, (rP * 255 + a / 2) / a)
            let g = min(255, (gP * 255 + a / 2) / a)
            let b = min(255, (bP * 255 + a / 2) / a)
            argb[i] = (UInt32(a) << 24) | UInt32((r << 16) | (g << 8) | b)
        }
    }
    return argb
}

// Compact RLE for ARGB8888:
// Packet: if top bit of count word (u32) is 1 -> repeat next u32 (count & 0x7fffffff) times
//         if top bit is 0 -> literal run of `count` u32 pixels follow
func rleEncodeU32(_ data: [UInt32]) -> [UInt32] {
    var out: [UInt32] = []
    var i = 0
    let n = data.count
    while i < n {
        // Count run of identical pixels
        var run = 1
        while i + run < n && data[i + run] == data[i] && run < 0x7fff {
            run += 1
        }
        if run >= 3 {
            out.append(0x80000000 | UInt32(run))
            out.append(data[i])
            i += run
        } else {
            let start = i
            var lit = 0
            while i < n && lit < 0x7fff {
                if i + 2 < n && data[i] == data[i + 1] && data[i] == data[i + 2] {
                    break
                }
                i += 1
                lit += 1
            }
            out.append(UInt32(lit))
            for k in start..<(start + lit) {
                out.append(data[k])
            }
        }
    }
    return out
}

func loadFont(candidates: [String], size: CGFloat) -> CTFont {
    for p in candidates {
        if FileManager.default.fileExists(atPath: p) {
            let url = URL(fileURLWithPath: p)
            if let descs = CTFontManagerCreateFontDescriptorsFromURL(url as CFURL) as? [CTFontDescriptor],
               let d = descs.first {
                return CTFontCreateWithFontDescriptor(d, size, nil)
            }
        }
    }
    fputs("ERROR: No OFL font found among \(candidates)\n", stderr)
    exit(1)
}

struct FontAtlas {
    let name: String
    let width: Int
    let height: Int
    let lineH: Int
    let glyphs: [(x: Int, y: Int, w: Int, h: Int, adv: Int)] // 95 glyphs for ASCII 32..126
    let pixels: [UInt32] // ARGB8888 (for plain body: white+alpha; for outlined title: white fill + black outline!)
}

func bakeFontAtlas(name: String, font: CTFont, scaleX: CGFloat, outlinePx: CGFloat, cellH: Int) -> FontAtlas {
    let cols = 16
    let rows = 6 // 96 slots for ASCII 32..127
    let pad = Int(ceil(outlinePx)) + 2
    let cellW = Int(ceil(CTFontGetSize(font) * 1.15)) + pad * 2
    let atlasW = cols * cellW
    let atlasH = rows * cellH

    var buf = [UInt8](repeating: 0, count: atlasW * atlasH * 4)
    let cs = CGColorSpaceCreateDeviceRGB()
    guard let ctx = CGContext(
        data: &buf,
        width: atlasW,
        height: atlasH,
        bitsPerComponent: 8,
        bytesPerRow: atlasW * 4,
        space: cs,
        bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue
    ) else {
        fputs("ERROR: Font CGContext failed\n", stderr)
        exit(1)
    }
    ctx.setAllowsAntialiasing(true)
    ctx.setShouldAntialias(true)
    ctx.setAllowsFontSmoothing(false)

    let ascent = CTFontGetAscent(font)
    let baselineFromTop = Int(ceil(ascent)) + pad

    var metrics: [(x: Int, y: Int, w: Int, h: Int, adv: Int)] = []

    for idx in 0..<95 {
        let ch = UnicodeScalar(32 + idx)!
        let s = String(ch)
        let gx = (idx % cols) * cellW
        let gy = (idx / cols) * cellH

        let attr: [NSAttributedString.Key: Any] = [
            .font: font,
            .foregroundColor: NSColor.white
        ]
        let line = CTLineCreateWithAttributedString(NSAttributedString(string: s, attributes: attr))
        let rawAdv = CTLineGetTypographicBounds(line, nil, nil, nil)
        let adv = max(2, Int(round(rawAdv * Double(scaleX))))

        // CoreGraphics origin is bottom-left; convert top-down gy to bottom-up
        let drawX = CGFloat(gx + pad)
        let drawY = CGFloat(atlasH - gy - baselineFromTop)

        if outlinePx > 0 {
            // Crisp solid 360-degree black outline around white fill (matches Concept "System" banner!)
            let strokeAttr: [NSAttributedString.Key: Any] = [
                .font: font,
                .foregroundColor: NSColor.white,
                .strokeColor: NSColor(calibratedRed: 0.08, green: 0.11, blue: 0.16, alpha: 1.0),
                .strokeWidth: Float(outlinePx * 100.0 / CTFontGetSize(font)) * 2.0
            ]
            let strokeLine = CTLineCreateWithAttributedString(NSAttributedString(string: s, attributes: strokeAttr))
            ctx.saveGState()
            ctx.translateBy(x: drawX, y: drawY)
            ctx.scaleBy(x: scaleX, y: 1.0)
            ctx.textPosition = .zero
            CTLineDraw(strokeLine, ctx)
            ctx.restoreGState()
        }

        ctx.saveGState()
        ctx.translateBy(x: drawX, y: drawY)
        ctx.scaleBy(x: scaleX, y: 1.0)
        ctx.textPosition = .zero
        CTLineDraw(line, ctx)
        ctx.restoreGState()

        let drawW = min(cellW, adv + pad * 2 + 2)
        metrics.append((x: gx, y: gy, w: drawW, h: cellH, adv: adv))
    }

    var argb = [UInt32](repeating: 0, count: atlasW * atlasH)
    for i in 0..<(atlasW * atlasH) {
        let rP = Int(buf[i * 4 + 0])
        let gP = Int(buf[i * 4 + 1])
        let bP = Int(buf[i * 4 + 2])
        let a  = Int(buf[i * 4 + 3])
        if a == 0 {
            argb[i] = 0
        } else if a == 255 {
            argb[i] = (255 << 24) | UInt32((rP << 16) | (gP << 8) | bP)
        } else {
            let r = min(255, (rP * 255 + a / 2) / a)
            let g = min(255, (gP * 255 + a / 2) / a)
            let b = min(255, (bP * 255 + a / 2) / a)
            argb[i] = (UInt32(a) << 24) | UInt32((r << 16) | (g << 8) | b)
        }
    }
    return FontAtlas(name: name, width: atlasW, height: atlasH, lineH: cellH, glyphs: metrics, pixels: argb)
}

let sprites: [(name: String, file: String, w: Int, h: Int)] = [
    ("status_card",       "status_card.svg",       460, 184),
    ("pb_orb",            "pb_orb.svg",            104, 104),
    ("window_hdr_9slice", "window_hdr_9slice.svg", 160, 160),
    ("desc_box_9slice",   "desc_box_9slice.svg",   160, 120),
    ("section_banner",    "section_banner.svg",    560,  96),
    ("status_panel",      "status_panel.svg",      740, 460),
    ("sel_bar",           "sel_bar.svg",           320,  48),
    ("start_tab",         "start_tab.svg",         280,  68),
    ("star_lv",           "star_lv.svg",            32,  32),
    ("arrow_l",           "arrow_l.svg",            28,  28),
    ("arrow_r",           "arrow_r.svg",            28,  28),
]

let env = ProcessInfo.processInfo.environment
var bodyCandidates: [String] = []
if let p = env["PSZ_UI_FONT_BODY"], !p.isEmpty { bodyCandidates.append(p) }
bodyCandidates += [
    "/opt/homebrew/Library/Homebrew/vendor/portable-ruby/4.0.9/lib/ruby/gems/4.0.0/gems/rdoc-7.0.4/lib/rdoc/generator/template/darkfish/fonts/Lato-Regular.ttf",
    "/opt/homebrew/Library/Homebrew/vendor/portable-ruby/4.0.10/lib/ruby/gems/4.0.0/gems/rdoc-7.0.4/lib/rdoc/generator/template/darkfish/fonts/Lato-Regular.ttf",
    "/opt/homebrew/share/fonts/Lato-Regular.ttf",
]
let bodyFont = loadFont(candidates: bodyCandidates, size: 22.0)

var titleCandidates: [String] = []
if let p = env["PSZ_UI_FONT_HDR"], !p.isEmpty { titleCandidates.append(p) }
titleCandidates += [
    "/opt/homebrew/share/fonts/JetBrainsMono-Bold.ttf",
    "/opt/homebrew/Library/Homebrew/vendor/portable-ruby/4.0.9/lib/ruby/gems/4.0.0/gems/rdoc-7.0.4/lib/rdoc/generator/template/darkfish/fonts/SourceCodePro-Bold.ttf",
    "/opt/homebrew/Library/Homebrew/vendor/portable-ruby/4.0.10/lib/ruby/gems/4.0.0/gems/rdoc-7.0.4/lib/rdoc/generator/template/darkfish/fonts/SourceCodePro-Bold.ttf",
]
let titleFont = loadFont(candidates: titleCandidates, size: 36.0)

let bodyAtlas  = bakeFontAtlas(name: "font_body",  font: bodyFont,  scaleX: 0.90, outlinePx: 0.0, cellH: 30)
let titleAtlas = bakeFontAtlas(name: "font_title", font: titleFont, scaleX: 0.84, outlinePx: 2.8, cellH: 50)

var out = """
/* Auto-generated clean-room PSZ UI SVG Skin & SIL OFL 1.1 Font Atlases.
 * Generated by tools/port/gen_psz_ui_skin.swift from port/ui_svg/ SVGs.
 * Zero proprietary assets. RLE-encoded ARGB8888 textures decoded once into SDL_Textures.
 */
#ifndef PSZ_UI_SKIN_H
#define PSZ_UI_SKIN_H

#include <SDL.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int16_t x, y, w, h, adv;
} PszHdGlyph;

"""

func emitRLEArray(_ name: String, w: Int, h: Int, data: [UInt32]) -> String {
    let rle = rleEncodeU32(data)
    var s = "#define PSZ_SKIN_\(name.uppercased())_W \(w)\n"
    s += "#define PSZ_SKIN_\(name.uppercased())_H \(h)\n"
    s += "#define PSZ_SKIN_\(name.uppercased())_RLE_LEN \(rle.count)\n"
    s += "static const uint32_t k_psz_skin_\(name)_rle[\(rle.count)] = {\n"
    for (idx, val) in rle.enumerated() {
        if idx % 10 == 0 { s += "  " }
        s += String(format: "0x%08xu", val)
        if idx + 1 < rle.count { s += "," }
        if idx % 10 == 9 || idx + 1 == rle.count { s += "\n" }
    }
    s += "};\n\n"
    return s
}

func emitGlyphTable(_ name: String, atlas: FontAtlas) -> String {
    var s = "#define PSZ_FONT_\(name.uppercased())_LINE_H \(atlas.lineH)\n"
    s += "static const PszHdGlyph k_psz_\(name)_glyphs[95] = {\n"
    for (i, g) in atlas.glyphs.enumerated() {
        if i % 4 == 0 { s += "  " }
        s += "{\(g.x),\(g.y),\(g.w),\(g.h),\(g.adv)}"
        if i + 1 < 95 { s += ", " }
        if i % 4 == 3 || i + 1 == 95 { s += "\n" }
    }
    s += "};\n\n"
    return s
}

var totalRleWords = 0
for sp in sprites {
    let px = rasterizeSVG(sp.file, width: sp.w, height: sp.h)
    let rle = rleEncodeU32(px)
    totalRleWords += rle.count
    out += emitRLEArray(sp.name, w: sp.w, h: sp.h, data: px)
    print("[SVG] \(sp.name) \(sp.w)x\(sp.h) -> \(rle.count) RLE words (\(String(format: "%.1f", Double(rle.count * 4) / 1024.0)) KiB)")
}

for atlas in [bodyAtlas, titleAtlas] {
    let rle = rleEncodeU32(atlas.pixels)
    totalRleWords += rle.count
    out += emitGlyphTable(atlas.name, atlas: atlas)
    out += emitRLEArray(atlas.name, w: atlas.width, h: atlas.height, data: atlas.pixels)
    print("[FONT] \(atlas.name) \(atlas.width)x\(atlas.height) -> \(rle.count) RLE words (\(String(format: "%.1f", Double(rle.count * 4) / 1024.0)) KiB)")
}

out += """
typedef struct {
    SDL_Renderer *ren;
    SDL_Texture *status_card;
    SDL_Texture *pb_orb;
    SDL_Texture *window_hdr;
    SDL_Texture *desc_box;
    SDL_Texture *section_banner;
    SDL_Texture *status_panel;
    SDL_Texture *sel_bar;
    SDL_Texture *start_tab;
    SDL_Texture *star_lv;
    SDL_Texture *arrow_l;
    SDL_Texture *arrow_r;
    SDL_Texture *font_body;
    SDL_Texture *font_title;
} PszUiSkin;

static PszUiSkin g_psz_ui_skin = { 0 };

static SDL_Texture *psz_skin_decode_tex(SDL_Renderer *ren, int w, int h,
                                        const uint32_t *rle, int rle_len) {
    size_t n = (size_t)w * (size_t)h;
    uint32_t *pix = (uint32_t *)malloc(n * sizeof(uint32_t));
    if (!pix) return NULL;
    size_t dst = 0;
    int i = 0;
    while (i < rle_len && dst < n) {
        uint32_t tag = rle[i++];
        if (tag & 0x80000000u) {
            uint32_t cnt = tag & 0x7fffffffu;
            uint32_t val = (i < rle_len) ? rle[i++] : 0u;
            while (cnt-- && dst < n) pix[dst++] = val;
        } else {
            uint32_t cnt = tag;
            while (cnt-- && i < rle_len && dst < n) pix[dst++] = rle[i++];
        }
    }
    while (dst < n) pix[dst++] = 0u;
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
    SDL_Texture *tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888,
                                         SDL_TEXTUREACCESS_STATIC, w, h);
    if (tex) {
        SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
        SDL_UpdateTexture(tex, NULL, pix, w * (int)sizeof(uint32_t));
    }
    free(pix);
    return tex;
}

static PszUiSkin *psz_ui_skin_get(SDL_Renderer *ren) {
    if (!ren) return NULL;
    if (g_psz_ui_skin.ren == ren && g_psz_ui_skin.status_card) return &g_psz_ui_skin;
    if (g_psz_ui_skin.ren && g_psz_ui_skin.ren != ren) {
        if (g_psz_ui_skin.status_card)    SDL_DestroyTexture(g_psz_ui_skin.status_card);
        if (g_psz_ui_skin.pb_orb)         SDL_DestroyTexture(g_psz_ui_skin.pb_orb);
        if (g_psz_ui_skin.window_hdr)     SDL_DestroyTexture(g_psz_ui_skin.window_hdr);
        if (g_psz_ui_skin.desc_box)       SDL_DestroyTexture(g_psz_ui_skin.desc_box);
        if (g_psz_ui_skin.section_banner) SDL_DestroyTexture(g_psz_ui_skin.section_banner);
        if (g_psz_ui_skin.status_panel)   SDL_DestroyTexture(g_psz_ui_skin.status_panel);
        if (g_psz_ui_skin.sel_bar)        SDL_DestroyTexture(g_psz_ui_skin.sel_bar);
        if (g_psz_ui_skin.start_tab)      SDL_DestroyTexture(g_psz_ui_skin.start_tab);
        if (g_psz_ui_skin.star_lv)        SDL_DestroyTexture(g_psz_ui_skin.star_lv);
        if (g_psz_ui_skin.arrow_l)        SDL_DestroyTexture(g_psz_ui_skin.arrow_l);
        if (g_psz_ui_skin.arrow_r)        SDL_DestroyTexture(g_psz_ui_skin.arrow_r);
        if (g_psz_ui_skin.font_body)      SDL_DestroyTexture(g_psz_ui_skin.font_body);
        if (g_psz_ui_skin.font_title)     SDL_DestroyTexture(g_psz_ui_skin.font_title);
        memset(&g_psz_ui_skin, 0, sizeof(g_psz_ui_skin));
    }
    g_psz_ui_skin.ren            = ren;
    g_psz_ui_skin.status_card    = psz_skin_decode_tex(ren, PSZ_SKIN_STATUS_CARD_W, PSZ_SKIN_STATUS_CARD_H, k_psz_skin_status_card_rle, PSZ_SKIN_STATUS_CARD_RLE_LEN);
    g_psz_ui_skin.pb_orb         = psz_skin_decode_tex(ren, PSZ_SKIN_PB_ORB_W, PSZ_SKIN_PB_ORB_H, k_psz_skin_pb_orb_rle, PSZ_SKIN_PB_ORB_RLE_LEN);
    g_psz_ui_skin.window_hdr     = psz_skin_decode_tex(ren, PSZ_SKIN_WINDOW_HDR_9SLICE_W, PSZ_SKIN_WINDOW_HDR_9SLICE_H, k_psz_skin_window_hdr_9slice_rle, PSZ_SKIN_WINDOW_HDR_9SLICE_RLE_LEN);
    g_psz_ui_skin.desc_box       = psz_skin_decode_tex(ren, PSZ_SKIN_DESC_BOX_9SLICE_W, PSZ_SKIN_DESC_BOX_9SLICE_H, k_psz_skin_desc_box_9slice_rle, PSZ_SKIN_DESC_BOX_9SLICE_RLE_LEN);
    g_psz_ui_skin.section_banner = psz_skin_decode_tex(ren, PSZ_SKIN_SECTION_BANNER_W, PSZ_SKIN_SECTION_BANNER_H, k_psz_skin_section_banner_rle, PSZ_SKIN_SECTION_BANNER_RLE_LEN);
    g_psz_ui_skin.status_panel   = psz_skin_decode_tex(ren, PSZ_SKIN_STATUS_PANEL_W, PSZ_SKIN_STATUS_PANEL_H, k_psz_skin_status_panel_rle, PSZ_SKIN_STATUS_PANEL_RLE_LEN);
    g_psz_ui_skin.sel_bar        = psz_skin_decode_tex(ren, PSZ_SKIN_SEL_BAR_W, PSZ_SKIN_SEL_BAR_H, k_psz_skin_sel_bar_rle, PSZ_SKIN_SEL_BAR_RLE_LEN);
    g_psz_ui_skin.start_tab      = psz_skin_decode_tex(ren, PSZ_SKIN_START_TAB_W, PSZ_SKIN_START_TAB_H, k_psz_skin_start_tab_rle, PSZ_SKIN_START_TAB_RLE_LEN);
    g_psz_ui_skin.star_lv        = psz_skin_decode_tex(ren, PSZ_SKIN_STAR_LV_W, PSZ_SKIN_STAR_LV_H, k_psz_skin_star_lv_rle, PSZ_SKIN_STAR_LV_RLE_LEN);
    g_psz_ui_skin.arrow_l        = psz_skin_decode_tex(ren, PSZ_SKIN_ARROW_L_W, PSZ_SKIN_ARROW_L_H, k_psz_skin_arrow_l_rle, PSZ_SKIN_ARROW_L_RLE_LEN);
    g_psz_ui_skin.arrow_r        = psz_skin_decode_tex(ren, PSZ_SKIN_ARROW_R_W, PSZ_SKIN_ARROW_R_H, k_psz_skin_arrow_r_rle, PSZ_SKIN_ARROW_R_RLE_LEN);
    g_psz_ui_skin.font_body      = psz_skin_decode_tex(ren, PSZ_SKIN_FONT_BODY_W, PSZ_SKIN_FONT_BODY_H, k_psz_skin_font_body_rle, PSZ_SKIN_FONT_BODY_RLE_LEN);
    g_psz_ui_skin.font_title     = psz_skin_decode_tex(ren, PSZ_SKIN_FONT_TITLE_W, PSZ_SKIN_FONT_TITLE_H, k_psz_skin_font_title_rle, PSZ_SKIN_FONT_TITLE_RLE_LEN);
    return &g_psz_ui_skin;
}

static void psz_skin_draw_9slice(SDL_Renderer *ren, SDL_Texture *tex,
                                 int tw, int th, int sl, int sr, int st, int sb,
                                 int x, int y, int w, int h,
                                 int dl, int dr, int dt, int db) {
    if (!tex || w <= 0 || h <= 0) return;
    if (dl + dr > w) { dl = w / 2; dr = w - dl; }
    if (dt + db > h) { dt = h / 2; db = h - dt; }
    int sx[4] = { 0, sl, tw - sr, tw };
    int sy[4] = { 0, st, th - sb, th };
    int dx[4] = { x, x + dl, x + w - dr, x + w };
    int dy[4] = { y, y + dt, y + h - db, y + h };
    for (int r = 0; r < 3; r++) {
        int sh = sy[r + 1] - sy[r], dh = dy[r + 1] - dy[r];
        if (sh <= 0 || dh <= 0) continue;
        for (int c = 0; c < 3; c++) {
            int sw = sx[c + 1] - sx[c], dw = dx[c + 1] - dx[c];
            if (sw <= 0 || dw <= 0) continue;
            SDL_Rect src = { sx[c], sy[r], sw, sh };
            SDL_Rect dst = { dx[c], dy[r], dw, dh };
            SDL_RenderCopy(ren, tex, &src, &dst);
        }
    }
}

static int psz_hd_text_width(int px_h, const char *txt) {
    if (!txt || !txt[0] || px_h <= 0) return 0;
    int total = 0;
    for (const char *p = txt; *p; p++) {
        unsigned char c = (unsigned char)*p;
        int idx = (c >= 32 && c <= 126) ? (c - 32) : ('?' - 32);
        total += k_psz_font_body_glyphs[idx].adv;
    }
    return (total * px_h + PSZ_FONT_FONT_BODY_LINE_H / 2) / PSZ_FONT_FONT_BODY_LINE_H;
}

static void psz_hd_draw_text(SDL_Renderer *ren, int x, int y, int px_h,
                             uint8_t r, uint8_t g, uint8_t b, uint8_t a, const char *txt) {
    if (!ren || !txt || !txt[0] || px_h <= 0) return;
    PszUiSkin *sk = psz_ui_skin_get(ren);
    if (!sk || !sk->font_body) return;
    SDL_SetTextureColorMod(sk->font_body, r, g, b);
    SDL_SetTextureAlphaMod(sk->font_body, a);
    int lh = PSZ_FONT_FONT_BODY_LINE_H;
    int acc = 0;
    for (const char *p = txt; *p; p++) {
        unsigned char c = (unsigned char)*p;
        int idx = (c >= 32 && c <= 126) ? (c - 32) : ('?' - 32);
        const PszHdGlyph *gl = &k_psz_font_body_glyphs[idx];
        int gx = x + (acc * px_h) / lh;
        int dw = (gl->w * px_h + lh / 2) / lh;
        if (c != ' ' && dw > 0) {
            SDL_Rect src = { gl->x, gl->y, gl->w, gl->h };
            SDL_Rect dst = { gx - (2 * px_h) / lh, y, dw, px_h };
            SDL_RenderCopy(ren, sk->font_body, &src, &dst);
        }
        acc += gl->adv;
    }
}

static int psz_hd_title_width(int px_h, const char *txt) {
    if (!txt || !txt[0] || px_h <= 0) return 0;
    int total = 0;
    for (const char *p = txt; *p; p++) {
        unsigned char c = (unsigned char)*p;
        int idx = (c >= 32 && c <= 126) ? (c - 32) : ('?' - 32);
        total += k_psz_font_title_glyphs[idx].adv;
    }
    return (total * px_h + PSZ_FONT_FONT_TITLE_LINE_H / 2) / PSZ_FONT_FONT_TITLE_LINE_H;
}

static void psz_hd_draw_title(SDL_Renderer *ren, int x, int y, int px_h,
                              uint8_t r, uint8_t g, uint8_t b, uint8_t a, const char *txt) {
    if (!ren || !txt || !txt[0] || px_h <= 0) return;
    PszUiSkin *sk = psz_ui_skin_get(ren);
    if (!sk || !sk->font_title) return;
    SDL_SetTextureColorMod(sk->font_title, r, g, b);
    SDL_SetTextureAlphaMod(sk->font_title, a);
    int lh = PSZ_FONT_FONT_TITLE_LINE_H;
    int acc = 0;
    for (const char *p = txt; *p; p++) {
        unsigned char c = (unsigned char)*p;
        int idx = (c >= 32 && c <= 126) ? (c - 32) : ('?' - 32);
        const PszHdGlyph *gl = &k_psz_font_title_glyphs[idx];
        int gx = x + (acc * px_h) / lh;
        int dw = (gl->w * px_h + lh / 2) / lh;
        if (c != ' ' && dw > 0) {
            SDL_Rect src = { gl->x, gl->y, gl->w, gl->h };
            SDL_Rect dst = { gx - (5 * px_h) / lh, y, dw, px_h };
            SDL_RenderCopy(ren, sk->font_title, &src, &dst);
        }
        acc += gl->adv;
    }
}

#endif /* PSZ_UI_SKIN_H */
"""

try out.write(to: outHeader, atomically: true, encoding: .utf8)
print("Wrote \(outHeader.path) (total RLE payload: \(String(format: "%.1f", Double(totalRleWords * 4) / 1024.0)) KiB)")
