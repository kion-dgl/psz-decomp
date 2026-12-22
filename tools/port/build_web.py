#!/usr/bin/env python3
"""Build a standalone zero-Emscripten WebAssembly browser port of Phantasy Star Zero.

Pipeline:
  1. Takes the already-patched wasm2c C files from port/build/w2c/ (produced by
     tools/port/build_mac.py — all 1,657 signature_mismatch + 79 bitcast
     trampolines and the 3D GX MMIO hook already applied).
  2. Rewrites all 15,255 funcref table wrappers (wrap_w2c_psz__game_*) to a
     single universal ARM-AAPCS WASM32 signature (10 i32 params -> i32) and
     rewrites every CALL_INDIRECT site to a typed helper calling that universal
     signature — eliminating 100% of WebAssembly call_indirect signature traps!
  3. Compiles all 16 C units + freestanding wasm_rt_web.c + host_web.c using
     Homebrew LLVM clang (--target=wasm32-unknown-unknown) and links into
     port/web/psz_web.wasm alongside port/web/index.html.
"""
import argparse
import concurrent.futures
import hashlib
import os
import pathlib
import re
import shutil
import subprocess
import sys
import time

REPO = pathlib.Path(__file__).resolve().parents[2]
W2C_SRC = REPO / "port" / "build" / "w2c"
W2C_WEB = REPO / "port" / "build" / "w2c_web"
WEB_OBJ = REPO / "port" / "build" / "web_obj"
WEB_OUT = REPO / "port" / "web"
HOST_WEB = REPO / "port" / "host_web"
SYSINC = HOST_WEB / "sysinc"


def find_brew_prefix():
    if sys.platform != "darwin":
        return None
    for cand in ("/opt/homebrew", "/usr/local"):
        if pathlib.Path(cand).is_dir():
            return pathlib.Path(cand)
    if shutil.which("brew"):
        r = subprocess.run(["brew", "--prefix"], capture_output=True, text=True)
        if r.returncode == 0 and r.stdout.strip():
            return pathlib.Path(r.stdout.strip())
    return pathlib.Path("/opt/homebrew")


def find_wasm_tool(env_var, brew_rel, names):
    if os.environ.get(env_var):
        return os.environ[env_var]
    if BREW is not None:
        cand = BREW / brew_rel
        if cand.is_file():
            return str(cand)
    for name in names:
        p = shutil.which(name)
        if p:
            return p
    return str(BREW / brew_rel) if BREW is not None else names[0]


BREW = find_brew_prefix()
WASM_CLANG = find_wasm_tool("WASM_CLANG", "opt/llvm/bin/clang", ("clang", "clang-19", "clang-18"))
WASM_LD = find_wasm_tool("WASM_LD", "bin/wasm-ld", ("wasm-ld", "wasm-ld-19", "wasm-ld-18"))

UNIV_PARAMS_DECL = (
    "void *instance, u32 a0, u32 a1, u32 a2, u32 a3, "
    "u32 a4, u32 a5, u32 a6, u32 a7, u32 a8"
)
MAX_UNIV_WORDS = 9


def unpack_words_to_args(param_types):
    """Map u32 a0..a8 into callee's typed parameter expressions."""
    out = ["(struct w2c_psz__game*)instance"]
    wi = 0
    for pt in param_types:
        if pt == "u32":
            out.append(f"a{wi}" if wi < MAX_UNIV_WORDS else "0u")
            wi += 1
        elif pt == "u64":
            lo = f"a{wi}" if wi < MAX_UNIV_WORDS else "0u"
            hi = f"a{wi + 1}" if (wi + 1) < MAX_UNIV_WORDS else "0u"
            out.append(f"(((u64)({hi}) << 32) | (u64)({lo}))")
            wi += 2
        elif pt == "f32":
            w = f"a{wi}" if wi < MAX_UNIV_WORDS else "0u"
            out.append(f"((union {{ u32 u; f32 f; }}){{ .u = {w} }}).f")
            wi += 1
        elif pt == "f64":
            lo = f"a{wi}" if wi < MAX_UNIV_WORDS else "0u"
            hi = f"a{wi + 1}" if (wi + 1) < MAX_UNIV_WORDS else "0u"
            out.append(f"((union {{ u64 u; f64 d; }}){{ .u = (((u64)({hi}) << 32) | (u64)({lo})) }}).d")
            wi += 2
        else:
            out.append("0")
    return ", ".join(out)


