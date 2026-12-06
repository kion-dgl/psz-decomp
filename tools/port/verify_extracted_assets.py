#!/usr/bin/env python3
"""Automated verifier for Phantasy Star Zero extracted asset bundles (GLB, PNG, OGG, MPV).

Validates every extracted file structurally (and via ffmpeg/ffprobe when available):
  - manifest.json: schema, version, game_code, counts
  - textures/**/*.png: PNG signature, IHDR dimensions, CRC32 on every chunk, zlib IDAT inflate
  - models/**/*.glb: glTF 2.0 binary header, JSON chunk, BIN chunk bounds, embedded PNG textures
  - audio/**/*.ogg: OggS magic + page structure + CRC32 on EVERY file, plus ffmpeg decode verification
  - movies/**/*.mpv: MPEG-1 sequence header (00 00 01 B3) + ffmpeg full decode on EVERY file
"""
from __future__ import annotations

import argparse
import json
import os
import shutil
import struct
import subprocess
import sys
import zlib
from pathlib import Path


def _ogg_crc32_table() -> list[int]:
    tbl = []
    for i in range(256):
        r = i << 24
        for _ in range(8):
            r = ((r << 1) ^ 0x04C11DB7) & 0xFFFFFFFF if (r & 0x80000000) else ((r << 1) & 0xFFFFFFFF)
        tbl.append(r)
    return tbl


OGG_CRC_TABLE = _ogg_crc32_table()


def ogg_crc32(data: bytes) -> int:
    c = 0
    for b in data:
        c = ((c << 8) ^ OGG_CRC_TABLE[((c >> 24) ^ b) & 0xFF]) & 0xFFFFFFFF
    return c


def verify_png(path: Path) -> str | None:
    try:
        data = path.read_bytes()
        if len(data) < 33 or data[:8] != b"\x89PNG\r\n\x1a\n":
            return "invalid PNG signature"
        pos = 8
        w = h = 0
        idat = bytearray()
        saw_iend = False
        while pos + 12 <= len(data):
            clen = struct.unpack_from(">I", data, pos)[0]
            ctype = data[pos + 4 : pos + 8]
            cdata = data[pos + 8 : pos + 8 + clen]
            if pos + 12 + clen > len(data):
                return f"truncated chunk {ctype!r}"
            crc_got = struct.unpack_from(">I", data, pos + 8 + clen)[0]
            crc_exp = zlib.crc32(ctype + cdata) & 0xFFFFFFFF
            if crc_got != crc_exp:
                return f"CRC mismatch in {ctype!r}"
            if ctype == b"IHDR":
                w, h, bd, ct = struct.unpack_from(">IIBB", cdata, 0)
                if w <= 0 or h <= 0 or bd != 8:
                    return f"bad IHDR {w}x{h} bd={bd}"
            elif ctype == b"IDAT":
                idat.extend(cdata)
            elif ctype == b"IEND":
                saw_iend = True
                break
            pos += 12 + clen
        if not saw_iend or w == 0 or h == 0:
            return "missing IHDR/IEND"
        raw = zlib.decompress(bytes(idat))
        expected = h * (1 + w * 4)
        if len(raw) != expected:
            return f"IDAT inflated {len(raw)} != expected {expected}"
        return None
    except Exception as e:
        return str(e)


