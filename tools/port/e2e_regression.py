#!/usr/bin/env python3
"""Complete end-to-end regression suite for Phantasy Star Zero native port.

Drives the real compiled game binary headless against a local retail ROM copy
in an isolated temporary directory (never touches user saves or the ROM):

  1. gates       : ASM policy audit, recomplauncher.json sync, binary --self-test
  2. charcreate  : Brand-new character creation from 100% blank save (ov014 -> ov011
                   Race/Class -> Appearance -> Name Keyboard -> Save -> Opening -> City)
                   + immediate reboot check (bootcheck) proving save persistence
  3. facilities  : All 10 ov012 City Facilities (Guild, Trunks, Bank, Shops, Collectors)
  4. npcs        : All 3 Dairon City zones + all 9 City NPC scripts across 5 story chapters
                   with per-scenario dialog hash verification
  5. events      : All ~170+ ov017 VN story/side/ending/tutorial events across Human/Newman/CAST
                   + ov006 Credits -> ending.zbb with per-scenario dialog hash verification
  6. story       : All 13 Story Quests (3 races + Ch4-7) + all 6 story bosses
  7. side        : All 15 offline Side Missions + all 7 Free Fields
  8. tower       : Eternal Tower (0F, 1F, 10F Mother, 50F, 100F, 101F Heaven's Mother)
  9. netplay     : 2-player online netplay (local dev_relay.py + Host & Guest through
                   ov013 Multi-Play Lobby into Dairon City ov004 synced together)
 10. audio_fps60 : DS SDAT audio loading (all 7 archives) + 60 FPS midpoint swaps

Clean-room golden manifest (`tools/port/e2e_golden.json`) stores ONLY event keys,
dialog line counts, and SHA-256 digests — zero retail text is ever committed.

Usage:
  python3 tools/port/e2e_regression.py --rom ../psz-decomp/assets/psz-us.nds
  python3 tools/port/e2e_regression.py --rom ../psz-decomp/assets/psz-us.nds --update-golden
  python3 tools/port/e2e_regression.py --rom ../psz-decomp/assets/psz-us.nds --only charcreate,npcs,netplay
"""
from __future__ import annotations

import argparse
import concurrent.futures
import hashlib
import json
import os
import re
import shutil
import socket
import subprocess
import sys
import tempfile
import time
from dataclasses import dataclass, field
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]
GOLDEN_PATH = REPO_ROOT / "tools" / "port" / "e2e_golden.json"

TRAP_PATTERNS = (
    "wasm_rt_trap",
    "WASM TRAP",
    "Segmentation fault",
    "Bus error",
    "Abort trap",
    "[VERIFY FAIL]",
)

RE_EV_START = re.compile(r"\[VERIFY EVENT START\]\s+(\S+)\s+\(id=(-?\d+)\)")
RE_EV_END = re.compile(r"\[VERIFY EVENT END\]\s+(\S+)\s+\(id=(-?\d+)\)")
RE_DIALOG = re.compile(r"\[(VERIFY DIALOG|VERIFY CHOICE)\]\s+(.*)")
RE_GX_SWAPS = re.compile(r"gx_swaps=(\d+)")
RE_AUDIO_MIX = re.compile(r"mix=(\d+)")


@dataclass
class StageResult:
    name: str
    ok: bool
    elapsed: float
    summary: str
    log_path: Path | None = None
    dialogs: dict[str, dict] = field(default_factory=dict)
    errors: list[str] = field(default_factory=list)


def default_binary() -> Path:
    if sys.platform == "darwin":
        return REPO_ROOT / "port" / "build" / "psz-mac"
    if sys.platform.startswith("linux"):
        return REPO_ROOT / "port" / "build" / "psz-linux"
    return REPO_ROOT / "port" / "build" / "psz-win.exe"


def default_rom() -> Path | None:
    candidates = [
        REPO_ROOT / "assets" / "psz-us.nds",
        REPO_ROOT.parent / "psz-decomp" / "assets" / "psz-us.nds",
    ]
    for p in candidates:
        if p.is_file():
            return p
    return None


def find_free_port() -> int:
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
        s.bind(("127.0.0.1", 0))
        return int(s.getsockname()[1])


def check_traps(log_text: str) -> list[str]:
    hits = []
    for line in log_text.splitlines():
        for pat in TRAP_PATTERNS:
            if pat in line:
                hits.append(line.strip())
                break
    return hits


