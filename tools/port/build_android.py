#!/usr/bin/env python3
"""Build and sign a standalone Android arm64-v8a APK of Phantasy Star Zero (zero Gradle).

Uses pre-installed Android NDK + Android SDK build-tools (as provided on GitHub
Actions ubuntu-latest) + wabt wasm2c runtime headers + port/build/w2c/ C sources.

Output: port/dist/psz-decomp-v<version>-android-arm64.apk
"""
import argparse
import concurrent.futures
import os
import pathlib
import re
import shutil
import subprocess
import sys
import time
import zipfile

REPO = pathlib.Path(__file__).resolve().parents[2]
W2C_DIR = REPO / "port" / "build" / "w2c"
AND_BUILD = REPO / "port" / "build" / "android"
AND_OBJ = AND_BUILD / "obj"
HOST_AND = REPO / "port" / "host_android"
DIST_DIR = REPO / "port" / "dist"


def find_sdk_root():
    for env in ("ANDROID_SDK_ROOT", "ANDROID_HOME"):
        if os.environ.get(env) and pathlib.Path(os.environ[env]).is_dir():
            return pathlib.Path(os.environ[env])
    for cand in ("/usr/local/lib/android/sdk", str(pathlib.Path.home() / "Library/Android/sdk"), str(pathlib.Path.home() / "Android/Sdk")):
        if pathlib.Path(cand).is_dir():
            return pathlib.Path(cand)
    raise FileNotFoundError("Android SDK not found (set ANDROID_HOME or ANDROID_SDK_ROOT)")


def find_ndk_root(sdk: pathlib.Path):
    for env in ("ANDROID_NDK_ROOT", "ANDROID_NDK_HOME", "ANDROID_NDK_LATEST_HOME"):
        if os.environ.get(env) and pathlib.Path(os.environ[env]).is_dir():
            return pathlib.Path(os.environ[env])
    ndk_dir = sdk / "ndk"
    if ndk_dir.is_dir():
        vers = sorted(ndk_dir.iterdir(), reverse=True)
        if vers:
            return vers[0]
    raise FileNotFoundError("Android NDK not found (set ANDROID_NDK_ROOT)")


def find_ndk_clang(ndk: pathlib.Path, api: int):
    pre = ndk / "toolchains" / "llvm" / "prebuilt"
    hosts = sorted(pre.iterdir())
    if not hosts:
        raise FileNotFoundError(f"No prebuilt LLVM toolchain under {pre}")
    cc = hosts[0] / "bin" / f"aarch64-linux-android{api}-clang"
    if not cc.is_file():
        raise FileNotFoundError(f"NDK compiler not found: {cc}")
    return str(cc)


def find_latest_dir(parent: pathlib.Path, prefix=""):
    cands = sorted([p for p in parent.iterdir() if p.is_dir() and p.name.startswith(prefix)], reverse=True)
    if not cands:
        raise FileNotFoundError(f"No matching directories in {parent} (prefix={prefix!r})")
    return cands[0]


def find_wabt_rt(wabt_dir_arg):
    cands = []
    if wabt_dir_arg:
        p = pathlib.Path(wabt_dir_arg)
        cands += [p / "share" / "wabt" / "wasm2c", p / "wasm2c", p]
    if os.environ.get("WABT_RT_DIR"):
        cands.append(pathlib.Path(os.environ["WABT_RT_DIR"]))
    cands += [pathlib.Path("/usr/share/wabt/wasm2c"), pathlib.Path("/opt/homebrew/share/wabt/wasm2c")]
    for c in cands:
        if (c / "wasm-rt-impl.c").is_file():
            return c
    raise FileNotFoundError(f"Could not find wasm-rt-impl.c in {cands}; pass --wabt-rt-dir")


def run(cmd):
    subprocess.run(cmd, check=True)


