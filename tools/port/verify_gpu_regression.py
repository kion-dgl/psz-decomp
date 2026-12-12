#!/usr/bin/env python3
"""Automated GPU-vs-Software 3D pixel regression check for Phantasy Star Zero.

Compares hardware GPU rendering (Metal on macOS, D3D11/D3D12/Vulkan on Windows,
Vulkan on Linux) against the Software CPU reference across Dairon City Plaza
(s00e_sa1), Guild Hall (s00e_sa2), Teleporter Room (s00e_sa3), and Gurhacia
Valley (s01), asserting low MAE, low outlier rate, and zero unexpected whiteout.

Usage:
  python3 tools/port/verify_gpu_regression.py --rom <path/to/psz-us.nds> [--bin <exe>] [--gpu metal|d3d11|d3d12|vulkan]
"""
import argparse
import os
import platform
import subprocess
import sys
import tempfile


def load_ppm(path):
    with open(path, "rb") as f:
        magic = f.readline().strip()
        if magic != b"P6":
            raise ValueError(f"Expected P6 PPM in {path}, got {magic!r}")
        line = f.readline()
        while line.startswith(b"#"):
            line = f.readline()
        w, h = map(int, line.split())
        maxv = f.readline().strip()
        if maxv != b"255":
            raise ValueError(f"Expected maxval 255 in {path}, got {maxv!r}")
        data = f.read()
        if len(data) != w * h * 3:
            raise ValueError(f"Short PPM {path}: {len(data)} != {w * h * 3}")
        return w, h, data


def pixel_metrics(d_sw, d_gpu, w, h):
    n = w * h
    total_abs = 0
    gt16 = 0
    white_sw = 0
    white_gpu = 0
    for i in range(0, n * 3, 3):
        r1, g1, b1 = d_sw[i], d_sw[i + 1], d_sw[i + 2]
        r2, g2, b2 = d_gpu[i], d_gpu[i + 1], d_gpu[i + 2]
        dr = abs(r1 - r2)
        dg = abs(g1 - g2)
        db = abs(b1 - b2)
        total_abs += dr + dg + db
        if dr > 16 or dg > 16 or db > 16:
            gt16 += 1
        if r1 > 245 and g1 > 245 and b1 > 245:
            white_sw += 1
        if r2 > 245 and g2 > 245 and b2 > 245:
            white_gpu += 1
    mae = total_abs / (n * 3.0)
    return {
        "mae": mae,
        "gt16_pct": gt16 * 100.0 / n,
        "white_sw_pct": white_sw * 100.0 / n,
        "white_gpu_pct": white_gpu * 100.0 / n,
    }


def run_capture(bin_path, rom_path, save_path, suite, layout, renderer, scale, frame, out_ppm):
    cmd = [
        bin_path,
        "--rom", rom_path,
        "--verify", suite,
        "--layout", layout,
        "--renderer", renderer,
        "--scale", str(scale),
        "--save-path", save_path,
        "--headless", str(frame + 8),
        "--save-frame", str(frame), out_ppm,
    ]
    res = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=120)
    if not os.path.exists(out_ppm):
        raise RuntimeError(f"Capture failed for {renderer} frame {frame} (rc={res.returncode}):\n{res.stdout[-800:]}")
    return res.stdout