def parse_dialogs(suite_prefix: str, log_text: str) -> dict[str, dict]:
    """Extract clean-room {lines, sha256} per event scenario from verify logs."""
    out: dict[str, dict] = {}
    cur_key: str | None = None
    cur_lines: list[str] = []

    def flush():
        nonlocal cur_key, cur_lines
        if cur_key is None:
            return
        digest = hashlib.sha256("\n".join(cur_lines).encode("utf-8")).hexdigest()
        key = f"{suite_prefix}:{cur_key}"
        # Disambiguate if the exact same script runs more than once in a suite
        if key in out:
            n = 2
            while f"{key}#{n}" in out:
                n += 1
            key = f"{key}#{n}"
        out[key] = {"lines": len(cur_lines), "sha256": digest}
        cur_key = None
        cur_lines = []

    for line in log_text.splitlines():
        m_start = RE_EV_START.search(line)
        if m_start:
            flush()
            cur_key = f"{m_start.group(1)}@{m_start.group(2)}"
            cur_lines = []
            continue
        m_end = RE_EV_END.search(line)
        if m_end:
            flush()
            continue
        m_dlg = RE_DIALOG.search(line)
        if m_dlg:
            entry = f"{m_dlg.group(1)}|{m_dlg.group(2)}"
            if cur_key is not None:
                cur_lines.append(entry)
            else:
                # Opening cutscene / standalone dialog outside explicit event brackets
                cur_key = "__intro__"
                cur_lines = [entry]
    flush()
    return out


def run_cmd(cmd: list[str], log_path: Path, timeout_s: int, cwd: Path = REPO_ROOT) -> tuple[int, str, float]:
    t0 = time.monotonic()
    try:
        proc = subprocess.run(
            cmd,
            cwd=str(cwd),
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            timeout=timeout_s,
            errors="replace",
        )
        out = proc.stdout or ""
        rc = proc.returncode
    except subprocess.TimeoutExpired as exc:
        out = (exc.stdout or "") if isinstance(exc.stdout, str) else ""
        out += f"\n[E2E TIMEOUT] Process exceeded {timeout_s}s\n"
        rc = 124
    log_path.write_text(out, encoding="utf-8", errors="replace")
    return rc, out, time.monotonic() - t0


def stage_gates(binary: Path, work_dir: Path) -> StageResult:
    t0 = time.monotonic()
    errors: list[str] = []
    log_lines: list[str] = []

    # 1. ASM policy audit
    p1 = subprocess.run(
        [sys.executable, str(REPO_ROOT / "tools" / "probes" / "audit_asm_policy.py")],
        cwd=str(REPO_ROOT),
        capture_output=True,
        text=True,
    )
    log_lines.append(f"=== audit_asm_policy (rc={p1.returncode}) ===\n{p1.stdout}{p1.stderr}")
    if p1.returncode != 0:
        errors.append("audit_asm_policy.py failed")

    # 2. recomplauncher.json sync & basic schema check
    root_manifest = REPO_ROOT / "recomplauncher.json"
    port_manifest = REPO_ROOT / "port" / "recomplauncher.json"
    try:
        m1 = json.loads(root_manifest.read_text(encoding="utf-8"))
        m2 = json.loads(port_manifest.read_text(encoding="utf-8"))
        if m1 != m2:
            errors.append("recomplauncher.json and port/recomplauncher.json differ")
        if m1.get("format") != 1:
            errors.append(f"recomplauncher.json format != 1 ({m1.get('format')})")
    except Exception as exc:
        errors.append(f"recomplauncher.json parse error: {exc}")

    # 3. Binary --self-test
    p3 = subprocess.run([str(binary), "--self-test"], cwd=str(REPO_ROOT), capture_output=True, text=True, timeout=30)
    log_lines.append(f"=== --self-test (rc={p3.returncode}) ===\n{p3.stdout}{p3.stderr}")
    if p3.returncode != 0:
        errors.append(f"{binary.name} --self-test exited {p3.returncode}")

    log_path = work_dir / "gates.log"
    log_path.write_text("\n".join(log_lines), encoding="utf-8")
    return StageResult(
        name="gates",
        ok=len(errors) == 0,
        elapsed=time.monotonic() - t0,
        summary="asm policy + manifest + --self-test" if not errors else "; ".join(errors),
        log_path=log_path,
        errors=errors,
    )


def stage_charcreate(binary: Path, rom: Path, work_dir: Path, base_save: Path) -> StageResult:
    t0 = time.monotonic()
    if base_save.exists():
        base_save.unlink()
    cc_log = work_dir / "charcreate.log"
    rc1, out1, _ = run_cmd(
        [str(binary), "--rom", str(rom), "--verify", "charcreate", "--save-path", str(base_save), "--timeout", "180"],
        cc_log,
        timeout_s=200,
    )
    errors = check_traps(out1)
    if rc1 != 0:
        errors.append(f"charcreate exited rc={rc1}")
    if "[VERIFY PASS] CHARCREATE COMPLETE" not in out1:
        errors.append("missing CHARCREATE COMPLETE pass marker")
    if not base_save.is_file() or base_save.stat().st_size == 0:
        errors.append("save file was not created/persisted on disk")

    dialogs = parse_dialogs("charcreate", out1)

    # Immediately reboot against the freshly created save to verify persistence & clean reload!
    if not errors:
        bc_log = work_dir / "bootcheck.log"
        rc2, out2, _ = run_cmd(
            [str(binary), "--rom", str(rom), "--verify", "bootcheck", "--save-path", str(base_save), "--timeout", "120"],
            bc_log,
            timeout_s=140,
        )
        errors.extend(check_traps(out2))
        if rc2 != 0:
            errors.append(f"bootcheck exited rc={rc2}")
        if "[VERIFY PASS] BOOTCHECK" not in out2:
            errors.append("missing BOOTCHECK pass marker")

    sz = base_save.stat().st_size if base_save.is_file() else 0
    dlg_lines = sum(v["lines"] for v in dialogs.values())
    return StageResult(
        name="charcreate",
        ok=len(errors) == 0,
        elapsed=time.monotonic() - t0,
        summary=f"created {sz}B save + reloaded cleanly ({dlg_lines} intro dialog lines)" if not errors else errors[0],
        log_path=cc_log,
        dialogs=dialogs,
        errors=errors,
    )


