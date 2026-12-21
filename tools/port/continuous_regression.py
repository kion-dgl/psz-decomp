#!/usr/bin/env python3
"""Continuous Regression, Deep Soak & Rotating-Seed Chaos Runner for Phantasy Star Zero.

Runs deterministic E2E regression stages alongside rotating-seed parallel Chaos Monkey
fuzzing across 30/60 FPS, capturing self-contained reproducer bundles on ANY failure
(WASM trap, crash, OOB, party/HUD invariant violation, timeout) and appending every
round to a persistent JSONL history ledger (`port/build/regression_history.jsonl`).

Modes:
  --quick            Fast ~60s gate: static gates + charcreate + soak + interactions +
                     bossmagic + v093 + inlineshop + facilities + 4 chaos agents (30/60 FPS).
  --full             Full 20-stage E2E suite + 16 parallel chaos agents (30/60 FPS).
  --loop             Run continuously until Ctrl-C (or --hours N / --rounds N), rotating
                     fresh random seeds every round and periodically re-running full E2E.
  --watch-git        In --loop mode, auto-rebuild whenever git HEAD changes and trigger
                     an immediate full E2E + soak validation round.
  --remote USER@HOST Run on a headless SSH test box (e.g. kion@192.168.10.211).

Examples:
  python3 tools/port/continuous_regression.py --quick
  python3 tools/port/continuous_regression.py --full --jobs 6
  python3 tools/port/continuous_regression.py --loop --hours 8 --jobs 6 --watch-git
  python3 tools/port/continuous_regression.py --remote kion@192.168.10.211 --loop --hours 12
"""
from __future__ import annotations

import argparse
import concurrent.futures
import datetime as dt
import json
import os
import secrets
import shlex
import shutil
import signal
import subprocess
import sys
import tempfile
import time
from dataclasses import dataclass
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]
BUILD_DIR = REPO_ROOT / "port" / "build"
HISTORY_PATH = BUILD_DIR / "regression_history.jsonl"
FAILURES_DIR = BUILD_DIR / "failures"

TRAP_PATTERNS = (
    "wasm_rt_trap",
    "WASM TRAP",
    "Segmentation fault",
    "Bus error",
    "Abort trap",
    "[VERIFY FAIL]",
)

QUICK_SUITES = (
    "soak",
    "interactions",
    "bossmagic",
    "v093",
    "inlineshop",
    "facilities",
)

_STOP_REQUESTED = False


def _on_signal(signum, _frame):
    global _STOP_REQUESTED
    _STOP_REQUESTED = True
    print(f"\n[continuous] Signal {signum} received — finishing current round cleanly...", flush=True)


@dataclass
class RunResult:
    name: str
    ok: bool
    elapsed: float
    summary: str
    cmd: list[str]
    log_text: str
    save_path: Path | None = None
    seed: int | None = None
    fps: int = 30
    failure_bundle: Path | None = None


def default_binary() -> Path:
    if sys.platform == "darwin":
        return BUILD_DIR / "psz-mac"
    if sys.platform.startswith("linux"):
        return BUILD_DIR / "psz-linux"
    return BUILD_DIR / "psz-win.exe"


def default_rom() -> Path | None:
    for p in (
        REPO_ROOT / "assets" / "psz-us.nds",
        REPO_ROOT.parent / "psz-decomp" / "assets" / "psz-us.nds",
    ):
        if p.is_file():
            return p
    return None


def git_head() -> str:
    try:
        out = subprocess.check_output(
            ["git", "rev-parse", "--short", "HEAD"],
            cwd=str(REPO_ROOT),
            stderr=subprocess.DEVNULL,
            text=True,
        ).strip()
        return out or "unknown"
    except Exception:
        return "unknown"


def check_traps(log_text: str) -> list[str]:
    hits = []
    for ln in log_text.splitlines():
        if any(pat in ln for pat in TRAP_PATTERNS):
            hits.append(ln.strip())
    return hits


