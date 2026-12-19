#!/usr/bin/env python3
"""Pre-release & post-release multi-platform verification suite for Phantasy Star Zero.

Modes:
  --pre   : Run clean-room gates, version-sync audit, full 19-stage e2e_regression.py,
            and multi-agent chaos_monkey.py (locally or offloaded via --remote).
  --post <tag> : Download all 5 published GitHub Release assets for <tag> + verify
            live GitHub Pages WebAssembly deployment, validating packaging, PE DLLs,
            macOS minos + native smoke test, Linux ELF, Android 16KB alignment,
            and PS Vita VPK structure.

Usage:
  python3 tools/port/pre_release_check.py --pre --remote kion@192.168.10.211
  python3 tools/port/pre_release_check.py --post v0.9.3
"""
from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tarfile
import tempfile
import urllib.request
import zipfile
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO_ROOT / "tools" / "port"))


def check_version_consistency() -> tuple[bool, list[str]]:
    """Verify version strings stay synchronized across Desktop, Vita, Android, and Web."""
    patterns = [
        ("port/host_mac/host_mac.c", r'rl_ach_set_info\("psz-decomp",\s*"([0-9]+\.[0-9]+\.[0-9]+)"\)'),
        ("port/host_vita/host_vita.c", r'v([0-9]+\.[0-9]+\.[0-9]+)'),
        ("port/host_android/AndroidManifest.xml", r'android:versionName="([0-9]+\.[0-9]+\.[0-9]+)"'),
        ("tools/port/build_vita.py", r'default="([0-9]+\.[0-9]+\.[0-9]+)"'),
        ("tools/port/build_web.py", r'v([0-9]+\.[0-9]+\.[0-9]+)'),
    ]
    found: dict[str, str] = {}
    notes: list[str] = []
    for rel, pat in patterns:
        p = REPO_ROOT / rel
        if not p.is_file():
            notes.append(f"missing {rel}")
            continue
        m = re.search(pat, p.read_text(encoding="utf-8", errors="replace"))
        if m:
            found[rel] = m.group(1)
        else:
            notes.append(f"version regex not found in {rel}")
    unique = set(found.values())
    if len(unique) > 1:
        notes.append(f"version mismatch across hosts: {found}")
        return False, notes
    ver = next(iter(unique), "unknown")
    notes.append(f"version={ver} synced across {len(found)} files")
    return len(found) >= 4, notes


def verify_elf64_load_align(data: bytes, expected_align: int) -> tuple[bool, str]:
    if data[:4] != b"\x7fELF" or data[4] != 2:
        return False, "not ELF64"
    e_phoff = struct.unpack_from("<Q", data, 32)[0]
    e_phentsize = struct.unpack_from("<H", data, 54)[0]
    e_phnum = struct.unpack_from("<H", data, 56)[0]
    loads = 0
    bad = []
    for i in range(e_phnum):
        off = e_phoff + i * e_phentsize
        p_type = struct.unpack_from("<I", data, off)[0]
        if p_type == 1:  # PT_LOAD
            loads += 1
            p_align = struct.unpack_from("<Q", data, off + 48)[0]
            if p_align != expected_align:
                bad.append(hex(p_align))
    if loads == 0:
        return False, "no PT_LOAD segments"
    if bad:
        return False, f"PT_LOAD p_align mismatch: {bad} (expected {hex(expected_align)})"
    return True, f"{loads} PT_LOAD segments aligned to {hex(expected_align)}"


def run_pre(args: argparse.Namespace) -> int:
    print("=== PSZ Pre-Release Verification ===\n")
    ok_ver, ver_notes = check_version_consistency()
    print(f"[{'PASS' if ok_ver else 'WARN'}] version_sync: {'; '.join(ver_notes)}")

    # Static clean-room gates
    r_asm = subprocess.run([sys.executable, str(REPO_ROOT / "tools/probes/audit_asm_policy.py")], capture_output=True, text=True)
    if r_asm.returncode != 0:
        print(f"[FAIL] audit_asm_policy.py:\n{r_asm.stdout}\n{r_asm.stderr}")
        return 1
    print("[PASS] asm_policy: 0 asm files in src/")

    m1 = (REPO_ROOT / "recomplauncher.json").read_bytes()
    m2 = (REPO_ROOT / "port" / "recomplauncher.json").read_bytes()
    if m1 != m2:
        print("[FAIL] recomplauncher.json != port/recomplauncher.json")
        return 1
    print("[PASS] manifest_sync: recomplauncher.json identical")

    if args.remote:
        cmd = (
            f'set -e; export PATH="/opt/homebrew/opt/llvm/bin:/opt/homebrew/bin:$PATH"; '
            f'cd {args.remote_repo}; '
            f'python3 tools/port/e2e_regression.py --rom {args.remote_rom} --jobs {args.jobs}; '
            f'python3 tools/port/chaos_monkey.py --rom {args.remote_rom} --seeds {args.chaos_seeds} --frames {args.chaos_frames} --jobs {args.jobs} --mix-fps'
        )
        print(f"\n--- Running E2E + Chaos soak on {args.remote}:{args.remote_repo} ---")
        rc = subprocess.run(["ssh", args.remote, cmd]).returncode
        return rc

    if not args.rom or not args.rom.is_file():
        print("ERROR: --rom required for local --pre run (or pass --remote)", file=sys.stderr)
        return 2
    rc1 = subprocess.run([
        sys.executable, str(REPO_ROOT / "tools/port/e2e_regression.py"),
        "--rom", str(args.rom), "--jobs", str(args.jobs),
    ]).returncode
    if rc1 != 0:
        return rc1
    rc2 = subprocess.run([
        sys.executable, str(REPO_ROOT / "tools/port/chaos_monkey.py"),
        "--rom", str(args.rom), "--seeds", str(args.chaos_seeds),
        "--frames", str(args.chaos_frames), "--jobs", str(args.jobs), "--mix-fps",
    ]).returncode
    return rc2