def stage_charcreate_all(binary: Path, rom: Path, work_dir: Path) -> StageResult:
    """Exhaustive 60 FPS + 2x HD + live audio sweep of ALL 14 playable classes across
    all 3 races (Human/CAST/Newman), all 6 appearance sliders, voice previews,
    back-out transitions (Page 0<->GS3, Page 1<->0, Page 2<->1, Page 3<->2), and keyboard."""
    save_path = work_dir / "save_charcreate_all.sav"
    if save_path.exists():
        save_path.unlink()
    log_path = work_dir / "charcreate_all.log"
    rc, out, elapsed = run_cmd(
        [
            str(binary),
            "--rom",
            str(rom),
            "--verify",
            "charcreate_all",
            "--fps",
            "60",
            "--scale",
            "2",
            "--save-path",
            str(save_path),
            "--timeout",
            "240",
        ],
        log_path,
        timeout_s=260,
    )
    errors = check_traps(out)
    if rc != 0:
        errors.append(f"charcreate_all exited rc={rc}")
    if "[VERIFY PASS] CHARCREATE_ALL COMPLETE" not in out:
        errors.append("missing CHARCREATE_ALL COMPLETE pass marker")
    cls_ok = out.count("[VERIFY PASS] CharCreate class #")
    if cls_ok < 14:
        errors.append(f"expected 14 classes verified, saw {cls_ok}")
    m_mix = RE_AUDIO_MIX.search(out)
    mix_n = int(m_mix.group(1)) if m_mix else 0
    if mix_n < 100000:
        errors.append(f"expected live audio mixing >= 100000 samples, saw {mix_n}")
    return StageResult(
        name="charcreate_all",
        ok=len(errors) == 0,
        elapsed=elapsed,
        summary=f"all {cls_ok}/14 classes + sliders/voices/back-outs/60fps OK (mix={mix_n})" if not errors else errors[0],
        log_path=log_path,
        errors=errors,
    )


def stage_charcreate_races(binary: Path, rom: Path, work_dir: Path) -> StageResult:
    """Create brand-new characters from blank saves for CAST (race 1) and Newman (race 2),
    verify each race's unique Opening Story Prologue dialog hashes, and verify clean reload."""
    t0 = time.monotonic()
    errors: list[str] = []
    dialogs: dict[str, dict] = {}
    last_log: Path | None = None
    for verify_arg, label in (("charcreate_race1", "cast"), ("charcreate_race2", "newman")):
        sp = work_dir / f"save_{label}.sav"
        if sp.exists():
            sp.unlink()
        lp = work_dir / f"charcreate_{label}.log"
        last_log = lp
        rc, out, _ = run_cmd(
            [str(binary), "--rom", str(rom), "--verify", verify_arg, "--save-path", str(sp), "--timeout", "180"],
            lp,
            timeout_s=200,
        )
        errors.extend([f"{label}: {e}" for e in check_traps(out)])
        if rc != 0:
            errors.append(f"{label} exited rc={rc}")
        if "[VERIFY PASS] CHARCREATE COMPLETE" not in out:
            errors.append(f"{label} missing CHARCREATE COMPLETE marker")
        if not sp.is_file() or sp.stat().st_size == 0:
            errors.append(f"{label} save file not persisted")
        dialogs.update(parse_dialogs(f"charcreate_{label}", out))

        if not errors:
            bclp = work_dir / f"bootcheck_{label}.log"
            rc2, out2, _ = run_cmd(
                [str(binary), "--rom", str(rom), "--verify", "bootcheck", "--save-path", str(sp), "--timeout", "120"],
                bclp,
                timeout_s=140,
            )
            errors.extend([f"{label}_reload: {e}" for e in check_traps(out2)])
            if rc2 != 0 or "[VERIFY PASS] BOOTCHECK" not in out2:
                errors.append(f"{label} bootcheck reload failed (rc={rc2})")

    dlg_lines = sum(v["lines"] for v in dialogs.values())
    return StageResult(
        name="charcreate_races",
        ok=len(errors) == 0,
        elapsed=time.monotonic() - t0,
        summary=f"CAST + Newman created, prologues verified ({dlg_lines} lines) & reloaded cleanly" if not errors else errors[0],
        log_path=last_log,
        dialogs=dialogs,
        errors=errors,
    )