def save_failure_bundle(res: RunResult, commit: str) -> Path:
    FAILURES_DIR.mkdir(parents=True, exist_ok=True)
    ts = dt.datetime.now(dt.timezone.utc).strftime("%Y%m%dT%H%M%SZ")
    tag = f"{ts}_{res.name}"
    if res.seed is not None:
        tag += f"_0x{res.seed:08x}_fps{res.fps}"
    bundle = FAILURES_DIR / tag
    bundle.mkdir(parents=True, exist_ok=True)

    (bundle / "failure.log").write_text(res.log_text, encoding="utf-8", errors="replace")
    saved_sav = None
    if res.save_path and res.save_path.is_file():
        saved_sav = bundle / "save.sav"
        shutil.copy2(res.save_path, saved_sav)

    repro_cmd = list(res.cmd)
    if saved_sav is not None:
        for i, tok in enumerate(repro_cmd):
            if tok == "--save-path" and i + 1 < len(repro_cmd):
                repro_cmd[i + 1] = str(saved_sav)
    repro_sh = (
        "#!/usr/bin/env bash\n"
        "set -euo pipefail\n"
        "export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy\n"
        + " ".join(shlex.quote(c) for c in repro_cmd)
        + "\n"
    )
    repro_path = bundle / "repro.sh"
    repro_path.write_text(repro_sh, encoding="utf-8")
    repro_path.chmod(0o755)

    meta = {
        "timestamp_utc": ts,
        "git_head": commit,
        "name": res.name,
        "seed": f"0x{res.seed:08x}" if res.seed is not None else None,
        "fps": res.fps,
        "elapsed_s": round(res.elapsed, 2),
        "summary": res.summary,
        "cmd": repro_cmd,
    }
    (bundle / "meta.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    res.failure_bundle = bundle
    return bundle


def run_static_gates() -> RunResult:
    t0 = time.monotonic()
    logs: list[str] = []
    checks = [
        ("audit_asm_policy", [sys.executable, str(REPO_ROOT / "tools" / "probes" / "audit_asm_policy.py")]),
        ("recomplauncher_sync", ["diff", "-u", str(REPO_ROOT / "recomplauncher.json"), str(REPO_ROOT / "port" / "recomplauncher.json")]),
    ]
    py_files = sorted(str(p) for p in (REPO_ROOT / "tools" / "port").glob("*.py"))
    if py_files:
        checks.append(("py_compile", [sys.executable, "-m", "py_compile", *py_files]))

    ok = True
    fail_msg = ""
    for label, cmd in checks:
        proc = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors="replace")
        logs.append(f"=== {label} (rc={proc.returncode}) ===\n{proc.stdout}")
        if proc.returncode != 0:
            ok = False
            fail_msg = f"{label} failed (rc={proc.returncode})"
            break
    elapsed = time.monotonic() - t0
    return RunResult(
        name="static_gates",
        ok=ok,
        elapsed=elapsed,
        summary="all static gates green" if ok else fail_msg,
        cmd=checks[0][1],
        log_text="\n".join(logs),
    )


def run_verify_binary(
    name: str,
    suite: str,
    binary: Path,
    rom: Path,
    save_path: Path,
    timeout_s: int,
    extra_args: list[str] | None = None,
    pass_marker: str | None = None,
    seed: int | None = None,
    fps: int = 30,
) -> RunResult:
    t0 = time.monotonic()
    cmd = [
        str(binary),
        "--rom", str(rom),
        "--verify", suite,
        "--save-path", str(save_path),
        "--timeout", str(timeout_s),
    ]
    if extra_args:
        cmd.extend(extra_args)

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
            timeout=timeout_s + 25,
            env=env,
        )
        out = proc.stdout
        rc = proc.returncode
    except subprocess.TimeoutExpired as exc:
        prev = exc.stdout if isinstance(exc.stdout, str) else (exc.stdout.decode("utf-8", "replace") if exc.stdout else "")
        out = prev + f"\n[CONTINUOUS TIMEOUT after {timeout_s}s]\n"
        rc = 124

    elapsed = time.monotonic() - t0
    traps = check_traps(out)
    ok = (rc == 0 and not traps and (pass_marker is None or pass_marker in out))
    if ok:
        marker_hits = [ln.strip() for ln in out.splitlines() if (pass_marker and pass_marker in ln) or "[VERIFY PASS]" in ln or "SUMMARY" in ln]
        summary = marker_hits[-1][:140] if marker_hits else f"PASS ({elapsed:.1f}s)"
    elif traps:
        summary = f"rc={rc}: {traps[0][:140]}"
    else:
        tail = [ln.strip() for ln in out.splitlines() if ln.strip()][-1:]
        summary = f"rc={rc}: {tail[0][:140] if tail else 'no output'}"

    return RunResult(
        name=name,
        ok=ok,
        elapsed=elapsed,
        summary=summary,
        cmd=cmd,
        log_text=out,
        save_path=save_path,
        seed=seed,
        fps=fps,
    )