def rewrite_wrappers_in_file0(txt: str):
    """Convert every static <ret> wrap_w2c_psz__game_*(void *instance, ...) to universal u32(void*, u32 x9)."""
    wrap_re = re.compile(
        r"^static\s+(void|u32|u64|f32|f64)\s+(wrap_w2c_psz__game_[A-Za-z0-9_]+)\(([^)]*)\)\s*\{\n"
        r"([ \t]*return\s+(w2c_psz__game_[A-Za-z0-9_]+)\([^;]*\);)\n"
        r"\}",
        re.M,
    )
    count = 0

    def rep(m):
        nonlocal count
        ret_t, wname, params_s, _, target = m.group(1), m.group(2), m.group(3), m.group(4), m.group(5)
        parts = [p.strip() for p in params_s.split(",") if p.strip()]
        # parts[0] is `void *instance`
        ptypes = [p.split()[0] for p in parts[1:]]
        call_args = unpack_words_to_args(ptypes)
        count += 1
        if ret_t == "void":
            return f"static u32 {wname}({UNIV_PARAMS_DECL}) {{\n  {target}({call_args});\n  return 0u;\n}}"
        if ret_t == "u32":
            return f"static u32 {wname}({UNIV_PARAMS_DECL}) {{\n  return {target}({call_args});\n}}"
        if ret_t == "u64":
            return f"static u32 {wname}({UNIV_PARAMS_DECL}) {{\n  return (u32){target}({call_args});\n}}"
        if ret_t == "f32":
            return (
                f"static u32 {wname}({UNIV_PARAMS_DECL}) {{\n"
                f"  union {{ f32 f; u32 u; }} rv; rv.f = {target}({call_args}); return rv.u;\n"
                f"}}"
            )
        if ret_t == "f64":
            return (
                f"static u32 {wname}({UNIV_PARAMS_DECL}) {{\n"
                f"  union {{ f64 d; u64 u; }} rv; rv.d = {target}({call_args}); return (u32)rv.u;\n"
                f"}}"
            )
        return f"static u32 {wname}({UNIV_PARAMS_DECL}) {{\n  (void){target}({call_args});\n  return 0u;\n}}"

    new_txt = wrap_re.sub(rep, txt)
    # Sanity check: ensure no old-signature wrap_w2c_psz__game_ definitions remain
    leftover = re.findall(r"^static\s+(?:void|u64|f32|f64)\s+wrap_w2c_psz__game_", new_txt, re.M)
    if leftover:
        raise RuntimeError(f"Unrewritten wrap_w2c functions remain: {len(leftover)}")
    return new_txt, count


def parse_ctype(ctype: str):
    """Parse e.g. 'u32 (*)(void*, u32, u32)' -> ('u32', ['u32', 'u32'])."""
    m = re.match(r"^\s*(void|u32|u64|f32|f64)\s*\(\*\)\s*\(([^)]*)\)\s*$", ctype)
    if not m:
        raise ValueError(f"Unexpected CALL_INDIRECT ctype: {ctype!r}")
    ret_t = m.group(1)
    params = [p.strip() for p in m.group(2).split(",") if p.strip()]
    # Drop leading void* (module_instance)
    return ret_t, params[1:]


def generate_ci_helpers(sigs):
    """Generate static inline PSZ_WEB_CI_<tid> helpers for every CALL_INDIRECT signature."""
    lines = [
        "",
        "/* ---- WebAssembly type-safe universal CALL_INDIRECT dispatchers ---- */",
    ]
    for tid, ctype in sorted(sigs.items()):
        ret_t, ptypes = parse_ctype(ctype)
        decl_params = ["wasm_rt_funcref_table_t *tbl", "u32 idx"]
        words = []
        for i, pt in enumerate(ptypes):
            decl_params.append(f"{pt} p{i}")
            if pt == "u32":
                words.append(f"p{i}")
            elif pt == "u64":
                words.append(f"(u32)(p{i} & 0xffffffffu)")
                words.append(f"(u32)(p{i} >> 32)")
            elif pt == "f32":
                words.append(f"((union {{ f32 f; u32 u; }}){{ .f = p{i} }}).u")
            elif pt == "f64":
                words.append(f"(u32)(((union {{ f64 d; u64 u; }}){{ .d = p{i} }}).u & 0xffffffffu)")
                words.append(f"(u32)(((union {{ f64 d; u64 u; }}){{ .d = p{i} }}).u >> 32)")
        while len(words) < MAX_UNIV_WORDS:
            words.append("0u")
        call_expr = f"tbl->data[idx].func(tbl->data[idx].module_instance, {', '.join(words[:MAX_UNIV_WORDS])})"
        lines.append(f"static inline {ret_t} PSZ_WEB_CI_{tid}({', '.join(decl_params)}) {{")
        lines.append("  if (UNLIKELY(idx >= tbl->size || tbl->data[idx].func == NULL)) {")
        lines.append("    psz_log_call_indirect_fail(idx, tbl->size);")
        lines.append("    TRAP(CALL_INDIRECT);")
        lines.append("  }")
        if ret_t == "void":
            lines.append(f"  (void){call_expr};")
        elif ret_t == "u32":
            lines.append(f"  return {call_expr};")
        elif ret_t == "u64":
            lines.append(f"  return (u64){call_expr};")
        elif ret_t == "f32":
            lines.append(f"  union {{ u32 u; f32 f; }} rv; rv.u = {call_expr}; return rv.f;")
        elif ret_t == "f64":
            lines.append(f"  union {{ u64 u; f64 d; }} rv; rv.u = (u64){call_expr}; return rv.d;")
        lines.append("}")
    lines.append("")
    return "\n".join(lines)