def stage_verify_suite(
    name: str,
    verify_arg: str,
    binary: Path,
    rom: Path,
    work_dir: Path,
    base_save: Path,
    timeout_s: int,
    capture_dialogs: bool = False,
) -> StageResult:
    save_copy = work_dir / f"save_{name}.sav"
    shutil.copy2(base_save, save_copy)
    log_path = work_dir / f"{name}.log"
    rc, out, elapsed = run_cmd(
        [
            str(binary),
            "--rom",
            str(rom),
            "--verify",
            verify_arg,
            "--save-path",
            str(save_copy),
            "--timeout",
            str(timeout_s),
        ],
        log_path,
        timeout_s=timeout_s + 20,
    )
    errors = check_traps(out)
    if rc != 0:
        errors.append(f"{name} exited rc={rc}")

    dialogs = parse_dialogs(name, out) if capture_dialogs else {}

    # Build concise summary from [VERIFY SUMMARY] line if present
    summary = "OK"
    for line in reversed(out.splitlines()):
        if "[VERIFY SUMMARY]" in line or "[VERIFY PASS]" in line:
            summary = line.split("]", 1)[-1].strip()
            break
    if verify_arg == "facilities":
        for req in ("seq=12", "seq=13", "seq=22"):
            if f"[audio] BGM start: sdat=sound/sound_data_bgm.sdat {req}" not in out:
                errors.append(f"facilities missing live BGM trigger: {req}")
    elif verify_arg == "story":
        for req in ("sdat=sound/sound_data_bgm_stage01.sdat", "sdat=sound/sound_data_bgm_stage02.sdat",
                    "sdat=sound/sound_data_bgm.sdat seq=15"):
            if f"[audio] BGM start: {req}" not in out:
                errors.append(f"story missing live BGM trigger: {req}")

    if capture_dialogs:
        total_lines = sum(v["lines"] for v in dialogs.values())
        summary = f"{summary} ({len(dialogs)} scenarios, {total_lines} dialog lines)"

    return StageResult(
        name=name,
        ok=len(errors) == 0,
        elapsed=elapsed,
        summary=summary if not errors else errors[0],
        log_path=log_path,
        dialogs=dialogs,
        errors=errors,
    )


def stage_netplay(binary: Path, rom: Path, work_dir: Path, base_save: Path) -> StageResult:
    t0 = time.monotonic()
    port = find_free_port()
    server_url = f"ws://127.0.0.1:{port}"
    relay_log = work_dir / "netplay_relay.log"
    host_log = work_dir / "netplay_host.log"
    guest_log = work_dir / "netplay_guest.log"

    host_save = work_dir / "save_netplay_host.sav"
    guest_save = work_dir / "save_netplay_guest.sav"
    shutil.copy2(base_save, host_save)
    shutil.copy2(base_save, guest_save)

    relay_f = relay_log.open("w", encoding="utf-8")
    relay = subprocess.Popen(
        [sys.executable, str(REPO_ROOT / "server" / "dev_relay.py"), "--host", "127.0.0.1", "--port", str(port)],
        cwd=str(REPO_ROOT),
        stdout=relay_f,
        stderr=subprocess.STDOUT,
    )
    errors: list[str] = []
    try:
        # Wait for relay socket to start listening
        deadline = time.monotonic() + 5.0
        ready = False
        while time.monotonic() < deadline:
            try:
                with socket.create_connection(("127.0.0.1", port), timeout=0.2):
                    ready = True
                    break
            except OSError:
                time.sleep(0.05)
        if not ready:
            errors.append(f"dev_relay.py failed to listen on port {port}")
            return StageResult("netplay", False, time.monotonic() - t0, errors[0], relay_log, errors=errors)

        host_f = host_log.open("w", encoding="utf-8")
        guest_f = guest_log.open("w", encoding="utf-8")
        p_host = subprocess.Popen(
            [
                str(binary),
                "--rom",
                str(rom),
                "--verify",
                "netplay_host",
                "--save-path",
                str(host_save),
                "--server",
                server_url,
                "--timeout",
                "120",
            ],
            cwd=str(REPO_ROOT),
            stdout=host_f,
            stderr=subprocess.STDOUT,
        )
        # Slight stagger so Host opens the room cleanly right as Guest starts scanning
        time.sleep(0.5)
        p_guest = subprocess.Popen(
            [
                str(binary),
                "--rom",
                str(rom),
                "--verify",
                "netplay_guest",
                "--save-path",
                str(guest_save),
                "--server",
                server_url,
                "--timeout",
                "120",
            ],
            cwd=str(REPO_ROOT),
            stdout=guest_f,
            stderr=subprocess.STDOUT,
        )

        try:
            rc_h = p_host.wait(timeout=140)
            rc_g = p_guest.wait(timeout=140)
        except subprocess.TimeoutExpired:
            p_host.kill()
            p_guest.kill()
            rc_h = p_host.wait()
            rc_g = p_guest.wait()
            errors.append("netplay timed out waiting for host/guest")
        finally:
            host_f.close()
            guest_f.close()

        h_out = host_log.read_text(encoding="utf-8", errors="replace")
        g_out = guest_log.read_text(encoding="utf-8", errors="replace")
        errors.extend([f"host: {e}" for e in check_traps(h_out)])
        errors.extend([f"guest: {e}" for e in check_traps(g_out)])
        if rc_h != 0:
            errors.append(f"netplay_host exited rc={rc_h}")
        if rc_g != 0:
            errors.append(f"netplay_guest exited rc={rc_g}")
        if "SYNCED IN DAIRON CITY" not in h_out or "[VERIFY PASS]" not in h_out:
            errors.append("host missing NETPLAY SYNCED pass marker")
        if "SYNCED IN DAIRON CITY" not in g_out or "[VERIFY PASS]" not in g_out:
            errors.append("guest missing NETPLAY SYNCED pass marker")
    finally:
        relay.terminate()
        try:
            relay.wait(timeout=3)
        except subprocess.TimeoutExpired:
            relay.kill()
        relay_f.close()

    return StageResult(
        name="netplay",
        ok=len(errors) == 0,
        elapsed=time.monotonic() - t0,
        summary="2-player Host+Guest synced in Dairon City via dev_relay.py" if not errors else errors[0],
        log_path=host_log,
        errors=errors,
    )


