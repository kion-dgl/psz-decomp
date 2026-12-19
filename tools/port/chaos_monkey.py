#!/usr/bin/env python3
"""Multi-agent deterministic Chaos Monkey test runner for Phantasy Star Zero native port.

Fires N parallel chaos agents with distinct deterministic seeds across City Plaza,
Guild/Bank Hall + Inline Shops, Gurhacia Valley Field Combat, Reyburn Boss Arena,
and Start/Submenu/Map/Palette stress — asserting zero WASM traps, zero crashes,
zero invalid GameStates, and zero out-of-bounds player coordinates.

Supports both local execution and SSH offloading to a headless build/test host
(e.g. --remote kion@192.168.10.211).

Usage:
  python3 tools/port/chaos_monkey.py --rom assets/psz-us.nds --seeds 8 --frames 3600
  python3 tools/port/chaos_monkey.py --remote kion@192.168.10.211 --seeds 12 --frames 4800 --jobs 6
"""
from __future__ import annotations

import argparse
import concurrent.futures
import os
import shutil
import subprocess
import sys
import tempfile
import time
from dataclasses import dataclass
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]

TRAP_PATTERNS = (
    "wasm_rt_trap",
    "WASM TRAP",
    "Segmentation fault",
    "Bus error",
    "Abort trap",
    "[VERIFY FAIL]",
)


@dataclass
class SeedResult:
    seed: int
    fps: int
    ok: bool
    elapsed: float
    summary: str
    log_path: Path | None = None


def default_binary() -> Path:
    if sys.platform == "darwin":
        return REPO_ROOT / "port" / "build" / "psz-mac"
    if sys.platform.startswith("linux"):
        return REPO_ROOT / "port" / "build" / "psz-linux"
    return REPO_ROOT / "port" / "build" / "psz-win.exe"


def default_rom() -> Path | None:
    for p in (
        REPO_ROOT / "assets" / "psz-us.nds",
        REPO_ROOT.parent / "psz-decomp" / "assets" / "psz-us.nds",
    ):
        if p.is_file():
            return p
    return None


def run_seed(
    binary: Path,
    rom: Path,
    base_save: Path,
    work_dir: Path,
    seed: int,
    frames: int,
    fps: int,
    timeout_s: int,
) -> SeedResult:
    t0 = time.monotonic()
    save_copy = work_dir / f"chaos_{seed:08x}_fps{fps}.sav"
    shutil.copy2(base_save, save_copy)
    log_path = work_dir / f"chaos_{seed:08x}_fps{fps}.log"
    cmd = [
        str(binary),
        "--rom", str(rom),
        "--verify", "chaos",
        "--chaos-seed", f"0x{seed:08x}",
        "--chaos-frames", str(frames),
        "--fps", str(fps),
        "--save-path", str(save_copy),
        "--timeout", str(timeout_s),
    ]
    env = os.environ.copy()
    env.setdefault("SDL_VIDEODRIVER", "dummy")
    env.setdefault("SDL_AUDIODRIVER", "dummy")
    try:
        proc = subprocess.run(
            cmd,
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            text=True,
            errors="replace",
            timeout=timeout_s + 20,
            env=env,
        )
        out = proc.stdout
        rc = proc.returncode
    except subprocess.TimeoutExpired as e:
        out = (e.stdout or "") + f"\n[CHAOS TIMEOUT after {timeout_s}s]\n"
        rc = 124
    log_path.write_text(out, encoding="utf-8")
    elapsed = time.monotonic() - t0

    hits = [ln.strip() for ln in out.splitlines() if any(p in ln for p in TRAP_PATTERNS)]
    passed = (rc == 0 and not hits and "[VERIFY PASS] CHAOS COMPLETE" in out)
    if passed:
        summary = f"survived {frames} frames @ {fps}fps (0 traps, 0 OOB)"
    elif hits:
        summary = f"rc={rc}: {hits[0][:140]}"
    else:
        tail = [ln.strip() for ln in out.splitlines() if ln.strip()][-1:]
        summary = f"rc={rc}: {tail[0][:140] if tail else 'missing CHAOS COMPLETE pass marker'}"
    return SeedResult(seed=seed, fps=fps, ok=passed, elapsed=elapsed, summary=summary, log_path=log_path)


def run_remote(args: argparse.Namespace) -> int:
    remote = args.remote
    remote_repo = args.remote_repo
    remote_rom = args.remote_rom
    cmd = (
        f"export PATH=\"/opt/homebrew/opt/llvm/bin:/opt/homebrew/bin:$PATH\" && "
        f"cd {remote_repo} && "
        f"python3 tools/port/chaos_monkey.py "
        f"--rom {remote_rom} "
        f"--seeds {args.seeds} --base-seed 0x{args.base_seed:08x} "
        f"--frames {args.frames} --jobs {args.jobs} --timeout {args.timeout}"
        + (" --mix-fps" if args.mix_fps else "")
        + (" --keep-tmp" if args.keep_tmp else "")
    )
    print(f"=== Offloading Chaos Monkey to {remote}:{remote_repo} ===")
    return subprocess.run(["ssh", remote, cmd]).returncode