def main():
    ap = argparse.ArgumentParser(description="Build browser WebAssembly port (port/web/)")
    ap.add_argument("--workers", type=int, default=max(1, min(10, os.cpu_count() or 8)))
    ap.add_argument("--rebuild-w2c", action="store_true", help="Regenerate port/build/w2c/ via build_mac.py --w2c-only first")
    args = ap.parse_args()

    if args.rebuild_w2c or not (W2C_SRC / "psz_game_0.c").is_file():
        print("[INFO] Generating patched wasm2c C sources via build_mac.py --w2c-only...")
        subprocess.run(
            [sys.executable, str(REPO / "tools" / "port" / "build_mac.py"), "--w2c-only", f"--workers={args.workers}"],
            check=True,
        )

    t_total = time.time()
    for d in (W2C_WEB, WEB_OBJ, WEB_OUT):
        d.mkdir(parents=True, exist_ok=True)
    for old in W2C_WEB.glob("psz_game*"):
        old.unlink()

    # 1. Copy w2c sources and collect all CALL_INDIRECT signatures
    ci_pat = re.compile(
        r"CALL_INDIRECT\(instance->w2c_T0,\s*([^,]+(?:\([^)]*\))?),\s*(w2c_psz__game_t\d+),\s*([^,]+),\s*instance->w2c_T0\.data\[[^\]]+\]\.module_instance((?:,\s*[^)]*)?)\)"
    )
    sigs = {}
    src_files = sorted(W2C_SRC.glob("psz_game*"))
    for p in src_files:
        shutil.copy2(p, W2C_WEB / p.name)

    total_ci = 0
    for cf in sorted(W2C_WEB.glob("psz_game_*.c")):
        txt = cf.read_text(encoding="utf-8")
        if cf.name == "psz_game_0.c":
            txt, wrap_cnt = rewrite_wrappers_in_file0(txt)
            print(f"[OK] Rewrote {wrap_cnt} funcref table wrappers to universal WASM32 signature")

        def rep_ci(m):
            nonlocal total_ci
            ctype, tid, idx_expr, rest_args = m.group(1), m.group(2), m.group(3), m.group(4)
            sigs[tid] = ctype
            total_ci += 1
            return f"PSZ_WEB_CI_{tid}(&instance->w2c_T0, {idx_expr}{rest_args})"

        new_txt = ci_pat.sub(rep_ci, txt)
        if "CALL_INDIRECT(" in new_txt:
            rem = [ln.strip() for ln in new_txt.splitlines() if "CALL_INDIRECT(" in ln][:3]
            raise RuntimeError(f"Unrewritten CALL_INDIRECT in {cf.name}: {rem}")
        cf.write_text(new_txt, encoding="utf-8")
    print(f"[OK] Rewrote {total_ci} CALL_INDIRECT sites across {len(sigs)} signatures")

    # 2. Patch psz_game-impl.h for freestanding wasm32 + inject PSZ_WEB_CI helpers
    impl_h_path = W2C_WEB / "psz_game-impl.h"
    impl_h = impl_h_path.read_text(encoding="utf-8")
    impl_h = impl_h.replace("#include <malloc.h>", "/* no malloc.h on wasm32 */")
    impl_h = impl_h.replace("#include <intrin.h>", "/* no intrin.h on wasm32 */")
    # Inject helpers right after #define CALL_INDIRECT(...) block
    anchor = "#define DO_CALL_INDIRECT(table, t, x, ...) ((t)table.data[x].func)(__VA_ARGS__)"
    if anchor not in impl_h:
        raise RuntimeError("Could not find DO_CALL_INDIRECT anchor in psz_game-impl.h")
    impl_h = impl_h.replace(anchor, anchor + "\n" + generate_ci_helpers(sigs), 1)
    impl_h_path.write_text(impl_h, encoding="utf-8")

    # 3. Compile all 16 w2c C units + wasm_rt_web.c + host_web.c to wasm32 objects!
    c_units = sorted(W2C_WEB.glob("psz_game_*.c")) + [
        HOST_WEB / "wasm_rt_web.c",
        HOST_WEB / "host_web.c",
    ]

    def compile_one(cf: pathlib.Path):
        co = WEB_OBJ / (cf.stem + ".o")
        opt = "-O1" if cf.name.startswith("psz_game_") else "-O2"
        extra = ["-fno-builtin"] if cf.name == "wasm_rt_web.c" else []
        r = subprocess.run([
            WASM_CLANG,
            "--target=wasm32-unknown-unknown",
            "-nostdlib", "-nostdinc",
            "-c", opt,
            f"-I{SYSINC}",
            f"-I{W2C_WEB}",
            f"-I{REPO / 'port' / 'host_mac'}",
            "-Wno-unused-variable", "-Wno-unused-function",
            "-Wno-parentheses-equality", "-Wno-incompatible-pointer-types",
            *extra,
            str(cf), "-o", str(co),
        ], capture_output=True, text=True)
        return (cf.name, r.returncode, co, r.stderr.strip()[-1200:])

    t0 = time.time()
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.workers) as ex:
        res = list(ex.map(compile_one, c_units))
    fails = [(n, err) for n, rc, _, err in res if rc != 0]
    if fails:
        for n, err in fails:
            print(f"[ERROR] web compile {n}:\n{err}", file=sys.stderr)
        sys.exit(1)
    print(f"[OK] Compiled {len(res)} wasm32 units in {time.time() - t0:.1f}s")

    # 4. Link into port/web/psz_web.wasm
    objs = [str(co) for _, _, co, _ in res]
    out_wasm = WEB_OUT / "psz_web.wasm"
    t0 = time.time()
    r = subprocess.run([
        WASM_LD,
        "--no-entry",
        "--export-memory",
        "--initial-memory=268435456",  # 256 MiB (128 MiB DS RAM + 40 MiB DS audio pool + 4x 21:9 HD GX + scratch)
        "--max-memory=268435456",      # 256 MiB
        "-z", "stack-size=2097152",    # 2 MiB C stack
        "--export=psz_web_init",
        "--export=psz_web_step_frame",
        "--export=psz_web_fb_top_ptr",
        "--export=psz_web_fb_bot_ptr",
        "--export=psz_web_set_debug",
        *objs,
        "-o", str(out_wasm),
    ], capture_output=True, text=True)
    if r.returncode != 0:
        print(f"[ERROR] wasm-ld failed:\n{r.stderr}", file=sys.stderr)
        sys.exit(1)
    print(f"[OK] Linked {out_wasm} ({out_wasm.stat().st_size / (1024*1024):.2f} MiB) in {time.time() - t0:.1f}s")

    wasm_sha8 = hashlib.sha256(out_wasm.read_bytes()).hexdigest()[:8]
    build_stamp = time.strftime("%H:%M:%S")
    build_tag = f"v0.10.0 · {wasm_sha8} · {build_stamp}"
    html_src = (HOST_WEB / "index.html").read_text(encoding="utf-8")
    html_out = (
        html_src
        .replace("__PSZ_WASM_HASH__", wasm_sha8)
        .replace("__PSZ_BUILD_TAG__", build_tag)
    )
    (WEB_OUT / "index.html").write_text(html_out, encoding="utf-8")
    prompts_src = REPO / "port" / "prompts"
    prompts_dst = WEB_OUT / "prompts"
    if prompts_src.is_dir():
        if prompts_dst.exists():
            shutil.rmtree(prompts_dst)
        shutil.copytree(prompts_src, prompts_dst)
    (WEB_OUT / ".nojekyll").write_text("", encoding="utf-8")
    print(f"\nSUCCESS! Web build ready in {WEB_OUT} [{build_tag}] ({time.time() - t_total:.1f}s)")
    print(f"  Serve locally (no-cache): python3 tools/port/serve_web.py --port 8420")
    print("  Then open http://localhost:8420 and drag-and-drop Phantasy Star 0 (USA).nds!")


if __name__ == "__main__":
    main()