def stage_audio_fps60(binary: Path, rom: Path, work_dir: Path, base_save: Path) -> StageResult:
    save_copy = work_dir / "save_audio_fps60.sav"
    shutil.copy2(base_save, save_copy)
    log_path = work_dir / "audio_fps60.log"
    rc, out, elapsed = run_cmd(
        [
            str(binary),
            "--rom",
            str(rom),
            "--verify",
            "bootcheck",
            "--fps",
            "60",
            "--save-path",
            str(save_copy),
            "--timeout",
            "60",
        ],
        log_path,
        timeout_s=70,
    )
    errors = check_traps(out)
    if rc != 0:
        errors.append(f"audio_fps60 exited rc={rc}")

    sdat_count = out.count("[audio] SDAT slot ")
    if sdat_count < 7:
        errors.append(f"expected >=7 SDAT archives loaded, saw {sdat_count}")

    m = RE_GX_SWAPS.search(out)
    swaps = int(m.group(1)) if m else 0
    if swaps < 350:
        errors.append(f"expected 60 FPS interpolated gx_swaps >= 350, saw {swaps}")

    m_mix = RE_AUDIO_MIX.search(out)
    mix_n = int(m_mix.group(1)) if m_mix else 0
    if mix_n < 100000:
        errors.append(f"expected live audio mix >= 100000 samples, saw {mix_n}")

    # Verify live BGM triggers for Title (30), Menu (23), and Dairon City (12)
    for req_seq in ("seq=30", "seq=23", "seq=12"):
        if f"[audio] BGM start: sdat=sound/sound_data_bgm.sdat {req_seq}" not in out:
            errors.append(f"missing live BGM trigger: {req_seq}")

    return StageResult(
        name="audio_fps60",
        ok=len(errors) == 0,
        elapsed=elapsed,
        summary=f"{sdat_count} SDATs, BGM 30/23/12 OK, mix={mix_n} samples, gx_swaps={swaps} (60 FPS)" if not errors else errors[0],
        log_path=log_path,
        errors=errors,
    )


def stage_audio_rom(rom: Path, work_dir: Path) -> StageResult:
    """1:1 ROM audio verification via tools/port/audio_verify.py against all 13 SDATs."""
    log_path = work_dir / "audio_rom.log"
    rc, out, elapsed = run_cmd(
        [sys.executable, str(REPO_ROOT / "tools/port/audio_verify.py"), "--rom", str(rom), "--json"],
        log_path,
        timeout_s=120,
    )
    errors: list[str] = []
    summary = ""
    if rc != 0:
        errors.append(f"audio_verify.py exited rc={rc}")
    try:
        data = json.loads(out)
        if not data.get("pass"):
            errors.extend(data.get("failures", ["audio_verify.py reported failure"]))
        summary = (
            f"{data.get('sdat_count')} SDATs, {data.get('total_waves')} waves "
            f"(IMA {data.get('ima_swav_bitexact')}, STRM {data.get('strm_blocks_bitexact')}), "
            f"BGM {data.get('bgm_notes_1to1')}, Stage {data.get('stage_gv16_1to1')}, "
            f"SFX {data.get('sfx_notes_1to1')} (glides {data.get('porta_sfx_glides')})"
        )
    except Exception as exc:
        errors.append(f"failed to parse audio_verify.py JSON: {exc}")
        summary = errors[0]

    return StageResult(
        name="audio_rom",
        ok=len(errors) == 0,
        elapsed=elapsed,
        summary=summary if not errors else errors[0],
        log_path=log_path,
        errors=errors,
    )