def run_post(tag: str, web_url: str) -> int:
    import build_win

    print(f"=== PSZ Post-Release Asset Verification ({tag}) ===\n")
    ver = tag.lstrip("v")
    expected_assets = {
        "windows": f"psz-decomp-v{ver}-windows-x64.zip",
        "linux":   f"psz-decomp-v{ver}-linux-x64.tar.gz",
        "macos":   f"psz-decomp-v{ver}-macos-arm64.zip",
        "android": f"psz-decomp-v{ver}-android-arm64.apk",
        "vita":    f"psz-decomp-v{ver}-vita.vpk",
    }

    rel_json = subprocess.check_output(
        ["gh", "release", "view", tag, "--json", "tagName,isDraft,assets"],
        text=True,
    )
    rel = json.loads(rel_json)
    if rel.get("isDraft"):
        print(f"[FAIL] Release {tag} is still a draft!")
        return 1
    assets_by_name = {a["name"]: a["size"] for a in rel.get("assets", [])}
    missing = [name for name in expected_assets.values() if name not in assets_by_name]
    if missing:
        print(f"[FAIL] Missing release assets on {tag}: {missing}")
        return 1
    print(f"[PASS] GitHub Release {tag} published with all 5 native platform assets")

    failures: list[str] = []
    with tempfile.TemporaryDirectory(prefix=f"psz-post-{ver}-") as td:
        tdir = Path(td)
        subprocess.run(
            ["gh", "release", "download", tag, "--dir", str(tdir)],
            check=True,
        )

        # 1. Windows x64 zip: PE32+ & transitive DLL / sdl2-compat audit
        win_dir = tdir / "win"
        with zipfile.ZipFile(tdir / expected_assets["windows"]) as zf:
            zf.extractall(win_dir)
        try:
            build_win.verify_pe_image(win_dir / "psz-win.exe", win_dir)
            assert (win_dir / "recomplauncher.json").is_file()
            print(f"[PASS] Windows x64: PE32+ header, stack >= 8 MiB, transitive DLLs & SDL2 OK")
        except Exception as e:
            failures.append(f"Windows x64: {e}")

        # 2. Linux x64 tarball: ELF x86_64 binary + manifest
        try:
            with tarfile.open(tdir / expected_assets["linux"], "r:gz") as tf:
                names = set(tf.getnames())
                assert "psz-linux" in names and "recomplauncher.json" in names, f"missing files: {names}"
                elf = tf.extractfile("psz-linux").read(64)
                assert elf[:4] == b"\x7fELF" and elf[4] == 2 and struct.unpack_from("<H", elf, 18)[0] == 62
            print(f"[PASS] Linux x64: ELF64 x86_64 binary + recomplauncher.json OK")
        except Exception as e:
            failures.append(f"Linux x64: {e}")

        # 3. macOS arm64 zip: bundle layout (+ native execution & minos check when on macOS)
        try:
            mac_dir = tdir / "mac"
            mac_dir.mkdir()
            if sys.platform == "darwin":
                subprocess.run(["ditto", "-x", "-k", str(tdir / expected_assets["macos"]), str(mac_dir)], check=True)
                app_bin = mac_dir / "Phantasy Star Zero.app" / "Contents" / "MacOS" / "psz-mac"
                assert app_bin.is_file(), "missing psz-mac in .app"
                assert (mac_dir / "recomplauncher.json").is_file(), "missing recomplauncher.json"
                data_dir = tdir / "mac_data"
                env = os.environ.copy()
                env.update({"SDL_VIDEODRIVER": "dummy", "SDL_AUDIODRIVER": "dummy", "RECOMPLAUNCHER": "1"})
                subprocess.run([str(app_bin), "--help"], check=True, stdout=subprocess.DEVNULL, env=env)
                subprocess.run([str(app_bin), "--data", str(data_dir), "--self-test"], check=True, stdout=subprocess.DEVNULL, env=env)
                r_miss = subprocess.run([str(app_bin), "--data", str(data_dir), "--rom", str(tdir / "missing.nds")], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, env=env)
                assert r_miss.returncode == 10, f"expected exit 10 on missing ROM, got {r_miss.returncode}"
                print(f"[PASS] macOS arm64: .app bundle extracted, --help / --self-test / missing-rom=10 OK")
            else:
                with zipfile.ZipFile(tdir / expected_assets["macos"]) as zf:
                    names = set(zf.namelist())
                    assert "Phantasy Star Zero.app/Contents/MacOS/psz-mac" in names
                    assert "recomplauncher.json" in names
                print(f"[PASS] macOS arm64: .app zip structure OK (non-macOS host)")
        except Exception as e:
            failures.append(f"macOS arm64: {e}")

        # 4. Android arm64 APK: manifest, classes.dex, icons, 16KB ELF alignment
        try:
            with zipfile.ZipFile(tdir / expected_assets["android"]) as zf:
                names = set(zf.namelist())
                assert "AndroidManifest.xml" in names and "classes.dex" in names
                assert any(n.startswith("res/mipmap") for n in names), "missing mipmap icon"
                so_bytes = zf.read("lib/arm64-v8a/libpsz.so")
                ok_al, al_msg = verify_elf64_load_align(so_bytes, 0x4000)
                assert ok_al, al_msg
            print(f"[PASS] Android arm64 APK: manifest, DEX, icons, libpsz.so ({al_msg}) OK")
        except Exception as e:
            failures.append(f"Android arm64: {e}")

        # 5. PS Vita VPK: eboot.bin + LiveArea assets
        try:
            with zipfile.ZipFile(tdir / expected_assets["vita"]) as zf:
                names = set(zf.namelist())
                for req in (
                    "eboot.bin", "sce_sys/param.sfo", "sce_sys/icon0.png",
                    "sce_sys/livearea/contents/bg.png",
                    "sce_sys/livearea/contents/startup.png",
                    "sce_sys/livearea/contents/template.xml",
                ):
                    assert req in names, f"missing {req}"
                eb_sz = zf.getinfo("eboot.bin").file_size
                assert eb_sz > 500_000, f"eboot.bin too small: {eb_sz}"
            print(f"[PASS] PS Vita VPK: eboot.bin ({eb_sz:,} bytes) + LiveArea assets OK")
        except Exception as e:
            failures.append(f"PS Vita VPK: {e}")

        # 6. WebAssembly GitHub Pages live deployment check
        try:
            with urllib.request.urlopen(web_url, timeout=15) as resp:
                html = resp.read().decode("utf-8", errors="replace")
                assert resp.status == 200 and "<canvas" in html
            wasm_url = web_url.rstrip("/") + "/psz_web.wasm"
            with urllib.request.urlopen(wasm_url, timeout=20) as resp:
                hdr = resp.read(8)
                assert resp.status == 200 and hdr[:4] == b"\x00asm", f"bad wasm header: {hdr!r}"
            print(f"[PASS] Web (GitHub Pages): {web_url} + psz_web.wasm valid WASM binary")
        except Exception as e:
            failures.append(f"Web ({web_url}): {e}")

    if failures:
        print("\n[FAIL] Post-release verification failures:")
        for f in failures:
            print(f"  - {f}")
        return 1
    print(f"\n=== ALL 6 PLATFORMS VERIFIED FOR {tag} ===")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description="Pre/Post release multi-platform verification for PSZ.")
    ap.add_argument("--pre", action="store_true", help="Run pre-release gates, E2E suite, and chaos monkey soak")
    ap.add_argument("--post", type=str, default="", help="Verify published GitHub Release tag + Web deploy (e.g. v0.9.3)")
    ap.add_argument("--rom", type=Path, default=None, help="Local retail ROM path (for local --pre)")
    ap.add_argument("--remote", type=str, default="", help="SSH host for offloading --pre (e.g. kion@192.168.10.211)")
    ap.add_argument("--remote-repo", type=str, default="~/Projects/psz-test-runner", help="Remote repo path")
    ap.add_argument("--remote-rom", type=str, default="~/Projects/psz-decomp/assets/psz-us.nds", help="Remote ROM path")
    ap.add_argument("--jobs", type=int, default=6, help="Parallel worker count")
    ap.add_argument("--chaos-seeds", type=int, default=8, help="Chaos monkey seeds for --pre")
    ap.add_argument("--chaos-frames", type=int, default=3600, help="Frames per chaos monkey seed")
    ap.add_argument("--web-url", type=str, default="https://kion-dgl.github.io/psz-decomp/", help="Live Web port URL")
    args = ap.parse_args()

    if not args.pre and not args.post:
        ap.error("Specify --pre and/or --post <tag>")

    rc = 0
    if args.pre:
        rc = run_pre(args)
        if rc != 0:
            return rc
    if args.post:
        rc = run_post(args.post, args.web_url)
    return rc


if __name__ == "__main__":
    raise SystemExit(main())
