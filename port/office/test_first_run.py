"""Run the desktop first-launch path with disposable data and no authoring tools."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import time
import zlib


def boot(game, data, expected):
    args = [game, "--data", data, "--scale", "2", "--layout", "single",
            "--renderer", "software", "--mute"]
    env = dict(os.environ, SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy",
               RECOMPLAUNCHER="1", PATH="")
    for key in list(env):
        if "MESHY" in key.upper() or "GODOT" in key.upper():
            del env[key]
    log = data.parent / "boot.log"
    with log.open("wb") as out:
        proc = subprocess.Popen(args, cwd=data.parent, env=env, stdout=out, stderr=subprocess.STDOUT)
        try:
            deadline = time.monotonic() + 30
            while proc.poll() is None and time.monotonic() < deadline:
                text = log.read_text(errors="replace")
                if "Booting native" in text:
                    break
                time.sleep(.05)
            text = log.read_text(errors="replace")
            if proc.poll() is not None or "Booting native" not in text or expected not in text:
                raise RuntimeError(text[-1800:])
            print(next(line for line in text.splitlines() if expected in line))
        finally:
            if proc.poll() is None:
                proc.terminate()
                try:
                    proc.wait(timeout=3)
                except subprocess.TimeoutExpired:
                    proc.kill()
                    proc.wait()


def checksum(path):
    value = 0
    with path.open("rb") as src:
        for chunk in iter(lambda: src.read(1024 * 1024), b""):
            value = zlib.crc32(chunk, value)
    return value


def check(game, rom):
    if (game.parent / "office.bin").exists():
        raise ValueError("Use a clean desktop build with no local office.bin beside it")
    with tempfile.TemporaryDirectory() as tmp:
        data = Path(tmp) / "Story test – user"
        data.mkdir()
        # Mirror the installed ROM path. Only this disposable copy is touched.
        installed = data / "Phantasy Star 0 (USA).nds"
        shutil.copyfile(rom, installed)
        original = checksum(installed)
        boot(game, data, "[story] Built")
        cache, = data.glob("story-*.bin")
        size, stamp = cache.stat().st_size, cache.stat().st_mtime_ns
        with cache.open("rb") as stream:
            assert stream.read(8) == b"PSZO\r\0\0\0"
        digest = checksum(cache)
        boot(game, data, "[story] Loaded")
        assert cache.stat().st_mtime_ns == stamp
        cache.write_bytes(b"PSZO")
        boot(game, data, "[story] Built")
        assert checksum(cache) == digest and cache.stat().st_size == size
        override = data / "office.bin"
        cache.rename(override)
        boot(game, data, "[office] Loaded")
        assert not cache.exists() and checksum(override) == digest
        override.unlink()
        if os.name == "posix" and os.geteuid() != 0:
            data.chmod(0o555)
            try:
                boot(game, data, "[story] Cannot create cache")
            finally:
                data.chmod(0o755)
        assert checksum(installed) == original
        # Make the first archive request fail without damaging the executable ROM sections.
        with installed.open("r+b") as stream:
            stream.seek(0x44)
            stream.write(bytes(4))
        boot(game, data, "[story] Cannot build scene cache")
        assert not list(data.glob("story-*"))
        print(f"PASS  {size / 2**20:.1f} MiB, cache reuse, recovery, override and fallback")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--game", type=Path, required=True)
    parser.add_argument("--rom", type=Path, required=True)
    args = parser.parse_args()
    check(args.game.resolve(strict=True), args.rom.resolve(strict=True))
