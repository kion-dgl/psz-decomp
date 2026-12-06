#!/usr/bin/env python3
"""One-step Phantasy Star Zero (USA / NTR-C24E) ROM Asset Extractor CLI.

Invokes the native pure-C extractor built into the desktop host binary (`psz-mac`,
`psz-linux`, or `psz-win.exe`) to extract ALL retail game assets from a user-supplied
`Phantasy Star 0 (USA).nds` ROM into standard workable formats:

  - textures/ (.png)  3D textures (BTX0/TEX0), 2D UI (NCGR/NCLR/NSCR), portraits (NTFT/NTFP), font (NFTR)
  - models/   (.glb)  glTF 2.0 3D models (NSBMD) with embedded PNG textures and BCA0 animations
  - audio/    (.ogg)  Vocal streams (STRM), synthesized BGM (SSEQ), and sound effects (SWAR/SWAV)
  - movies/   (.mpv)  Actimagine Mobiclip (.mods) cutscenes transcoded to MPEG-1 video (.mpv)
  - manifest.json     ROM fingerprint and extracted asset inventory

Example:
  python3 tools/port/extract_assets.py --rom "/path/to/Phantasy Star 0 (USA).nds" --out ./extracted --verify
"""
from __future__ import annotations

import argparse
import os
import platform
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]


def find_host_binary() -> Path | None:
    sysname = platform.system()
    if sysname == "Darwin":
        candidates = [REPO / "port" / "build" / "psz-mac"]
    elif sysname == "Windows":
        candidates = [REPO / "port" / "build" / "win" / "psz-win.exe", REPO / "port" / "build" / "psz-win.exe"]
    else:
        candidates = [REPO / "port" / "build" / "linux" / "psz-linux", REPO / "port" / "build" / "psz-linux"]
    for c in candidates:
        if c.is_file():
            return c
    return None


def main() -> int:
    ap = argparse.ArgumentParser(description="Extract all GLB, PNG, OGG, and MPV assets from a legal PSZ (USA) .nds ROM.")
    ap.add_argument("--rom", required=True, help="Path to your legal Phantasy Star 0 (USA).nds ROM")
    ap.add_argument("--out", required=True, help="Destination directory for extracted assets (GLB/PNG/OGG/MPV)")
    ap.add_argument("--fast", action="store_true", help="Faster audio preview mode (shorter BGM clips, fewer stage stems)")
    ap.add_argument("--only", choices=["png", "glb", "ogg", "mpv"], help="Extract only one asset format")
    ap.add_argument("--verify", action="store_true", help="Run verify_extracted_assets.py after extraction")
    ap.add_argument("--binary", help="Optional path to prebuilt psz-mac / psz-linux / psz-win.exe")
    args = ap.parse_args()

    rom = Path(args.rom).expanduser().resolve()
    if not rom.is_file():
        print(f"ERROR: ROM not found: {rom}", file=sys.stderr)
        return 1

    out_dir = Path(args.out).expanduser().resolve()
    out_dir.mkdir(parents=True, exist_ok=True)

    host_bin = Path(args.binary).expanduser().resolve() if args.binary else find_host_binary()
    if not host_bin or not host_bin.is_file():
        print("ERROR: Native host binary not found. Build it first with tools/port/build_mac.py (or build_linux.py / build_win.py).", file=sys.stderr)
        return 1

    cmd = [str(host_bin), "--rom", str(rom), "--extract-assets", "--extract-dir", str(out_dir)]
    if args.fast:
        cmd.append("--extract-fast")
    if args.only:
        cmd += ["--extract-only", args.only]

    print(f"[extract_assets] Running: {' '.join(cmd)}")
    rc = subprocess.call(cmd)
    if rc != 0:
        print(f"ERROR: Asset extraction exited with code {rc}", file=sys.stderr)
        return rc

    if args.verify:
        verifier = REPO / "tools" / "port" / "verify_extracted_assets.py"
        vcmd = [sys.executable, str(verifier), str(out_dir)]
        if args.only and args.only != "mpv":
            vcmd.append("--allow-no-movies")
        print(f"[extract_assets] Verifying extracted bundle...")
        return subprocess.call(vcmd)

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