def stage_single_screen(bin_path: Path, rom_path: Path, work_dir: Path, base_save: Path) -> StageResult:
    """Verify Single-Screen widescreen 3D across 16:10, 16:9, and 21:9 + City 3D bootcheck."""
    t0 = time.monotonic()
    errors: list[str] = []
    data_dir = work_dir / "single_data"
    data_dir.mkdir(exist_ok=True)
    log_path = work_dir / "single_screen.log"
    logs_acc: list[str] = []
    aspect_stats: list[str] = []

    # 1. Verify 16:10 (616x384), 16:9 (684x384), and 21:9 (896x384) 2x HD widescreen wings!
    for aspect, exp_w in (("16:10", 616), ("16:9", 684), ("21:9", 896)):
        tag = aspect.replace(":", "_")
        ppm_path = work_dir / f"single_{tag}_title.ppm"
        cmd = [
            str(bin_path),
            "--rom", str(rom_path),
            "--data", str(data_dir),
            "--layout", "single",
            "--aspect", aspect,
            "--scale", "2",
            "--headless", "240",
            "--save-frame", "235", str(ppm_path),
            "--timeout", "120",
        ]
        rc, out, _ = run_cmd(cmd, work_dir / f"single_{tag}.log", 135)
        logs_acc.append(f"--- ASPECT {aspect} ---\n{out}")
        if rc != 0:
            errors.append(f"single-screen {aspect} title render failed rc={rc}")
        for pat in TRAP_PATTERNS:
            if pat in out:
                errors.append(f"trap in single-screen {aspect} render: {pat}")

        left_nz = center_nz = right_nz = 0
        if ppm_path.is_file():
            raw = ppm_path.read_bytes()
            parts = raw.split(b"\n", 3)
            if len(parts) == 4 and parts[0] == b"P6":
                w, h = map(int, parts[1].decode("ascii").split())
                pix = parts[3]
                if w != exp_w or h != 384:
                    errors.append(f"expected {exp_w}x384 for 2x {aspect}, got {w}x{h}")
                elif len(pix) >= w * h * 3:
                    wing = (w - 512) // 2
                    for y in range(0, h, 4):
                        row_off = y * w * 3
                        for x in range(0, w, 4):
                            i = row_off + x * 3
                            if (pix[i] | pix[i + 1] | pix[i + 2]) > 8:
                                if x < wing:
                                    left_nz += 1
                                elif x >= w - wing:
                                    right_nz += 1
                                else:
                                    center_nz += 1
                    if left_nz < 80 or right_nz < 80 or center_nz < 500:
                        errors.append(
                            f"{aspect} widescreen wings missing 3D geometry (L={left_nz}, C={center_nz}, R={right_nz})"
                        )
                    aspect_stats.append(f"{aspect}:{w}x{h}(L={left_nz},R={right_nz})")
            else:
                errors.append(f"invalid PPM header from {aspect} save-frame")
        else:
            errors.append(f"{ppm_path.name} not created")

    # 2. Boot verified save into Dairon City 3D in Single-Screen 21:9 @ 2x HD
    sav = work_dir / "save_single.sav"
    shutil.copy2(base_save, sav)
    cmd2 = [
        str(bin_path),
        "--rom", str(rom_path),
        "--data", str(data_dir),
        "--save-path", str(sav),
        "--layout", "single",
        "--aspect", "21:9",
        "--scale", "2",
        "--verify", "bootcheck",
        "--timeout", "180",
    ]
    rc2, out2, _ = run_cmd(cmd2, log_path, 200)
    logs_acc.append(f"--- BOOTCHECK 21:9 ---\n{out2}")
    log_path.write_text("\n".join(logs_acc), encoding="utf-8")
    if rc2 != 0:
        errors.append(f"single-screen 21:9 bootcheck failed rc={rc2}")
    for pat in TRAP_PATTERNS:
        if pat in out2:
            errors.append(f"trap in single-screen bootcheck: {pat}")

    elapsed = time.monotonic() - t0
    summary = (
        f"{' '.join(aspect_stats)} + City 3D bootcheck OK"
        if not errors
        else errors[0]
    )
    return StageResult(
        name="single_screen",
        ok=len(errors) == 0,
        elapsed=elapsed,
        summary=summary,
        log_path=log_path,
        errors=errors,
    )