def main() -> int:
    ap = argparse.ArgumentParser(description="Multi-agent deterministic Chaos Monkey runner for PSZ.")
    ap.add_argument("--rom", type=Path, default=default_rom(), help="Path to retail psz-us.nds ROM")
    ap.add_argument("--bin", type=Path, default=default_binary(), help="Path to compiled psz binary")
    ap.add_argument("--seeds", type=int, default=8, help="Number of deterministic chaos seeds to run (default: 8)")
    ap.add_argument("--base-seed", type=lambda s: int(s, 0), default=0x50535A01, help="Starting hex/int seed")
    ap.add_argument("--frames", type=int, default=3600, help="Frames per chaos agent (default: 3600)")
    ap.add_argument("--jobs", type=int, default=4, help="Parallel chaos worker count")
    ap.add_argument("--timeout", type=int, default=240, help="Per-agent timeout seconds")
    ap.add_argument("--mix-fps", action="store_true", help="Alternate 30 FPS and 60 FPS across seeds")
    ap.add_argument("--keep-tmp", action="store_true", help="Keep temporary work directory on success")
    ap.add_argument("--remote", type=str, default="", help="SSH host to offload chaos run to (e.g. kion@192.168.10.211)")
    ap.add_argument("--remote-repo", type=str, default="~/Projects/psz-test-runner", help="Remote repo checkout path")
    ap.add_argument("--remote-rom", type=str, default="~/Projects/psz-decomp/assets/psz-us.nds", help="Remote retail ROM path")
    args = ap.parse_args()

    if args.remote:
        return run_remote(args)

    if not args.rom or not args.rom.is_file():
        print("ERROR: Retail ROM not found. Pass --rom /path/to/psz-us.nds", file=sys.stderr)
        return 2
    if not args.bin.is_file():
        print(f"ERROR: Binary not found: {args.bin}. Build it first.", file=sys.stderr)
        return 2

    work_dir = Path(tempfile.mkdtemp(prefix="psz-chaos-"))
    base_save = work_dir / "chaos_base.sav"
    t0 = time.monotonic()

    print("=== PSZ Multi-Agent Chaos Monkey ===")
    print(f"Binary : {args.bin}")
    print(f"ROM    : {args.rom}")
    print(f"Seeds  : {args.seeds} (base=0x{args.base_seed:08x}), {args.frames} frames/agent, jobs={args.jobs}")
    print(f"Workdir: {work_dir}\n")

    # Bootstrap a clean base save once via --verify charcreate
    boot_log = work_dir / "charcreate_boot.log"
    env = os.environ.copy()
    env.setdefault("SDL_VIDEODRIVER", "dummy")
    env.setdefault("SDL_AUDIODRIVER", "dummy")
    r_boot = subprocess.run(
        [str(args.bin), "--rom", str(args.rom), "--verify", "charcreate", "--save-path", str(base_save), "--timeout", "180"],
        stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors="replace", timeout=200, env=env,
    )
    boot_log.write_text(r_boot.stdout, encoding="utf-8")
    if r_boot.returncode != 0 or not base_save.is_file():
        print(f"[FAIL] Could not create base save for chaos run (rc={r_boot.returncode}); see {boot_log}")
        return 1

    tasks = []
    for idx in range(args.seeds):
        seed = (args.base_seed + idx * 0x9E3779B9) & 0xFFFFFFFF
        if seed == 0:
            seed = 1
        fps = 60 if (args.mix_fps and (idx % 2 == 1)) else 30
        tasks.append((seed, fps))

    results: list[SeedResult] = []
    try:
        with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
            futs = [
                pool.submit(run_seed, args.bin, args.rom, base_save, work_dir, seed, args.frames, fps, args.timeout)
                for seed, fps in tasks
            ]
            for fut in concurrent.futures.as_completed(futs):
                sr = fut.result()
                results.append(sr)
                tag = "PASS" if sr.ok else "FAIL"
                print(f"[{tag}] seed=0x{sr.seed:08x} ({sr.fps}fps, {sr.elapsed:5.1f}s) {sr.summary}")
                if not sr.ok and sr.log_path:
                    print(f"       repro: {args.bin} --rom {args.rom} --verify chaos --chaos-seed 0x{sr.seed:08x} --chaos-frames {args.frames} --fps {sr.fps}")
                    print(f"       log  : {sr.log_path}")

        passed = sum(1 for r in results if r.ok)
        elapsed = time.monotonic() - t0
        total_frames = sum(args.frames for r in results if r.ok)
        print(f"\n=== Chaos Summary: {passed}/{len(results)} agents passed ({total_frames:,} frames) in {elapsed:.1f}s ===")
        if passed != len(results):
            print(f"Failing logs preserved at: {work_dir}")
            return 1
        return 0
    finally:
        if not args.keep_tmp and all(r.ok for r in results) and len(results) == len(tasks):
            shutil.rmtree(work_dir, ignore_errors=True)


if __name__ == "__main__":
    raise SystemExit(main())