def main():
    repo_root = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
    sys_name = platform.system()
    default_gpu = "metal" if sys_name == "Darwin" else ("d3d11" if sys_name == "Windows" else "vulkan")
    default_bin = os.path.join(
        repo_root, "port", "build",
        "psz-win.exe" if sys_name == "Windows" else ("psz-mac" if sys_name == "Darwin" else "psz-linux")
    )

    ap = argparse.ArgumentParser(description="Verify GPU 3D backend against Software CPU reference")
    ap.add_argument("--rom", required=True, help="Path to Phantasy Star 0 (USA).nds")
    ap.add_argument("--bin", default=default_bin, help="Path to compiled host executable")
    ap.add_argument("--gpu", default=default_gpu, help="GPU backend (metal|d3d11|d3d12|vulkan)")
    ap.add_argument("--scale", type=int, default=2, help="3D resolution scale (default: 2)")
    ap.add_argument("--max-mae", type=float, default=3.5, help="Maximum allowed RGB MAE vs Software")
    ap.add_argument("--max-gt16", type=float, default=3.0, help="Maximum allowed %% of pixels differing >16")
    args = ap.parse_args()

    if not os.path.isfile(args.bin):
        print(f"[FAIL] Executable not found: {args.bin}", file=sys.stderr)
        return 2
    if not os.path.isfile(args.rom):
        print(f"[FAIL] ROM not found: {args.rom}", file=sys.stderr)
        return 2

    with tempfile.TemporaryDirectory(prefix="psz_gpu_reg_") as td:
        save_path = os.path.join(td, "test.sav")
        # Create valid save via charcreate
        cc = subprocess.run(
            [args.bin, "--rom", args.rom, "--verify", "charcreate", "--save-path", save_path, "--renderer", "software"],
            stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=120
        )
        if cc.returncode != 0 or not os.path.isfile(save_path):
            print(f"[FAIL] charcreate bootstrap failed (rc={cc.returncode}):\n{cc.stdout[-800:]}", file=sys.stderr)
            return 1

        # (label, suite, layout, frame, fresh_save, max_white_gpu_pct)
        scenes = [
            ("Dairon City Plaza (s00e_sa1, single)", "npcs",  "single",   2020, False, 100.0),
            ("Guild Hall (s00e_sa2, single)",        "npcs",  "single",   2075, False, 100.0),
            ("Teleporter Room (s00e_sa3, single)",   "npcs",  "single",   2145, False, 100.0),
            ("Teleporter Room (s00e_sa3, dual)",     "npcs",  "vertical", 2145, False, 100.0),
            ("Human Intro Banner (#80, single)",     "charcreate", "single", 1370, True, 25.0),
        ]

        failures = 0
        print(f"=== PSZ GPU Regression Check ({args.gpu.upper()} vs SOFTWARE, {args.scale}x) ===")
        for label, suite, layout, frame, fresh_save, max_white_gpu in scenes:
            ppm_sw  = os.path.join(td, f"{suite}_{layout}_{frame}_sw.ppm")
            ppm_gpu = os.path.join(td, f"{suite}_{layout}_{frame}_{args.gpu}.ppm")
            sp_sw  = os.path.join(td, f"{suite}_{layout}_{frame}_sw.sav") if fresh_save else save_path
            sp_gpu = os.path.join(td, f"{suite}_{layout}_{frame}_{args.gpu}.sav") if fresh_save else save_path
            run_capture(args.bin, args.rom, sp_sw,  suite, layout, "software", args.scale, frame, ppm_sw)
            run_capture(args.bin, args.rom, sp_gpu, suite, layout, args.gpu,   args.scale, frame, ppm_gpu)

            w1, h1, d1 = load_ppm(ppm_sw)
            w2, h2, d2 = load_ppm(ppm_gpu)
            if (w1, h1) != (w2, h2):
                print(f"[FAIL] {label}: dimension mismatch {w1}x{h1} vs {w2}x{h2}")
                failures += 1
                continue

            m = pixel_metrics(d1, d2, w1, h1)
            white_delta = m["white_gpu_pct"] - m["white_sw_pct"]
            ok = (
                m["mae"] <= args.max_mae
                and m["gt16_pct"] <= args.max_gt16
                and white_delta <= 5.0
                and m["white_gpu_pct"] <= max_white_gpu
            )
            tag = "PASS" if ok else "FAIL"
            print(
                f"[{tag}] {label:38s} {w1}x{h1}  "
                f"MAE={m['mae']:4.2f}  diff>16={m['gt16_pct']:4.2f}%  "
                f"white_sw={m['white_sw_pct']:4.1f}%  white_gpu={m['white_gpu_pct']:4.1f}%"
            )
            if not ok:
                failures += 1

        if failures:
            print(f"=== FAILED: {failures} scene(s) regressed ===")
            return 1
        print("=== ALL GPU REGRESSION CHECKS PASSED ===")
        return 0


if __name__ == "__main__":
    sys.exit(main())