def verify_or_update_golden(all_dialogs: dict[str, dict], update: bool, partial: bool) -> tuple[bool, list[str]]:
    if update:
        if partial and GOLDEN_PATH.is_file():
            existing = json.loads(GOLDEN_PATH.read_text(encoding="utf-8"))
            merged = dict(existing.get("scenarios", {}))
            merged.update(all_dialogs)
        else:
            merged = dict(sorted(all_dialogs.items()))
        payload = {
            "_note": "Clean-room E2E dialog integrity manifest: scenario keys, line counts, and SHA-256 digests only (zero retail text).",
            "scenario_count": len(merged),
            "total_lines": sum(v["lines"] for v in merged.values()),
            "scenarios": dict(sorted(merged.items())),
        }
        GOLDEN_PATH.write_text(json.dumps(payload, indent=2, sort_keys=True) + "\n", encoding="utf-8")
        return True, [f"Updated {GOLDEN_PATH.relative_to(REPO_ROOT)} ({payload['scenario_count']} scenarios, {payload['total_lines']} lines)"]

    if not GOLDEN_PATH.is_file():
        return False, [f"Missing {GOLDEN_PATH.relative_to(REPO_ROOT)} — run once with --update-golden to establish baseline"]

    golden = json.loads(GOLDEN_PATH.read_text(encoding="utf-8")).get("scenarios", {})
    mismatches: list[str] = []
    for k, got in sorted(all_dialogs.items()):
        exp = golden.get(k)
        if exp is None:
            mismatches.append(f"NEW scenario not in golden: {k} (lines={got['lines']})")
        elif got["lines"] != exp["lines"] or got["sha256"] != exp["sha256"]:
            mismatches.append(
                f"MISMATCH {k}: got lines={got['lines']} sha={got['sha256'][:12]}, "
                f"expected lines={exp['lines']} sha={exp['sha256'][:12]}"
            )
    if not partial:
        for k in sorted(golden.keys()):
            if k not in all_dialogs:
                mismatches.append(f"MISSING golden scenario: {k}")

    return len(mismatches) == 0, mismatches