def maybe_rebuild(binary: Path) -> bool:
    if sys.platform == "darwin":
        script = REPO_ROOT / "tools" / "port" / "build_mac.py"
    elif sys.platform.startswith("linux"):
        script = REPO_ROOT / "tools" / "port" / "build_linux.py"
    else:
        return binary.is_file()
    if not script.is_file():
        return binary.is_file()
    print(f"[continuous] Rebuilding via {script.name} --skip-data-gen ...", flush=True)
    proc = subprocess.run([sys.executable, str(script), "--skip-data-gen"], cwd=str(REPO_ROOT))
    return proc.returncode == 0 and binary.is_file()


def run_one_round(
    round_num: int,
    mode: str,
    binary: Path,
    rom: Path,
    jobs: int,
    chaos_seeds: int,
    chaos_frames: int,
    run_full_e2e: bool,
    commit: str,
) -> tuple[bool, dict]:
    t_round = time.monotonic()
    work_dir = Path(tempfile.mkdtemp(prefix=f"psz-cont-r{round_num}-"))
    results: list[RunResult] = []
    total_chaos_frames = 0

    try:
        # 1. Static gates
        g_res = run_static_gates()
        results.append(g_res)
        print(f"  [{'PASS' if g_res.ok else 'FAIL'}] {g_res.name:<18} ({g_res.elapsed:5.1f}s) {g_res.summary}", flush=True)
        if not g_res.ok:
            save_failure_bundle(g_res, commit)

        # 2. Fresh character creation baseline save (proves save pipeline from scratch)
        base_save = work_dir / "base.sav"
        cc_res = run_verify_binary(
            "charcreate", "charcreate", binary, rom, base_save, timeout_s=150
        )
        results.append(cc_res)
        print(f"  [{'PASS' if cc_res.ok else 'FAIL'}] {cc_res.name:<18} ({cc_res.elapsed:5.1f}s) {cc_res.summary}", flush=True)
        if not cc_res.ok:
            save_failure_bundle(cc_res, commit)
            return False, {
                "round": round_num,
                "mode": mode,
                "git_head": commit,
                "ok": False,
                "passed": sum(1 for r in results if r.ok),
                "total": len(results),
                "chaos_frames": 0,
                "elapsed_s": round(time.monotonic() - t_round, 2),
                "failures": [str(r.failure_bundle) for r in results if r.failure_bundle],
            }

        # 3. Optional full 20-stage E2E regression (via e2e_regression.py)
        if run_full_e2e:
            t_e2e = time.monotonic()
            e2e_cmd = [
                sys.executable,
                str(REPO_ROOT / "tools" / "port" / "e2e_regression.py"),
                "--rom", str(rom),
                "--bin", str(binary),
                "--jobs", str(jobs),
            ]
            proc = subprocess.run(
                e2e_cmd,
                stdout=subprocess.PIPE,
                stderr=subprocess.STDOUT,
                text=True,
                errors="replace",
            )
            e2e_res = RunResult(
                name="e2e_full",
                ok=(proc.returncode == 0),
                elapsed=time.monotonic() - t_e2e,
                summary="20-stage E2E + dialog golden PASS" if proc.returncode == 0 else f"e2e_regression rc={proc.returncode}",
                cmd=e2e_cmd,
                log_text=proc.stdout,
            )
            results.append(e2e_res)
            print(f"  [{'PASS' if e2e_res.ok else 'FAIL'}] {e2e_res.name:<18} ({e2e_res.elapsed:5.1f}s) {e2e_res.summary}", flush=True)
            if not e2e_res.ok:
                save_failure_bundle(e2e_res, commit)

        # 4. Deterministic high-signal suites + rotating-seed Chaos Monkey agents in parallel
        tasks = []
        if not run_full_e2e:
            for suite in QUICK_SUITES:
                sv = work_dir / f"{suite}.sav"
                shutil.copy2(base_save, sv)
                marker = "[VERIFY PASS] SOAK COMPLETE" if suite == "soak" else None
                tasks.append(lambda s=suite, p=sv, m=marker: run_verify_binary(s, s, binary, rom, p, timeout_s=240, pass_marker=m))

        # Generate fresh random seeds (first round includes deterministic anchor seed 0x50535A01)
        seeds: list[int] = []
        for idx in range(chaos_seeds):
            if round_num == 1 and idx == 0:
                seeds.append(0x50535A01)
            else:
                seeds.append(secrets.randbits(31) | 1)

        for idx, sd in enumerate(seeds):
            fps = 60 if (idx % 2 == 1) else 30
            sv = work_dir / f"chaos_{sd:08x}_fps{fps}.sav"
            shutil.copy2(base_save, sv)
            extra = ["--chaos-seed", f"0x{sd:08x}", "--chaos-frames", str(chaos_frames), "--fps", str(fps)]
            tasks.append(
                lambda sd=sd, fps=fps, p=sv, ex=extra: run_verify_binary(
                    f"chaos_{sd:08x}",
                    "chaos",
                    binary,
                    rom,
                    p,
                    timeout_s=max(180, chaos_frames // 10),
                    extra_args=ex,
                    pass_marker="[VERIFY PASS] CHAOS COMPLETE",
                    seed=sd,
                    fps=fps,
                )
            )
            total_chaos_frames += chaos_frames

        with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, jobs)) as pool:
            futs = [pool.submit(fn) for fn in tasks]
            for fut in concurrent.futures.as_completed(futs):
                r = fut.result()
                results.append(r)
                if not r.ok:
                    save_failure_bundle(r, commit)
                tag = "PASS" if r.ok else "FAIL"
                fps_note = f"@{r.fps}fps" if r.seed is not None else ""
                print(f"  [{tag}] {r.name:<18} {fps_note:<6} ({r.elapsed:5.1f}s) {r.summary}", flush=True)
                if r.failure_bundle:
                    print(f"         REPRO BUNDLE -> {r.failure_bundle / 'repro.sh'}", flush=True)

        all_ok = all(r.ok for r in results)
        record = {
            "timestamp_utc": dt.datetime.now(dt.timezone.utc).isoformat(timespec="seconds"),
            "round": round_num,
            "mode": mode,
            "git_head": commit,
            "ok": all_ok,
            "passed": sum(1 for r in results if r.ok),
            "total": len(results),
            "chaos_seeds": chaos_seeds,
            "chaos_frames": total_chaos_frames,
            "elapsed_s": round(time.monotonic() - t_round, 2),
            "failures": [str(r.failure_bundle) for r in results if r.failure_bundle],
        }
        return all_ok, record
    finally:
        shutil.rmtree(work_dir, ignore_errors=True)