def verify_glb(path: Path) -> tuple[str | None, int, int, int]:
    try:
        data = path.read_bytes()
        if len(data) < 20:
            return "too small", 0, 0, 0
        magic, ver, length = struct.unpack_from("<III", data, 0)
        if magic != 0x46546C67 or ver != 2 or length != len(data):
            return f"bad GLB header magic={magic:#x} ver={ver} len={length}/{len(data)}", 0, 0, 0
        jlen, jtype = struct.unpack_from("<II", data, 12)
        if jtype != 0x4E4F534A or 20 + jlen > len(data):
            return "invalid JSON chunk", 0, 0, 0
        j = json.loads(data[20 : 20 + jlen].decode("utf-8"))
        if j.get("asset", {}).get("version") != "2.0":
            return "glTF asset.version != 2.0", 0, 0, 0
        bin_off = 20 + jlen
        bin_data = b""
        if bin_off < len(data):
            if bin_off + 8 > len(data):
                return "truncated BIN chunk header", 0, 0, 0
            blen, btype = struct.unpack_from("<II", data, bin_off)
            if btype != 0x004E4942 or bin_off + 8 + blen > len(data):
                return "invalid BIN chunk", 0, 0, 0
            bin_data = data[bin_off + 8 : bin_off + 8 + blen]
        elif j.get("buffers"):
            return "buffers declared without BIN chunk", 0, 0, 0
        for bv in j.get("bufferViews", []):
            off = bv.get("byteOffset", 0)
            ln = bv["byteLength"]
            if off < 0 or ln < 0 or off + ln > len(bin_data):
                return f"bufferView out of bounds ({off}+{ln} > {len(bin_data)})", 0, 0, 0
        for img in j.get("images", []):
            bv = j["bufferViews"][img["bufferView"]]
            off = bv.get("byteOffset", 0)
            png = bin_data[off : off + bv["byteLength"]]
            if png[:8] != b"\x89PNG\r\n\x1a\n":
                return "bad embedded PNG image", 0, 0, 0
        return None, len(j.get("meshes", [])), len(j.get("textures", [])), len(j.get("animations", []))
    except Exception as e:
        return str(e), 0, 0, 0


def verify_ogg_structure(path: Path) -> str | None:
    try:
        data = path.read_bytes()
        if len(data) < 28 or data[:4] != b"OggS":
            return "missing OggS magic"
        pos = 0
        pages = 0
        saw_bos = False
        saw_eos = False
        while pos < len(data):
            if pos + 27 > len(data) or data[pos : pos + 4] != b"OggS":
                return f"bad OggS page at offset {pos}"
            ver = data[pos + 4]
            htype = data[pos + 5]
            if ver != 0:
                return f"unexpected Ogg version {ver}"
            if htype & 0x02:
                saw_bos = True
            if htype & 0x04:
                saw_eos = True
            nseg = data[pos + 26]
            if pos + 27 + nseg > len(data):
                return "truncated segment table"
            body_len = sum(data[pos + 27 : pos + 27 + nseg])
            page_len = 27 + nseg + body_len
            if pos + page_len > len(data):
                return "truncated Ogg page body"
            page = bytearray(data[pos : pos + page_len])
            crc_got = struct.unpack_from("<I", page, 22)[0]
            page[22:26] = b"\x00\x00\x00\x00"
            crc_exp = ogg_crc32(bytes(page))
            if crc_got != crc_exp:
                return f"Ogg page {pages} CRC32 mismatch ({crc_got:#x} != {crc_exp:#x})"
            pages += 1
            pos += page_len
        if pages < 2 or not saw_bos or not saw_eos:
            return f"incomplete Ogg stream (pages={pages} bos={saw_bos} eos={saw_eos})"
        return None
    except Exception as e:
        return str(e)


def ffmpeg_decode_check(path: Path) -> str | None:
    r = subprocess.run(
        ["ffmpeg", "-v", "error", "-i", str(path), "-f", "null", "-"],
        capture_output=True,
        text=True,
    )
    if r.returncode != 0 or r.stderr.strip():
        return f"ffmpeg rc={r.returncode}: {r.stderr.strip()[:200]}"
    return None


