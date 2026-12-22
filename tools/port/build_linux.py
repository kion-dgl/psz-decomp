#!/usr/bin/env python3
"""Build and package a portable Linux x64 release of Phantasy Star Zero.

Intended to run on Ubuntu 22.04 (glibc 2.35 for Steam Deck, Ubuntu 22.04+, Arch,
Fedora, Bazzite) with clang/gcc + libsdl2-dev + libssl-dev + wabt wasm2c runtime.

Output:
  - port/build/psz-linux
  - port/dist/psz-decomp-v<version>-linux-x64.tar.gz containing:
      psz-linux, recomplauncher.json, README.txt
"""
import argparse
import concurrent.futures
import os
import pathlib
import shutil
import subprocess
import sys
import tarfile
import time

REPO = pathlib.Path(__file__).resolve().parents[2]
W2C_DIR = REPO / "port" / "build" / "w2c"
LINUX_OBJ_DIR = REPO / "port" / "build" / "linux_obj"
BUILD_BIN = REPO / "port" / "build" / "psz-linux"
DIST_DIR = REPO / "port" / "dist"
STAGE_DIR = DIST_DIR / "linux-x64"
MANIFEST = REPO / "recomplauncher.json"

README_TEXT = """Phantasy Star Zero — Native Linux x64 Port
==========================================

Quick Start (Bring Your Own Legal ROM)
--------------------------------------
1. Run ./psz-linux (or install via RecompLauncher on PC / Steam Deck).
2. Select your legally obtained retail dump of:
     Phantasy Star 0 (USA).nds   (Nintendo DS game code: C24E)
   Zero Nintendo DS BIOS files are needed.

Optional Flags
--------------
  --rom <path>                   Explicit path to Phantasy Star 0 (USA).nds
  --data <dir>                   Override data directory (saves, settings, logs)
  --layout vertical|horizontal   Dual-screen layout (toggle live: F2)
  --scale <1..4>                 Internal 3D resolution scale (cycle live: F6)
  --fps 30|60                    60 FPS interpolated or 30 FPS classic (toggle: F7)
  --renderer auto|vulkan|opengl|software  3D GPU backend (also in F1 Setup)
  --volume <0..100>              Master audio volume percentage
  --mute                         Start muted (toggle live: M)
  --fullscreen / --windowed      Toggle fullscreen (F11)

Controls
--------
  D-Pad           Arrow Keys / Gamepad D-Pad or Left Stick
  A / B / X / Y   Z / X / S / A (or Gamepad Face Buttons)
  L / R           Q / W / Gamepad Shoulders
  Start / Select  Enter / Right Shift
  Touchscreen     Left Mouse Click & Drag on the Bottom Screen
  Layout / Res    F2 (Layout), F6 (1x..4x 3D), F7 (60/30 FPS), M (Mute), F11 (Fullscreen)
"""


def find_wabt_rt(wabt_dir_arg):
    cands = []
    if wabt_dir_arg:
        p = pathlib.Path(wabt_dir_arg)
        cands += [p / "share" / "wabt" / "wasm2c", p / "wasm2c", p]
    if os.environ.get("WABT_RT_DIR"):
        cands.append(pathlib.Path(os.environ["WABT_RT_DIR"]))
    for c in cands:
        if (c / "wasm-rt-impl.c").is_file():
            return c
    raise FileNotFoundError(f"Could not find wasm-rt-impl.c in {cands}; pass --wabt-rt-dir")