def run_remote(args: argparse.Namespace) -> int:
    remote = args.remote
    remote_repo = args.remote_repo
    forwarded = ["python3", "tools/port/continuous_regression.py"]
    if args.quick:
        forwarded.append("--quick")
    if args.full:
        forwarded.append("--full")
    if args.loop:
        forwarded.append("--loop")
    if args.hours > 0:
        forwarded.extend(["--hours", str(args.hours)])
    if args.rounds > 0:
        forwarded.extend(["--rounds", str(args.rounds)])
    if args.jobs:
        forwarded.extend(["--jobs", str(args.jobs)])
    if args.seeds is not None:
        forwarded.extend(["--seeds", str(args.seeds)])
    if args.frames is not None:
        forwarded.extend(["--frames", str(args.frames)])
    if args.full_every:
        forwarded.extend(["--full-every", str(args.full_every)])
    if args.watch_git:
        forwarded.append("--watch-git")
    if args.rom and str(args.rom).startswith("/"):
        forwarded.extend(["--rom", str(args.rom)])

    shell_cmd = f"cd {shlex.quote(remote_repo)} && " + " ".join(shlex.quote(c) for c in forwarded)
    print(f"[continuous] Dispatching to {remote}: {shell_cmd}", flush=True)
    return subprocess.run(["ssh", remote, shell_cmd]).returncode