def main():
    ap = argparse.ArgumentParser(description="Build signed Android arm64-v8a APK")
    ap.add_argument("--version", default="0.1.0", help="Release version (default: 0.1.0)")
    ap.add_argument("--wabt-rt-dir", default=None, help="Directory containing wasm-rt.h & wasm-rt-impl.c")
    ap.add_argument("--api", type=int, default=24, help="Android minSdk API level (default: 24)")
    ap.add_argument("--workers", type=int, default=max(1, min(10, os.cpu_count() or 8)))
    args = ap.parse_args()
    version = args.version.lstrip("v")

    if not (W2C_DIR / "psz_game_0.c").is_file():
        print("[INFO] port/build/w2c/ missing; running build_mac.py --w2c-only...")
        run([sys.executable, str(REPO / "tools/port/build_mac.py"), "--w2c-only"])

    sdk = find_sdk_root()
    ndk = find_ndk_root(sdk)
    ndk_cc = find_ndk_clang(ndk, args.api)
    build_tools = find_latest_dir(sdk / "build-tools")
    platform_dir = find_latest_dir(sdk / "platforms", "android-")
    android_jar = platform_dir / "android.jar"
    wabt_rt = find_wabt_rt(args.wabt_rt_dir)
    wabt_inc = wabt_rt if (wabt_rt / "wasm-rt.h").is_file() else wabt_rt.parents[2] / "include"

    print(f"[INFO] Android SDK: {sdk} (build-tools={build_tools.name}, platform={platform_dir.name})")
    print(f"[INFO] Android NDK: {ndk} (cc={ndk_cc})")

    AND_OBJ.mkdir(parents=True, exist_ok=True)
    DIST_DIR.mkdir(parents=True, exist_ok=True)

    # 1. Compile libpsz.so (arm64-v8a)
    c_units = sorted(W2C_DIR.glob("psz_game*.c")) + [
        wabt_rt / "wasm-rt-impl.c",
        wabt_rt / "wasm-rt-mem-impl.c",
        HOST_AND / "host_android.c",
        HOST_AND / "psz_gpu_gles.c",
        REPO / "port" / "host_mac" / "gpu" / "psz_gpu_vk.c",
    ]

    def compile_one(cf: pathlib.Path):
        co = AND_OBJ / (cf.stem + ".o")
        extra = ["-DWASM_RT_TRAP_HANDLER=psz_trap_handler"] if cf.name == "wasm-rt-impl.c" else []
        opt_flags = ["-O2"] if cf.name.startswith("psz_game") else ["-O3"]
        r = subprocess.run([
            ndk_cc, "-fPIC", "-c", *opt_flags,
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
            print(f"[ERROR] android compile {n}:\n{err}", file=sys.stderr)
        sys.exit(1)
    print(f"[OK] Compiled {len(res)} Android arm64-v8a units in {time.time() - t0:.1f}s")

    lib_so = AND_BUILD / "libpsz.so"
    objs = [str(co) for _, _, co, _ in res]
    run([
        ndk_cc, "-shared", "-O2",
        "-Wl,-z,max-page-size=16384",
        *objs,
        "-landroid", "-ljnigraphics", "-lEGL", "-lGLESv3", "-llog", "-ldl", "-lm",
        "-o", str(lib_so),
    ])
    print(f"[OK] Linked {lib_so} ({lib_so.stat().st_size / (1024*1024):.2f} MiB)")

    # 2. Compile resources + AndroidManifest.xml with aapt2
    res_zip = AND_BUILD / "res.zip"
    unaligned_apk = AND_BUILD / "unaligned.apk"
    aligned_apk = AND_BUILD / "aligned.apk"
    java_gen = AND_BUILD / "gen"
    classes_dir = AND_BUILD / "classes"
    dex_dir = AND_BUILD / "dex"
    for d in (java_gen, classes_dir, dex_dir):
        if d.exists():
            shutil.rmtree(d)
        d.mkdir(parents=True, exist_ok=True)

    # Compute monotonic versionCode (major*10000 + minor*100 + patch, e.g. 0.7.2 -> 702 > 502)
    m_ver = re.match(r"^(\d+)\.(\d+)\.(\d+)", version)
    if m_ver:
        ver_code = int(m_ver.group(1)) * 10000 + int(m_ver.group(2)) * 100 + int(m_ver.group(3))
    else:
        ver_code = 702

    # Stamp versionCode + versionName into a temporary copy of AndroidManifest.xml
    manifest_tmp = AND_BUILD / "AndroidManifest.xml"
    mtxt = (HOST_AND / "AndroidManifest.xml").read_text(encoding="utf-8")
    mtxt = re.sub(r'android:versionCode="[^"]+"', f'android:versionCode="{ver_code}"', mtxt)
    mtxt = re.sub(r'android:versionName="[^"]+"', f'android:versionName="{version}"', mtxt)
    manifest_tmp.write_text(mtxt, encoding="utf-8")

    aapt2 = str(build_tools / "aapt2")
    d8 = str(build_tools / "d8")
    zipalign = str(build_tools / "zipalign")
    apksigner = str(build_tools / "apksigner")

    run([aapt2, "compile", "--dir", str(HOST_AND / "res"), "-o", str(res_zip)])
    run([
        aapt2, "link",
        "-I", str(android_jar),
        "--manifest", str(manifest_tmp),
        "--java", str(java_gen),
        "-o", str(unaligned_apk),
        str(res_zip),
    ])

    # 3. Compile Java -> classes.dex
    java_files = [str(p) for p in sorted((HOST_AND / "java").rglob("*.java"))]
    java_files += [str(p) for p in sorted(java_gen.rglob("*.java"))]
    run([
        "javac", "--release", "11",
        "-classpath", str(android_jar),
        "-d", str(classes_dir),
        *java_files,
    ])
    class_files = [str(p) for p in sorted(classes_dir.rglob("*.class"))]
    run([
        d8,
        "--min-api", str(args.api),
        "--lib", str(android_jar),
        "--output", str(dex_dir),
        *class_files,
    ])

    # 4. Pack classes.dex + lib/arm64-v8a/libpsz.so into APK
    with zipfile.ZipFile(unaligned_apk, "a") as zf:
        zf.write(dex_dir / "classes.dex", arcname="classes.dex", compress_type=zipfile.ZIP_DEFLATED)
        zf.write(lib_so, arcname="lib/arm64-v8a/libpsz.so", compress_type=zipfile.ZIP_DEFLATED)

    if aligned_apk.exists():
        aligned_apk.unlink()
    run([zipalign, "-f", "-p", "4", str(unaligned_apk), str(aligned_apk)])

    # 5. Sign APK (use user-supplied keystore env vars if configured, else generate dev release keystore)
    ks_path = os.environ.get("ANDROID_KEYSTORE_PATH") or ""
    ks_pass = os.environ.get("ANDROID_KEYSTORE_PASS") or "pszdecomp"
    ks_alias = os.environ.get("ANDROID_KEY_ALIAS") or "psz"
    if not ks_path or not pathlib.Path(ks_path).is_file():
        ks_path = str(AND_BUILD / "psz-release.jks")
        if not pathlib.Path(ks_path).is_file():
            run([
                "keytool", "-genkeypair", "-v",
                "-keystore", ks_path,
                "-storepass", ks_pass,
                "-keypass", ks_pass,
                "-alias", ks_alias,
                "-keyalg", "RSA", "-keysize", "2048", "-validity", "10000",
                "-dname", "CN=Phantasy Star Zero Decomp, OU=DashGL, O=DashGL, C=US",
            ])

    out_apk = DIST_DIR / f"psz-decomp-v{version}-android-arm64.apk"
    if out_apk.exists():
        out_apk.unlink()
    run([
        apksigner, "sign",
        "--ks", ks_path,
        "--ks-pass", f"pass:{ks_pass}",
        "--ks-key-alias", ks_alias,
        "--key-pass", f"pass:{ks_pass}",
        "--out", str(out_apk),
        str(aligned_apk),
    ])
    run([apksigner, "verify", str(out_apk)])
    print(f"[OK] Built & signed Android arm64 APK -> {out_apk} ({out_apk.stat().st_size / (1024*1024):.2f} MiB)")


if __name__ == "__main__":
    main()