def main():
    ap = argparse.ArgumentParser(description="Build & package native Linux x64 psz-linux")
    ap.add_argument("--version", default="0.4.0", help="Release version")
    ap.add_argument("--wabt-rt-dir", required=True, help="Directory containing wasm-rt.h & wasm-rt-impl.c")
    ap.add_argument("--cc", default=os.environ.get("CC", "clang"), help="C compiler (default: clang)")
    ap.add_argument("--workers", type=int, default=max(1, min(10, os.cpu_count() or 8)))
    args = ap.parse_args()
    version = args.version.lstrip("v")

    wabt_rt = find_wabt_rt(args.wabt_rt_dir)
    wabt_inc = wabt_rt if (wabt_rt / "wasm-rt.h").is_file() else wabt_rt.parents[2] / "include"

    LINUX_OBJ_DIR.mkdir(parents=True, exist_ok=True)
    sdl_cflags = subprocess.check_output(["pkg-config", "--cflags", "sdl2"], text=True).split()
    sdl_libs = subprocess.check_output(["pkg-config", "--libs", "sdl2"], text=True).split()

    rl_ach_dir = REPO / "port" / "third_party" / "rl_achievements"
    rl_ach_srcs = (
        [rl_ach_dir / "src" / "rl_achievements.c", rl_ach_dir / "third_party" / "cjson" / "cJSON.c"]
        + sorted((rl_ach_dir / "third_party" / "rcheevos" / "src" / "runtime").glob("*.c"))
        + sorted((rl_ach_dir / "third_party" / "rcheevos" / "src" / "util").glob("*.c"))
    )
    rl_ach_inc = [
        f"-I{rl_ach_dir / 'include'}",
        f"-I{rl_ach_dir / 'third_party' / 'cjson'}",
        f"-I{rl_ach_dir / 'third_party' / 'rcheevos' / 'include'}",
        f"-I{rl_ach_dir / 'third_party' / 'rcheevos' / 'src'}",
        "-DRC_DISABLE_LUA",
    ]

    from story_base import embed_story_base
    embed_story_base(REPO, W2C_DIR)
    c_units = sorted(W2C_DIR.glob("psz_game*.c")) + [
        wabt_rt / "wasm-rt-impl.c",
        wabt_rt / "wasm-rt-mem-impl.c",
        REPO / "port" / "host_mac" / "host_mac.c",
        REPO / "port" / "host_mac" / "gpu" / "psz_gpu_vk.c",
        REPO / "port" / "host_mac" / "gpu" / "psz_gpu_gl.c",
        REPO / "port" / "host_linux" / "host_linux_dialog.c",
        REPO / "port" / "host_linux" / "host_linux_ws.c",
    ] + rl_ach_srcs

    def compile_one(cf: pathlib.Path):
        co = LINUX_OBJ_DIR / (cf.stem + ".o")
        extra = list(sdl_cflags) if cf.name in ("host_mac.c", "host_linux_dialog.c", "psz_gpu_gl.c") else []
        if cf.name in ("host_mac.c", "host_linux_ws.c") or rl_ach_dir in cf.parents:
            extra.extend(rl_ach_inc)
        if cf.name == "wasm-rt-impl.c":
            extra.append("-DWASM_RT_TRAP_HANDLER=psz_trap_handler")
        if cf.name == "host_mac.c" or cf.parent.name == "gpu":
            opt = "-O3"
        elif cf.name.startswith("psz_game"):
            opt = "-O1"
        else:
            opt = "-O2"
        r = subprocess.run([
            args.cc, "-c", opt,
            f"-I{wabt_inc}", f"-I{wabt_rt}", f"-I{W2C_DIR}",
            f"-I{REPO / 'port' / 'host_mac'}",
            "-Wno-unused-variable", "-Wno-unused-function", "-Wno-parentheses-equality",
            *extra, str(cf), "-o", str(co),
        ], capture_output=True, text=True)
        return (cf.name, r.returncode, co, r.stderr.strip()[-1200:])

    t0 = time.time()
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.workers) as ex:
        res = list(ex.map(compile_one, c_units))
    fails = [(n, err) for n, rc, _, err in res if rc != 0]
    if fails:
        for n, err in fails:
            print(f"[ERROR] linux compile {n}:\n{err}", file=sys.stderr)
        sys.exit(1)
    print(f"[OK] Compiled {len(res)} Linux x64 units in {time.time() - t0:.1f}s")

    objs = [str(co) for _, _, co, _ in res]
    BUILD_BIN.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run([
        args.cc, "-O2",
        *objs, *sdl_libs,
        "-lssl", "-lcrypto", "-lpthread", "-lm", "-ldl",
        "-o", str(BUILD_BIN),
    ], check=True)
    os.chmod(BUILD_BIN, 0o755)
    print(f"[OK] Linked {BUILD_BIN} ({BUILD_BIN.stat().st_size / (1024*1024):.2f} MiB)")

    if STAGE_DIR.exists():
        shutil.rmtree(STAGE_DIR)
    STAGE_DIR.mkdir(parents=True, exist_ok=True)
    shutil.copy2(BUILD_BIN, STAGE_DIR / "psz-linux")
    os.chmod(STAGE_DIR / "psz-linux", 0o755)
    shutil.copy2(MANIFEST, STAGE_DIR / "recomplauncher.json")
    (STAGE_DIR / "README.txt").write_text(README_TEXT, encoding="utf-8")

    out_tar = DIST_DIR / f"psz-decomp-v{version}-linux-x64.tar.gz"
    if out_tar.exists():
        out_tar.unlink()
    with tarfile.open(out_tar, "w:gz") as tf:
        for p in sorted(STAGE_DIR.iterdir()):
            if p.is_file():
                tf.add(p, arcname=p.name)

    print(f"[OK] Packaged Linux x64 release -> {out_tar} ({out_tar.stat().st_size / (1024*1024):.2f} MiB)")
    for p in sorted(STAGE_DIR.iterdir()):
        print(f"  {p.name:28s} {p.stat().st_size / (1024*1024):6.2f} MiB")


if __name__ == "__main__":
    main()