def main() -> int:
    ap = argparse.ArgumentParser(description="Continuous Regression & Rotating-Seed Chaos Runner for PSZ.")
    ap.add_argument("--rom", type=Path, default=default_rom(), help="Path to retail psz-us.nds ROM")
    ap.add_argument("--bin", type=Path, default=default_binary(), help="Path to compiled psz binary")
    ap.add_argument("--quick", action="store_true", help="Fast ~60s gate (high-signal suites + 4 chaos seeds)")
    ap.add_argument("--full", action="store_true", help="Full 20-stage E2E + 16 chaos seeds")
    ap.add_argument("--loop", action="store_true", help="Run continuously (until Ctrl-C, --hours, or --rounds)")
    ap.add_argument("--hours", type=float, default=0.0, help="Stop --loop cleanly after N hours")
    ap.add_argument("--rounds", type=int, default=0, help="Stop --loop cleanly after N rounds")
    ap.add_argument("--full-every", type=int, default=6, help="In --loop mode, run full 20-stage E2E every N rounds (default 6)")
    ap.add_argument("--jobs", type=int, default=4, help="Parallel worker count (default 4)")
    ap.add_argument("--seeds", type=int, default=None, help="Chaos seeds per round (default: 4 quick, 16 full, 8 loop)")
    ap.add_argument("--frames", type=int, default=None, help="Chaos frames per seed (default: 1800 quick, 3600 full/loop)")
    ap.add_argument("--watch-git", action="store_true", help="Rebuild automatically if git HEAD changes between rounds")
    ap.add_argument("--stop-on-fail", action="store_true", help="Exit immediately on first failure in --loop mode")
    ap.add_argument("--remote", type=str, default="", help="SSH destination (e.g. kion@192.168.10.211)")
    ap.add_argument("--remote-repo", type=str, default="~/psz-decomp", help="Remote repo path for --remote")
    args = ap.parse_args()

    if args.remote:
        return run_remote(args)

    if not args.rom or not args.rom.is_file():
        print("ERROR: Retail ROM not found. Pass --rom /path/to/psz-us.nds", file=sys.stderr)
        return 2
    if not args.bin.is_file():
        print(f"ERROR: Binary not found: {args.bin}. Build it first (e.g. python3 tools/port/build_mac.py).", file=sys.stderr)
        return 2

    if not (args.quick or args.full or args.loop):
        args.quick = True

    mode = "loop" if args.loop else ("full" if args.full else "quick")
    default_seeds = 4 if mode == "quick" else (16 if mode == "full" else 8)
    default_frames = 1800 if mode == "quick" else 3600
    chaos_seeds = args.seeds if args.seeds is not None else default_seeds
    chaos_frames = args.frames if args.frames is not None else default_frames

    signal.signal(signal.SIGINT, _on_signal)
    signal.signal(signal.SIGTERM, _on_signal)

    BUILD_DIR.mkdir(parents=True, exist_ok=True)
    t_start = time.monotonic()
    last_head = git_head()
    round_num = 0
    total_failures = 0
    cum_chaos_frames = 0

    print(f"=== PSZ Continuous Regression Harness (mode={mode}) ===", flush=True)
    print(f"Binary  : {args.bin}", flush=True)
    print(f"ROM     : {args.rom}", flush=True)
    print(f"HEAD    : {last_head}", flush=True)
    print(f"History : {HISTORY_PATH}", flush=True)
    print(f"Failures: {FAILURES_DIR}\n", flush=True)

    while not _STOP_REQUESTED:
        round_num += 1
        cur_head = git_head()
        head_changed = (cur_head != last_head)
        if head_changed and args.watch_git:
            print(f"\n[continuous] git HEAD changed {last_head} -> {cur_head}!", flush=True)
            if not maybe_rebuild(args.bin):
                print("[continuous] ERROR: rebuild failed; retrying next round.", flush=True)
                time.sleep(30)
                continue
            last_head = cur_head

        run_full_e2e = (
            mode == "full"
            or (mode == "loop" and (round_num == 1 or head_changed or (args.full_every > 0 and (round_num % args.full_every) == 0)))
        )

        print(f"--- Round {round_num} (HEAD={cur_head}, full_e2e={run_full_e2e}, chaos={chaos_seeds}x{chaos_frames}f) ---", flush=True)
        ok, record = run_one_round(
            round_num=round_num,
            mode=mode,
            binary=args.bin,
            rom=args.rom,
            jobs=args.jobs,
            chaos_seeds=chaos_seeds,
            chaos_frames=chaos_frames,
            run_full_e2e=run_full_e2e,
            commit=cur_head,
        )
        cum_chaos_frames += int(record.get("chaos_frames", 0))
        with HISTORY_PATH.open("a", encoding="utf-8") as hf:
            hf.write(json.dumps(record) + "\n")

        status_str = "PASS" if ok else "FAIL"
        print(
            f"=== Round {round_num} {status_str}: {record['passed']}/{record['total']} passed in {record['elapsed_s']}s "
            f"(cumulative chaos frames: {cum_chaos_frames:,}) ===\n",
            flush=True,
        )
        if not ok:
            total_failures += 1
            if not args.loop or args.stop_on_fail:
                return 1

        if not args.loop:
            break
        if args.rounds > 0 and round_num >= args.rounds:
            break
        if args.hours > 0 and (time.monotonic() - t_start) >= args.hours * 3600.0:
            break

    print(f"[continuous] Finished {round_num} round(s), {total_failures} failed round(s), {cum_chaos_frames:,} chaos frames.", flush=True)
    return 0 if total_failures == 0 else 1


if __name__ == "__main__":
    raise SystemExit(main())