def main() -> int:
    ap = argparse.ArgumentParser(description="Run full Phantasy Star Zero native port E2E regression suite.")
    ap.add_argument("--rom", type=Path, default=default_rom(), help="Path to retail psz-us.nds ROM")
    ap.add_argument("--bin", type=Path, default=default_binary(), help="Path to compiled psz binary")
    ap.add_argument("--update-golden", action="store_true", help="Write/update clean-room dialog SHA-256 golden manifest")
    ap.add_argument("--only", type=str, default="", help="Comma-separated subset of stages to run")
    ap.add_argument("--jobs", type=int, default=4, help="Parallel worker count for independent stages")
    ap.add_argument("--keep-tmp", action="store_true", help="Keep /tmp/psz-e2e-* working directory for log inspection")
    args = ap.parse_args()

    if not args.rom or not args.rom.is_file():
        print("ERROR: Retail ROM not found. Pass --rom /path/to/psz-us.nds", file=sys.stderr)
        return 2
    if not args.bin.is_file():
        print(f"ERROR: Binary not found: {args.bin}. Build it first (e.g. python3 tools/port/build_mac.py).", file=sys.stderr)
        return 2

    all_stage_names = [
        "gates",
        "charcreate",
        "charcreate_all",
        "charcreate_races",
        "facilities",
        "npcs",
        "events",
        "story",
        "side",
        "tower",
        "netplay",
        "audio_fps60",
        "audio_rom",
        "single_screen",
        "inlineshop",
        "bossmagic",
        "v093",
        "interactions",
        "soak",
        "chaos",
    ]
    selected = [s.strip() for s in args.only.split(",") if s.strip()] if args.only else all_stage_names
    unknown = [s for s in selected if s not in all_stage_names]
    if unknown:
        print(f"ERROR: Unknown stage(s): {unknown}. Valid: {all_stage_names}", file=sys.stderr)
        return 2

    partial = len(selected) != len(all_stage_names)
    work_dir = Path(tempfile.mkdtemp(prefix="psz-e2e-"))
    base_save = work_dir / "e2e_base.sav"
    t_total = time.monotonic()

    print(f"=== PSZ E2E Regression Suite ===")
    print(f"Binary : {args.bin}")
    print(f"ROM    : {args.rom}")
    print(f"Workdir: {work_dir}")
    print(f"Stages : {', '.join(selected)}\n")

    results: list[StageResult] = []

    try:
        # Step 1: Static & self-test gates
        if "gates" in selected:
            r = stage_gates(args.bin, work_dir)
            results.append(r)
            print(f"[{'PASS' if r.ok else 'FAIL'}] {r.name:<12} ({r.elapsed:5.1f}s) {r.summary}")
            if not r.ok:
                return 1

        # Step 2: Character creation from 100% blank save (required to produce e2e_base.sav for gameplay stages)
        needs_save = any(s in selected for s in ("charcreate", "facilities", "npcs", "events", "story", "side", "tower", "netplay", "audio_fps60", "single_screen", "inlineshop", "bossmagic", "v093", "interactions", "soak", "chaos"))
        if needs_save:
            r = stage_charcreate(args.bin, args.rom, work_dir, base_save)
            results.append(r)
            print(f"[{'PASS' if r.ok else 'FAIL'}] {r.name:<12} ({r.elapsed:5.1f}s) {r.summary}")
            if not r.ok:
                print(f"  See log: {r.log_path}")
                return 1

        # Step 3: Independent gameplay, dialog, netplay, and audio/60fps suites in parallel!
        parallel_specs = []
        if "charcreate_all" in selected:
            parallel_specs.append(("charcreate_all", lambda: stage_charcreate_all(args.bin, args.rom, work_dir)))
        if "charcreate_races" in selected:
            parallel_specs.append(("charcreate_races", lambda: stage_charcreate_races(args.bin, args.rom, work_dir)))
        if "facilities" in selected:
            parallel_specs.append(("facilities", lambda: stage_verify_suite("facilities", "facilities", args.bin, args.rom, work_dir, base_save, 180)))
        if "npcs" in selected:
            parallel_specs.append(("npcs", lambda: stage_verify_suite("npcs", "npcs", args.bin, args.rom, work_dir, base_save, 300, capture_dialogs=True)))
        if "events" in selected:
            parallel_specs.append(("events", lambda: stage_verify_suite("events", "events", args.bin, args.rom, work_dir, base_save, 600, capture_dialogs=True)))
        if "story" in selected:
            parallel_specs.append(("story", lambda: stage_verify_suite("story", "story", args.bin, args.rom, work_dir, base_save, 600)))
        if "side" in selected:
            parallel_specs.append(("side", lambda: stage_verify_suite("side", "side", args.bin, args.rom, work_dir, base_save, 720)))
        if "tower" in selected:
            parallel_specs.append(("tower", lambda: stage_verify_suite("tower", "tower", args.bin, args.rom, work_dir, base_save, 300)))
        if "netplay" in selected:
            parallel_specs.append(("netplay", lambda: stage_netplay(args.bin, args.rom, work_dir, base_save)))
        if "audio_fps60" in selected:
            parallel_specs.append(("audio_fps60", lambda: stage_audio_fps60(args.bin, args.rom, work_dir, base_save)))
        if "audio_rom" in selected:
            parallel_specs.append(("audio_rom", lambda: stage_audio_rom(args.rom, work_dir)))
        if "single_screen" in selected:
            parallel_specs.append(("single_screen", lambda: stage_single_screen(args.bin, args.rom, work_dir, base_save)))
        if "inlineshop" in selected:
            parallel_specs.append(("inlineshop", lambda: stage_verify_suite("inlineshop", "inlineshop", args.bin, args.rom, work_dir, base_save, 180)))
        if "bossmagic" in selected:
            parallel_specs.append(("bossmagic", lambda: stage_verify_suite("bossmagic", "bossmagic", args.bin, args.rom, work_dir, base_save, 240)))
        if "v093" in selected:
            parallel_specs.append(("v093", lambda: stage_verify_suite("v093", "v093", args.bin, args.rom, work_dir, base_save, 240)))
        if "interactions" in selected:
            parallel_specs.append(("interactions", lambda: stage_verify_suite("interactions", "interactions", args.bin, args.rom, work_dir, base_save, 300)))
        if "soak" in selected:
            parallel_specs.append(("soak", lambda: stage_verify_suite("soak", "soak", args.bin, args.rom, work_dir, base_save, 240)))
        if "chaos" in selected:
            parallel_specs.append(("chaos", lambda: stage_verify_suite("chaos", "chaos", args.bin, args.rom, work_dir, base_save, 240)))

        if parallel_specs:
            with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
                fut_map = {pool.submit(fn): name for name, fn in parallel_specs}
                for fut in concurrent.futures.as_completed(fut_map):
                    r = fut.result()
                    results.append(r)
                    print(f"[{'PASS' if r.ok else 'FAIL'}] {r.name:<12} ({r.elapsed:5.1f}s) {r.summary}")
                    if not r.ok and r.log_path:
                        print(f"  See log: {r.log_path}")

        # Step 4: Clean-room dialog golden check (across charcreate + npcs + events)
        all_dialogs: dict[str, dict] = {}
        for r in results:
            all_dialogs.update(r.dialogs)

        golden_ok = True
        golden_msgs: list[str] = []
        if all_dialogs:
            golden_ok, golden_msgs = verify_or_update_golden(all_dialogs, args.update_golden, partial)
            tag = "PASS" if golden_ok else "FAIL"
            total_lines = sum(v["lines"] for v in all_dialogs.values())
            print(f"[{tag}] {'dialog_hash':<12}         {len(all_dialogs)} scenarios, {total_lines} dialog lines verified")
            for msg in golden_msgs[:20]:
                print(f"  {msg}")
            if len(golden_msgs) > 20:
                print(f"  ... and {len(golden_msgs) - 20} more")

        all_ok = all(r.ok for r in results) and golden_ok
        elapsed_total = time.monotonic() - t_total
        passed = sum(1 for r in results if r.ok)
        print(f"\n=== Summary: {passed}/{len(results)} stages passed in {elapsed_total:.1f}s (dialog_golden={'PASS' if golden_ok else 'FAIL'}) ===")
        if not all_ok:
            print(f"Logs preserved at: {work_dir}")
            return 1
        return 0
    finally:
        if not args.keep_tmp and all(r.ok for r in results) and len(results) > 0:
            shutil.rmtree(work_dir, ignore_errors=True)


if __name__ == "__main__":
    raise SystemExit(main())