def main() -> int:
    ap = argparse.ArgumentParser(description="Verify extracted Phantasy Star Zero assets.")
    ap.add_argument("asset_dir", help="Path to extracted asset directory containing manifest.json")
    ap.add_argument("--full-ffmpeg", action="store_true", help="Decode every OGG via ffmpeg (slower)")
    ap.add_argument("--allow-no-movies", action="store_true", help="Allow 0 MPVs if ffmpeg was absent during extraction")
    args = ap.parse_args()

    root = Path(args.asset_dir)
    if not root.is_dir():
        print(f"ERROR: Directory not found: {root}", file=sys.stderr)
        return 1

    has_ffmpeg = shutil.which("ffmpeg") is not None
    failures: list[str] = []

    # 1. manifest.json
    mpath = root / "manifest.json"
    if not mpath.is_file():
        failures.append("manifest.json missing")
    else:
        try:
            m = json.loads(mpath.read_text(encoding="utf-8"))
            print(f"manifest.json: version={m.get('version')} game_code={m.get('game_code')} counts={m.get('counts')}")
            if m.get("game_code") != "C24E":
                failures.append(f"manifest game_code != C24E ({m.get('game_code')})")
        except Exception as e:
            failures.append(f"manifest.json parse error: {e}")

    # 2. PNG verification
    png_files = sorted((root / "textures").rglob("*.png")) if (root / "textures").is_dir() else []
    png_errs = []
    for p in png_files:
        err = verify_png(p)
        if err:
            png_errs.append((p.relative_to(root), err))
    print(f"PNG: {len(png_files)} verified, {len(png_errs)} errors")
    for rel, err in png_errs[:10]:
        print(f"  PNG ERR: {rel}: {err}")
    if png_errs:
        failures.append(f"{len(png_errs)} invalid PNG files")

    # 3. GLB verification
    glb_files = sorted((root / "models").rglob("*.glb")) if (root / "models").is_dir() else []
    glb_errs = []
    tot_meshes = tot_tex = tot_anims = 0
    for p in glb_files:
        err, nm, nt, na = verify_glb(p)
        if err:
            glb_errs.append((p.relative_to(root), err))
        else:
            tot_meshes += nm
            tot_tex += nt
            tot_anims += na
    print(f"GLB: {len(glb_files)} verified, {len(glb_errs)} errors (meshes={tot_meshes}, textures={tot_tex}, anims={tot_anims})")
    for rel, err in glb_errs[:10]:
        print(f"  GLB ERR: {rel}: {err}")
    if glb_errs:
        failures.append(f"{len(glb_errs)} invalid GLB files")

    # 4. OGG verification
    ogg_files = sorted((root / "audio").rglob("*.ogg")) if (root / "audio").is_dir() else []
    ogg_errs = []
    for p in ogg_files:
        err = verify_ogg_structure(p)
        if err:
            ogg_errs.append((p.relative_to(root), err))
    ff_checked = 0
    if has_ffmpeg and ogg_files:
        if args.full_ffmpeg:
            to_decode = ogg_files
        else:
            # Decode ALL streams, ALL top-level BGM, plus sampled stage BGM and SFX
            to_decode = []
            for p in ogg_files:
                rel = p.relative_to(root).as_posix()
                if rel.startswith("audio/strm/") or (rel.startswith("audio/bgm/") and rel.count("/") == 2):
                    to_decode.append(p)
            step = max(1, len(ogg_files) // 40)
            to_decode.extend(ogg_files[::step])
            to_decode = sorted(set(to_decode))
        for p in to_decode:
            err = ffmpeg_decode_check(p)
            ff_checked += 1
            if err:
                ogg_errs.append((p.relative_to(root), err))
    print(f"OGG: {len(ogg_files)} structurally verified ({ff_checked} ffmpeg-decoded), {len(ogg_errs)} errors")
    for rel, err in ogg_errs[:10]:
        print(f"  OGG ERR: {rel}: {err}")
    if ogg_errs:
        failures.append(f"{len(ogg_errs)} invalid OGG files")

    # 5. MPV verification
    mpv_files = sorted((root / "movies").rglob("*.mpv")) if (root / "movies").is_dir() else []
    mpv_errs = []
    for p in mpv_files:
        hdr = p.read_bytes()[:4]
        if hdr != b"\x00\x00\x01\xb3":
            mpv_errs.append((p.relative_to(root), f"bad MPEG-1 sequence header {hdr.hex()}"))
            continue
        if has_ffmpeg:
            err = ffmpeg_decode_check(p)
            if err:
                mpv_errs.append((p.relative_to(root), err))
    print(f"MPV: {len(mpv_files)} verified, {len(mpv_errs)} errors")
    for rel, err in mpv_errs[:10]:
        print(f"  MPV ERR: {rel}: {err}")
    if mpv_errs:
        failures.append(f"{len(mpv_errs)} invalid MPV files")
    elif len(mpv_files) == 0 and not args.allow_no_movies and has_ffmpeg:
        failures.append("0 MPV files extracted even though ffmpeg is available")

    total_files = len(png_files) + len(glb_files) + len(ogg_files) + len(mpv_files)
    if failures:
        print(f"FAIL ({total_files} files checked): " + "; ".join(failures), file=sys.stderr)
        return 1
    print(f"ALL CHECKS PASSED ({total_files} extracted assets, 0 errors!)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
