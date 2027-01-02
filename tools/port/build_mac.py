#!/usr/bin/env python3
"""Build a 100% native Apple Silicon (arm64) macOS executable of Phantasy Star Zero.

Pipeline:
  1. Generate relocatable data arenas + 6,403-reloc patcher (tools/port/gen_data_c.py).
  2. Compile all 13,600 decompiled C/C++ files (src/arm9 + src/ov000..ov031) + shims
     to wasm32 ILP32 object files (exact 4-byte pointer layout matching ARM9).
  3. Resolve any remaining unimplemented indirect/gap symbols with first-hit logging
     stubs so the entire game links cleanly into port/build/psz_game.wasm.
  4. Translate psz_game.wasm -> 16 parallel C files via wasm2c.
  5. Compile all generated C + wasm-rt + port/host_mac/host_mac.c with Apple Clang
     (-O2 -arch arm64) and link against native macOS SDL2 -> port/build/psz-mac!
"""

import argparse
import concurrent.futures
import os
import pathlib
import re
import shutil
import subprocess
import sys
import tempfile
import time

REPO = pathlib.Path(__file__).resolve().parents[2]
BUILD = REPO / "port" / "build"
OBJ_DIR = BUILD / "obj"
SHIM_OBJ_DIR = BUILD / "shim_obj"
W2C_DIR = BUILD / "w2c"
HOST_OBJ_DIR = BUILD / "host_obj"

# Locate LLVM (wasm32), lld, wabt portably across macOS (Homebrew) and Linux (CI/system)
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
WASM_NM = find_wasm_tool("WASM_NM", "opt/llvm/bin/llvm-nm", ("llvm-nm", "llvm-nm-19", "llvm-nm-18"))
WASM_LD = find_wasm_tool("WASM_LD", "bin/wasm-ld", ("wasm-ld", "wasm-ld-19", "wasm-ld-18"))
WASM2C = find_wasm_tool("WASM2C", "bin/wasm2c", ("wasm2c",))
HOST_CLANG = shutil.which("clang") or "/usr/bin/clang"

# Functions provided by port/shim/ (override src/ objects in macOS port build)
SHIM_FILES = [
    REPO / "port" / "shim" / "crt_shims.c",
    REPO / "port" / "shim" / "nitro_sdk_shims.c",
    REPO / "port" / "shim" / "nitro_overrides.c",
    REPO / "port" / "shim" / "snd_shim.c",
    REPO / "port" / "shim" / "fps60_shim.c",
    REPO / "port" / "shim" / "net_wm_shim.c",
    REPO / "port" / "shim" / "visual_chat.c",
    REPO / "port" / "shim" / "ov013_multiplay.c",
    REPO / "port" / "shim" / "gamestate_entries.c",
    REPO / "port" / "shim" / "ov004_gameplay.c",
    REPO / "port" / "shim" / "ov004_hud0_widgets.c",
    REPO / "port" / "shim" / "ov004_hud_menus.c",
    REPO / "port" / "shim" / "ov004_hud_death.c",
    REPO / "port" / "shim" / "ov004_hud_mags.c",
    REPO / "port" / "shim" / "ov004_hud_equip.c",
    REPO / "port" / "shim" / "ov004_hud_items.c",
    REPO / "port" / "shim" / "ov004_hud_palette.c",
    REPO / "port" / "shim" / "ov004_hud_map.c",
    REPO / "port" / "shim" / "ov006_ending.c",
    REPO / "port" / "shim" / "ov012_facilities.c",
    REPO / "port" / "shim" / "ov017_events.c",
    REPO / "port" / "shim" / "ov019_boss_darkfalz.c",
    REPO / "port" / "shim" / "ov020_boss_dragon.c",
    REPO / "port" / "shim" / "ov021_boss_octopus.c",
    REPO / "port" / "shim" / "ov022_boss_robot.c",
    REPO / "port" / "shim" / "ov023_enemies.c",
    REPO / "port" / "shim" / "ov024_enemies.c",
    REPO / "port" / "shim" / "ov025_enemies.c",
    REPO / "port" / "shim" / "ov026_enemies.c",
    REPO / "port" / "shim" / "ov027_enemies.c",
    REPO / "port" / "shim" / "ov028_enemies.c",
    REPO / "port" / "shim" / "ov029_enemies.c",
    REPO / "port" / "shim" / "ov030_enemies.c",
    REPO / "port" / "shim" / "ov031_boss_mother.c",
    REPO / "port" / "shim" / "verify_suite.c",
]

# Special compilation overrides for 4 edge-case src/ files
C99_FILES = {"FUN_020c4450", "FUN_overlay_12__021225b0"}
O0_FILES = {"FUN_020d52f8"}
SKIP_SRC_FILES = {"FUN_0200c280", "FUN_0200c2dc", "FUN_0200c394", "FUN_0200c444", "FUN_0200c4d4", "FUN_0200c530"}

MI_THUNK_RE = re.compile(
    r"//\s*(FUN_(?:overlay_\d+__)?[0-9a-fA-F]{8})\s*@.*?C\+\+\s+MI\s+thunk\s*->\s*(FUN_(?:overlay_\d+__)?[0-9a-fA-F]{8})\s*\(delta\s*(-?\d+)\)"
)
MI_SRET_THUNK_RE = re.compile(
    r"//\s*(FUN_(?:overlay_\d+__)?[0-9a-fA-F]{8})\s*@.*?C\+\+\s+MI\s+sret\s+thunk\s*->\s*(FUN_(?:overlay_\d+__)?[0-9a-fA-F]{8})\s*\(delta\s*(-?\d+)\)"
)

DEF_FN_RE = re.compile(r"^[ \t]*(?:extern[ \t]+\"C\"[ \t]+)?(?:static[ \t]+)?[A-Za-z_][A-Za-z0-9_ \t\*]*\b(FUN_(?:overlay_\d+__)?[0-9a-fA-F]{8})[ \t]*\(", re.M)


def collect_shim_defined_funcs():
    defined = set()
    for sf in SHIM_FILES:
        if not sf.is_file():
            continue
        txt = sf.read_text(encoding="utf-8")
        for m in DEF_FN_RE.finditer(txt):
            line_end = txt.find("\n", m.start())
            line = txt[m.start():line_end if line_end != -1 else len(txt)].strip()
            if line.startswith("extern ") or line.endswith(";"):
                continue
            defined.add(m.group(1))
    return defined


def build_odd_thumb_dat_map():
    """Map legacy odd-address Thumb-func (and ARM callback) DAT_* symbols -> real FUN_*."""
    arm9_funs = {int(p.stem.rsplit("_", 1)[1], 16) for p in (REPO / "src/arm9").glob("FUN_*.c")}
    ov_funs = {}
    for d in (REPO / "src").glob("ov[0-9][0-9][0-9]"):
        oid = int(d.name[2:])
        ov_funs[oid] = {int(p.stem.rsplit("_", 1)[1], 16) for p in d.glob("FUN_*.c")}
    # Also include functions defined in port/shim/*.c (e.g. Ghidra-missed callbacks like FUN_020188d8)
    for fn in collect_shim_defined_funcs():
        m = re.match(r"^FUN_overlay_(\d+)__([0-9a-fA-F]{8})$", fn)
        if m:
            ov_funs.setdefault(int(m.group(1)), set()).add(int(m.group(2), 16))
        else:
            m = re.match(r"^FUN_([0-9a-fA-F]{8})$", fn)
            if m:
                arm9_funs.add(int(m.group(1), 16))
    return arm9_funs, ov_funs


ODD_DAT_RE = re.compile(r"\b((?:DAT|D|UNK)_(?:overlay_(\d+)__)?([0-9a-fA-F]{8}))\b")
ARM9_FUN_ADDRS, OV_FUN_ADDRS = build_odd_thumb_dat_map()


def find_odd_thumb_replacements(txt: str):
    reps = {}
    for m in ODD_DAT_RE.finditer(txt):
        sym, otag, h8 = m.group(1), m.group(2), m.group(3)
        addr = int(h8, 16)
        even = addr & ~1
        if otag is not None:
            if even in OV_FUN_ADDRS.get(int(otag), ()):
                reps[sym] = f"FUN_overlay_{otag}__{even:08x}"
        elif even in ARM9_FUN_ADDRS:
            reps[sym] = f"FUN_{even:08x}"
    return reps


def compile_src_one(args):
    p, out, force = args
    stem = p.stem
    if not force and out.is_file() and out.stat().st_mtime >= p.stat().st_mtime:
        return (stem, 0, "cached")

    txt = p.read_text(encoding="utf-8", errors="ignore")

    # 1. C++ MI thunk / MI sret thunk -> emit clean 1-line C delta-adjusting thunk!
    m_mi = MI_THUNK_RE.search(txt[:400])
    m_mi_sret = None if m_mi else MI_SRET_THUNK_RE.search(txt[:400])
    if m_mi or m_mi_sret:
        if m_mi:
            fn, target, delta = m_mi.group(1), m_mi.group(2), int(m_mi.group(3))
            thunk_c = (
                f"typedef unsigned int u32;\n"
                f"extern u32 {target}(unsigned char *self, u32 a1, u32 a2, u32 a3);\n"
                f"u32 {fn}(unsigned char *self, u32 a1, u32 a2, u32 a3) {{\n"
                f"    return {target}(self + ({delta}), a1, a2, a3);\n"
                f"}}\n"
            )
        else:
            fn, target, delta = m_mi_sret.group(1), m_mi_sret.group(2), int(m_mi_sret.group(3))
            thunk_c = (
                f"extern void {target}(void *sret, unsigned char *self);\n"
                f"void {fn}(void *sret, unsigned char *self) {{\n"
                f"    {target}(sret, self + ({delta}));\n"
                f"}}\n"
            )
        with tempfile.NamedTemporaryFile("w", suffix=".c", delete=False) as tf:
            tf.write(thunk_c)
            tp = pathlib.Path(tf.name)
        try:
            r = subprocess.run(
                [WASM_CLANG, "--target=wasm32-unknown-unknown", "-c", "-O2", "-Wno-everything", "-fno-builtin", str(tp), "-o", str(out)],
                capture_output=True, text=True,
            )
        finally:
            tp.unlink(missing_ok=True)
        return (stem, r.returncode, r.stderr.strip()[:200])

    # 2. Fix 3 files that declared FUN_* as char[]/u8[] instead of function, or FUN_020f6bb4 data
    patched_txt = None
    if stem == "FUN_020210a4":
        patched_txt = txt.replace(
            "extern u8 UNK_02000bc4[], FUN_02021098[], FUN_0202109c[], FUN_02023e14[], FUN_02024a78[];",
            "extern u8 UNK_02000bc4[]; extern void FUN_02021098(void), FUN_0202109c(void), FUN_02023e14(void), FUN_02024a78(void);",
        )
    elif stem == "FUN_020572d4":
        patched_txt = re.sub(
            r"extern\s+(?:const\s+)?(?:unsigned\s+)?(?:char|u8|int)\s+(FUN_[0-9a-fA-F]{8})\s*\[\s*\]",
            r"extern void \1(void)",
            txt,
        )
    elif stem == "FUN_0202c808":
        patched_txt = txt.replace("FUN_020f6bb4", "DAT_020f6bb4")
    elif stem == "FUN_02091ff0":
        # Avoid C++ goto-crossing-init on `int last = kept - 1;` and non-trivial `inline Fixed() {}` ctor
        patched_txt = txt.replace("inline Fixed() {}", "inline Fixed() = default;")
        patched_txt = re.sub(r"^(\s+)int\s+([a-zA-Z_][a-zA-Z0-9_]*)\s*=\s*([^;]+);", r"\1int \2; \2 = \3;", patched_txt, flags=re.M)
    elif stem == "FUN_0203515c":
        # Match true 3-arg callback signature of FUN_020351f4 for wasm32 indirect call_indirect
        patched_txt = txt.replace(
            "FUN_020bc8d4(void *,void *,void (*)(void),void *);",
            "FUN_020bc8d4(void *,void *,int (*)(void *,int *,void *),void *);",
        ).replace(
            "extern void FUN_020351f4(void);",
            "extern int FUN_020351f4(void *,int *,void *);",
        )
    elif stem == "FUN_0207fde4":
        # Match 2-arg PMF signature (self, msg) used by FUN_020332d0 DAT_020ec2f8[6]
        patched_txt = txt.replace("void FUN_0207fde4(void)", "void FUN_0207fde4(void *u0, void *u1)")
    elif stem in ("FUN_020990b8", "FUN_02098f30"):
        # Match 3-arg PMF init signature (self, a1, a2) used by FUN_02098e24 DAT_020fb200
        patched_txt = txt.replace(f"void {stem}(char *s)", f"void {stem}(char *s, int u1, int u2)")
    elif stem == "FUN_020b77f4":
        # Match 3-arg PMF init signature (self, a1, a2) used by FUN_02098e24 DAT_020fb200
        patched_txt = txt.replace("void FUN_020b77f4(int *s)", "void FUN_020b77f4(int *s, int u1, int u2)")
    elif stem == "FUN_020b99c4":
        # Match 2-arg PMF finish signature (self, reason) used by FUN_02098e9c DAT_020fb200
        patched_txt = txt.replace("void FUN_020b99c4(char *self)", "void FUN_020b99c4(char *self, int reason)")
    elif stem in (
        "FUN_0208f384", "FUN_0208f378", "FUN_0208f690",
        "FUN_02090078", "FUN_020900e8", "FUN_02090158", "FUN_020901c8",
        "FUN_02090238", "FUN_020902a8", "FUN_02090318", "FUN_02090388",
        "FUN_020903f8", "FUN_02090470", "FUN_02090538", "FUN_02090634",
        "FUN_020906f4", "FUN_02090694", "FUN_020905d4",
    ):
        # Match 4-arg action palette signature (self, slot, v40, v30) -> int used by FUN_0208f09c DAT_020f4340
        patched_txt = re.sub(
            rf"\bint\s+{stem}\s*\(([^,)]+)\)",
            rf"int {stem}(\1, int _u1, int _u2, int _u3)",
            txt,
            count=1,
        )
    elif stem in ("FUN_0208f398", "FUN_0208f544"):
        # Match 4-arg action palette signature (self, slot, v40, v30) -> int used by FUN_0208f09c DAT_020f4340
        patched_txt = re.sub(
            rf"\bint\s+{stem}\s*\(([^)]+)\)",
            rf"int {stem}(\1, int _u3)",
            txt,
            count=1,
        )
    elif stem == "FUN_0208f500":
        # Match 4-arg action palette signature returning int used by FUN_0208f09c DAT_020f4340
        patched_txt = txt.replace(
            "extern void FUN_0206f090(void *,unsigned int),FUN_0208f398(void *,int,int,int);void FUN_0208f500(char *s,int a,int b,int c)",
            "extern void FUN_0206f090(void *,unsigned int); extern int FUN_0208f398(void *,int,int,int); int FUN_0208f500(char *s,int a,int b,int c)",
        ).replace(
            "FUN_0208f398(s,a,b,c);",
            "return FUN_0208f398(s,a,b,c);",
        )
    elif stem in (
        "FUN_overlay_20__02197f80",
        "FUN_overlay_24__0219a26c", "FUN_overlay_24__0219ab1c",
        "FUN_overlay_26__02198cd4", "FUN_overlay_26__0219a434",
        "FUN_overlay_19__02197f80", "FUN_overlay_27__0219b58c",
    ):
        # Match 2-arg enemy factory signature (owner, index) -> void* used by FUN_0206e3f0 D_020f24c0
        patched_txt = re.sub(
            rf"\bvoid\s*\*\s*{stem}\s*\(([^,)]+)\)",
            rf"void *{stem}(\1, int _u1)",
            txt,
            count=1,
        )
    elif stem in ("FUN_0206eb28", "FUN_0206eca0", "FUN_0206edc4"):
        # Match 1-arg callback signature void (*)(void *) for FUN_0206ec38/ed5c/ee80
        patched_txt = txt.replace(
            "void (*)(void)", "void (*)(void *)"
        ).replace(
            "FUN_0206ec38(void)", "FUN_0206ec38(void *)"
        ).replace(
            "FUN_0206ed5c(void)", "FUN_0206ed5c(void *)"
        ).replace(
            "FUN_0206ee80(void)", "FUN_0206ee80(void *)"
        )
    elif stem in ("FUN_020762ec", "FUN_02076504"):
        # Match 3-arg animation-event PMF signature (self, rec, slot) used by FUN_0204123c DAT_020f8c64
        patched_txt = re.sub(
            rf"\bvoid\s+{stem}\s*\(([^)]+)\)",
            rf"void {stem}(\1, void *_u2)",
            txt,
            count=1,
        )
    elif stem == "FUN_0209569c":
        # Match 2-arg player melee hitbox callback void (*)(void *, int) for FUN_02094f8c
        patched_txt = txt.replace(
            "void (*)(void)", "void (*)(void *, int)"
        ).replace(
            "FUN_02094f8c(void)", "FUN_02094f8c(void *, int)"
        )

    # 2.4. Prevent Clang C++ devirtualization on embedded value-member virtual calls (stats/damage/heavy-attack)
    if stem in ("FUN_020aaae0", "FUN_020aa83c", "FUN_0208f544", "FUN_020a4fc8", "FUN_020b1df0"):
        _base = patched_txt if patched_txt is not None else txt
        _helper = "template<class _T> __attribute__((noinline)) static _T *_psz_nodv(_T *p) { volatile _T *vp = p; return (_T *)vp; }\n"
        _w = _helper + _base
        if stem == "FUN_020aaae0":
            for _m in ("v2", "v3", "v4"):
                _w = _w.replace(f"self->sub.{_m}(", f"_psz_nodv(&self->sub)->{_m}(")
        elif stem == "FUN_020aa83c":
            for _m in ("first", "second", "third"):
                _w = _w.replace(f"s->sub.{_m}(", f"_psz_nodv(&s->sub)->{_m}(")
        elif stem == "FUN_0208f544":
            _w = _w.replace("p0->sub20.vf8(", "_psz_nodv(&p0->sub20)->vf8(")
        elif stem == "FUN_020a4fc8":
            for _m in ("f1", "f2"):
                _w = _w.replace(f"p->sub.{_m}(", f"_psz_nodv(&p->sub)->{_m}(")
        elif stem == "FUN_020b1df0":
            _w = _w.replace("r4->sub20.fc(", "_psz_nodv(&r4->sub20)->fc(")
        patched_txt = _w

    # 2.5. Rewrite legacy odd-address Thumb-func DAT_*[] decls/uses -> real FUN_* function symbols!
    odd_reps = find_odd_thumb_replacements(patched_txt if patched_txt is not None else txt)
    if odd_reps:
        work = patched_txt if patched_txt is not None else txt
        for old_sym, new_fn in odd_reps.items():
            work = re.sub(
                rf"extern\s+(?:const\s+)?(?:unsigned\s+|signed\s+)?(?:char|short|int|long|u8|u16|u32|s8|s16|s32|void\s*\*)\s+{re.escape(old_sym)}\s*(?:\[\s*\])?\s*;",
                f"extern void {new_fn}(void);",
                work,
            )
            # Also handle comma-separated extern decls like `extern char DAT_a[], DAT_odd[];`
            work = re.sub(
                rf",\s*{re.escape(old_sym)}\s*(?:\[\s*\])?\s*;",
                f"; extern void {new_fn}(void);",
                work,
            )
            work = re.sub(rf"\b{re.escape(old_sym)}\b", new_fn, work)
        patched_txt = work

    # 2.6. Rewrite non-variadic extern decls of printf/snprintf/sprintf -> true variadic (...) for wasm32 ABI
    _cur = patched_txt if patched_txt is not None else txt
    if any(fn in _cur for fn in ("FUN_020038ec", "FUN_020662b4", "FUN_02066274", "FUN_0200376c")):
        _varargs_sigs = {
            "FUN_020038ec": "(char *, unsigned int, const char *, ...)",
            "FUN_020662b4": "(char *, unsigned int, const char *, ...)",
            "FUN_02066274": "(char *, const char *, ...)",
            "FUN_0200376c": "(const char *, ...)",
        }
        _w = _cur
        for _fn, _vsig in _varargs_sigs.items():
            if _fn in _w:
                _w = re.sub(
                    rf"\b{_fn}\s*\(\s*(?:(?:const|unsigned|signed)\s+)*(?:char|int|long|short|void|u8|u16|u32|s8|s16|s32)\b[^);]*\)",
                    f"{_fn}{_vsig}",
                    _w,
                )
        if _w != _cur:
            patched_txt = _w

    is_cpp = (
        "//cpp" in txt[:512]
        or "-lang c++" in txt[:512]
        or 'extern "C"' in txt[:2048]
        or "\n    virtual " in txt[:2048]
    )
    opt = "-O0" if stem in O0_FILES else "-O2"
    cmd = [
        WASM_CLANG, "--target=wasm32-unknown-unknown", "-c", opt,
        f"-I{REPO / 'include'}", "-Wno-everything", "-fno-builtin",
        "-x", "c++" if is_cpp else "c",
    ]
    if is_cpp:
        cmd += ["-fno-exceptions", "-fno-rtti"]
    else:
        cmd.append("-std=gnu99" if stem in C99_FILES else "-std=gnu89")

    if patched_txt is not None:
        with tempfile.NamedTemporaryFile("w", suffix=".c", delete=False) as tf:
            tf.write(patched_txt)
            tp = pathlib.Path(tf.name)
        try:
            r = subprocess.run(cmd + [str(tp), "-o", str(out)], capture_output=True, text=True)
        finally:
            tp.unlink(missing_ok=True)
    else:
        r = subprocess.run(cmd + [str(p), "-o", str(out)], capture_output=True, text=True)

    if r.returncode != 0:
        out.unlink(missing_ok=True)
    return (stem, r.returncode, r.stderr.strip().splitlines()[:2])


def run_step(label, cmd):
    t0 = time.time()
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        print(f"[ERROR] {label} failed (rc={r.returncode}):")
        print(r.stdout[-2000:])
        print(r.stderr[-4000:])
        sys.exit(1)
    print(f"[OK] {label} ({time.time() - t0:.1f}s)")
    return r


def read_wasm_obj_func_sigs(obj_path: pathlib.Path):
    """Parse a wasm32 .o file in pure Python and return {func_name: (ret_c, [param_c, ...])}."""
    b = obj_path.read_bytes()
    if len(b) < 8 or b[:4] != b"\x00asm":
        return {}
    pos = 8
    n = len(b)

    def uleb(p):
        val = 0
        sh = 0
        while p < n:
            byte = b[p]
            p += 1
            val |= (byte & 0x7f) << sh
            if not (byte & 0x80):
                break
            sh += 7
        return val, p

    wt_map = {0x7f: "u32", 0x7e: "unsigned long long", 0x7d: "float", 0x7c: "double"}
    types = []
    num_imported_funcs = 0
    func_type_idxs = []
    defined_syms = {}

    while pos < n:
        sec_id = b[pos]
        pos += 1
        sec_len, pos = uleb(pos)
        end = pos + sec_len
        p = pos
        if sec_id == 1:  # Type
            cnt, p = uleb(p)
            for _ in range(cnt):
                p += 1  # 0x60
                pcnt, p = uleb(p)
                params = [wt_map.get(b[p + i], "u32") for i in range(pcnt)]
                p += pcnt
                rcnt, p = uleb(p)
                ret = wt_map.get(b[p], "u32") if rcnt else "void"
                p += rcnt
                types.append((ret, params))
        elif sec_id == 2:  # Import
            cnt, p = uleb(p)
            for _ in range(cnt):
                ml, p = uleb(p); p += ml
                nl, p = uleb(p); p += nl
                kind = b[p]; p += 1
                if kind == 0:
                    _, p = uleb(p)
                    num_imported_funcs += 1
                elif kind == 1:  # table
                    p += 1
                    fl, p = uleb(p); _, p = uleb(p)
                    if fl & 1: _, p = uleb(p)
                elif kind == 2:  # mem
                    fl, p = uleb(p); _, p = uleb(p)
                    if fl & 1: _, p = uleb(p)
                elif kind == 3:  # global
                    p += 2
        elif sec_id == 3:  # Function
            cnt, p = uleb(p)
            for _ in range(cnt):
                ti, p = uleb(p)
                func_type_idxs.append(ti)
        elif sec_id == 0:  # Custom ("linking")
            nl, p = uleb(p)
            name = b[p:p + nl]
            p += nl
            if name == b"linking":
                _, p = uleb(p)  # version
                while p < end:
                    sub_id = b[p]; p += 1
                    sub_len, p = uleb(p)
                    sub_end = p + sub_len
                    if sub_id == 8:  # WASM_SYMBOL_TABLE
                        scnt, p = uleb(p)
                        for _ in range(scnt):
                            kind = b[p]; p += 1
                            flags, p = uleb(p)
                            is_undef = (flags & 0x10) != 0
                            if kind in (0, 2, 4, 5):  # func/global/event/table
                                idx, p = uleb(p)
                                if not is_undef or (flags & 0x40):
                                    snl, p = uleb(p)
                                    sname = b[p:p + snl].decode("utf-8", errors="ignore")
                                    p += snl
                                    if kind == 0 and not is_undef:
                                        local_idx = idx - num_imported_funcs
                                        if 0 <= local_idx < len(func_type_idxs):
                                            ti = func_type_idxs[local_idx]
                                            if 0 <= ti < len(types):
                                                defined_syms[sname] = types[ti]
                            elif kind == 1:  # data
                                snl, p = uleb(p); p += snl
                                if not is_undef:
                                    _, p = uleb(p); _, p = uleb(p); _, p = uleb(p)
                            elif kind == 3:  # section
                                _, p = uleb(p)
                    p = sub_end
        pos = end
    return defined_syms


def scan_symbols(obj_paths):
    chunks = [obj_paths[i:i + 400] for i in range(0, len(obj_paths), 400)]

    def _scan(ch):
        r1 = subprocess.run([WASM_NM, "--just-symbol-name", "--defined-only", *ch], capture_output=True, text=True)
        d = {l.strip() for l in r1.stdout.splitlines() if l.strip() and not l.endswith(":")}
        r2 = subprocess.run([WASM_NM, "--just-symbol-name", "--undefined-only", *ch], capture_output=True, text=True)
        u = {l.strip() for l in r2.stdout.splitlines() if l.strip() and not l.endswith(":")}
        return d, u

    defined, all_u = set(), set()
    with concurrent.futures.ThreadPoolExecutor(max_workers=8) as ex:
        for d, u in ex.map(_scan, chunks):
            defined |= d
            all_u |= u
    return defined, sorted(all_u - defined)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--force", action="store_true", help="Recompile all 13,600 src objects")
    ap.add_argument("--skip-data-gen", action="store_true")
    ap.add_argument("--w2c-only", action="store_true", help="Stop after generating & patching port/build/w2c/ (for web/Linux builds)")
    ap.add_argument("--host-only", action="store_true", help="Skip steps 1-6 and compile native macOS host directly from existing port/build/w2c/")
    ap.add_argument("--wabt-rt-dir", default=None, help="Directory containing wasm-rt.h & wasm-rt-impl.c")
    ap.add_argument("--workers", type=int, default=max(1, min(10, os.cpu_count() or 8)))
    args = ap.parse_args()

    for d in (BUILD, OBJ_DIR, SHIM_OBJ_DIR, W2C_DIR, HOST_OBJ_DIR):
        d.mkdir(parents=True, exist_ok=True)

    t_total = time.time()

    if not args.host_only:
        _run_w2c_frontend(args, t_total)
        if args.w2c_only:
            return

    # 7. Compile all generated C + wasm-rt + host_mac.c with Apple Clang (-O2 -arch arm64)!
    if args.wabt_rt_dir:
        wabt_rt = pathlib.Path(args.wabt_rt_dir)
        wabt_inc = wabt_rt if (wabt_rt / "wasm-rt.h").is_file() else wabt_rt.parents[2] / "include"
    else:
        wabt_inc = BREW / "include"
        wabt_rt = BREW / "share" / "wabt" / "wasm2c"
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
        REPO / "port" / "host_mac" / "host_mac_dialog.m",
        REPO / "port" / "host_mac" / "host_mac_ws.m",
        REPO / "port" / "host_mac" / "gpu" / "psz_gpu_metal.m",
        REPO / "port" / "host_mac" / "gpu" / "psz_gpu_gl.c",
        REPO / "port" / "host_mac" / "gpu" / "psz_gpu_vk.c",
    ] + rl_ach_srcs

    def compile_host_one(cf):
        co = HOST_OBJ_DIR / (cf.stem + ".o")
        extra = list(sdl_cflags) if cf.name in ("host_mac.c", "psz_gpu_gl.c") else []
        if cf.name == "host_mac.c" or rl_ach_dir in cf.parents:
            extra.extend(rl_ach_inc)
        if cf.name == "wasm-rt-impl.c":
            extra.append("-DWASM_RT_TRAP_HANDLER=psz_trap_handler")
        if cf.suffix == ".m":
            extra.append("-fobjc-arc")
        if cf.name == "host_mac.c" or cf.parent.name == "gpu":
            opt = "-O3"
        elif cf.name.startswith("psz_game"):
            opt = "-O1"
        else:
            opt = "-O2"
        r = subprocess.run([
            HOST_CLANG, "-arch", "arm64", "-mmacosx-version-min=13.0", "-g", "-c", opt,
            f"-I{wabt_inc}", f"-I{wabt_rt}", f"-I{W2C_DIR}",
            f"-I{REPO / 'port' / 'host_mac'}",
            "-Wno-unused-variable", "-Wno-unused-function", "-Wno-parentheses-equality",
            *extra, str(cf), "-o", str(co),
        ], capture_output=True, text=True)
        return (cf.name, r.returncode, co, r.stderr.strip()[-1000:])

    t0 = time.time()
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.workers) as ex:
        hres = list(ex.map(compile_host_one, c_units))
    hfails = [(n, err) for n, rc, _, err in hres if rc != 0]
    if hfails:
        for n, err in hfails:
            print(f"[ERROR] host compile {n}:\n{err}")
        sys.exit(1)
    print(f"[OK] Apple Clang arm64 compiled {len(hres)} native units in {time.time() - t0:.1f}s")

    host_objs = [str(co) for _, _, co, _ in hres]
    exe_out = BUILD / "psz-mac"
    run_step("link native macOS arm64 executable -> port/build/psz-mac", [
        HOST_CLANG, "-arch", "arm64", "-mmacosx-version-min=13.0", "-O2",
        *host_objs, *sdl_libs,
        "-framework", "AppKit", "-framework", "Foundation", "-framework", "Metal",
        "-framework", "UniformTypeIdentifiers",
        "-o", str(exe_out),
    ])
    print(f"\nSUCCESS! Built native Apple Silicon macOS binary: {exe_out} ({exe_out.stat().st_size / (1024*1024):.2f} MiB) in {time.time() - t_total:.1f}s")


def _run_w2c_frontend(args, t_total):
    # 1. Regenerate port/generated/ arenas & relocator
    if not args.skip_data_gen:
        run_step("gen_data_c.py", [sys.executable, str(REPO / "tools/port/gen_data_c.py")])

    arenas_o = BUILD / "psz_data_arenas_wasm.o"
    mem_o = BUILD / "psz_data_mem_wasm.o"
    run_step("assemble psz_data_arenas_wasm.S", [
        WASM_CLANG, "--target=wasm32-unknown-unknown", "-c",
        str(REPO / "port/generated/psz_data_arenas_wasm.S"), "-o", str(arenas_o),
    ])

    # 2. Compile shim C files
    shim_defined = collect_shim_defined_funcs()
    shim_objs = []
    for sf in SHIM_FILES:
        so = SHIM_OBJ_DIR / (sf.stem + ".o")
        run_step(f"compile {sf.name}", [
            WASM_CLANG, "--target=wasm32-unknown-unknown", "-c", "-O2",
            "-Wall", "-Wextra", "-fno-builtin",
            f"-I{REPO / 'port/shim'}", str(sf), "-o", str(so),
        ])
        shim_objs.append(so)

    # 3. Compile all 13,600 src/ files (skipping shim-overridden ones)
    src_files = sorted((REPO / "src/arm9").glob("FUN_*.c"))
    for ovd in sorted((REPO / "src").glob("ov[0-9][0-9][0-9]")):
        src_files.extend(sorted(ovd.glob("FUN_*.c")))

    # Force recompile of MI thunks if old mangled .o exists, and skip shim overrides
    tasks = []
    active_src_objs = []
    for p in src_files:
        stem = p.stem
        if stem in SKIP_SRC_FILES or stem in shim_defined:
            continue
        out = OBJ_DIR / (stem + ".o")
        active_src_objs.append(out)
        need = args.force or stem in ("FUN_020210a4", "FUN_020572d4", "FUN_0202c808", "FUN_02091ff0")
        if not need and out.is_file():
            raw_txt = p.read_text(encoding="utf-8", errors="ignore")
            if "C++ MI thunk" in raw_txt[:300] or find_odd_thumb_replacements(raw_txt):
                need = True
        tasks.append((p, out, need))

    t0 = time.time()
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.workers) as ex:
        res = list(ex.map(compile_src_one, tasks))
    fails = [(s, err) for s, rc, err in res if rc != 0]
    compiled_now = sum(1 for _, rc, msg in res if rc == 0 and msg != "cached")
    print(f"[OK] src wasm32 objects: {len(res) - len(fails)}/{len(res)} ready ({compiled_now} compiled now, {len(fails)} failed) in {time.time() - t0:.1f}s")
    if fails:
        for s, err in fails[:15]:
            print(f"  FAIL {s}: {err}")
        fail_set = {s for s, _ in fails}
        active_src_objs = [o for o in active_src_objs if o.stem not in fail_set]

    # 3.5. Extract exact real WASM signatures from all compiled .o files and patch psz_data_mem_wasm.c
    # so EVERY vtable/dispatch-table entry points to the REAL function (never signature_mismatch)!
    t0 = time.time()
    all_func_sigs = {}
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.workers) as ex:
        for d in ex.map(read_wasm_obj_func_sigs, shim_objs + active_src_objs):
            all_func_sigs.update(d)
    raw_mem_c = (REPO / "port/generated/psz_data_mem_wasm.c").read_text(encoding="utf-8")
    ext_decl_re = re.compile(r"^extern void (FUN_[A-Za-z0-9_]+)\(void\);$", re.M)
    matched_sigs = 0
    dropped_fns = set()

    def rep_ext_decl(m):
        nonlocal matched_sigs
        fn = m.group(1)
        if fn in all_func_sigs:
            ret_c, params_c = all_func_sigs[fn]
            ps = ", ".join(params_c) if params_c else "void"
            matched_sigs += 1
            return f"extern {ret_c} {fn}({ps});"
        dropped_fns.add(fn)
        return f"/* omitted uncompiled/skipped: {fn} */"

    typed_mem_c = ext_decl_re.sub(rep_ext_decl, raw_mem_c)
    if dropped_fns:
        drop_re = re.compile(r"\(const void \*\)&(" + "|".join(re.escape(f) for f in sorted(dropped_fns)) + r")\b")
        typed_mem_c = drop_re.sub("(const void *)0", typed_mem_c)
    typed_mem_path = BUILD / "psz_data_mem_wasm_typed.c"
    typed_mem_path.write_text(typed_mem_c, encoding="utf-8")
    print(f"[OK] Extracted {len(all_func_sigs)} real WASM function signatures; typed {matched_sigs} table decls (dropped {len(dropped_fns)} skipped) ({time.time() - t0:.1f}s)")
    run_step("compile psz_data_mem_wasm_typed.c", [
        WASM_CLANG, "--target=wasm32-unknown-unknown", "-c", "-O2",
        str(typed_mem_path), "-o", str(mem_o),
    ])

    # 4. Scan symbols and generate auto_stubs.c + auto_hw_data.S for any remaining undefined symbols
    # Put arenas_o and shim_objs FIRST so they win with --allow-multiple-definition
    base_objs = [str(arenas_o), str(mem_o)] + [str(o) for o in shim_objs] + [str(o) for o in active_src_objs]
    t0 = time.time()
    defined, undef = scan_symbols(base_objs)
    # Remove host imports (env) from undef
    host_imports = {
        "psz_host_log", "psz_host_log_hex", "psz_host_stub_hit", "psz_host_vblank_wait",
        "psz_host_get_ticks_lo", "psz_host_get_ticks_hi",
        "psz_host_fs_open", "psz_host_fs_open_by_id", "psz_host_fs_close",
        "psz_host_fs_read", "psz_host_fs_seek", "psz_host_fs_size", "psz_host_fs_tell",
        "psz_host_overlay_load", "psz_host_save_read", "psz_host_save_write", "psz_host_touch_read",
        "psz_host_gx_fifo", "psz_host_debug_flags",
        "psz_host_net_host", "psz_host_net_scan", "psz_host_net_join",
        "psz_host_net_disconnect", "psz_host_net_set_entry",
        "psz_host_net_send", "psz_host_net_poll",
        "psz_host_snd_init", "psz_host_snd_open_sdat", "psz_host_snd_select_sdat",
        "psz_host_snd_play_seq", "psz_host_snd_play_seqarc", "psz_host_snd_play_strm",
        "psz_host_snd_stop", "psz_host_snd_stop_all", "psz_host_snd_set_vol",
        "psz_host_snd_set_pan", "psz_host_snd_set_master_vol", "psz_host_snd_is_active",
        "psz_host_snd_var", "psz_host_fps_mode",
    }
    # Remove host imports (env) and WASM linker-reserved globals from undef
    wasm_reserved = {
        "__stack_pointer", "__indirect_function_table", "__linear_memory",
        "__memory_base", "__table_base", "__tls_base", "__tls_size", "__tls_align",
    }
    undef = [s for s in undef if s not in host_imports and s not in wasm_reserved]
    print(f"[OK] symbol scan: {len(defined)} defined, {len(undef)} remaining undefined ({time.time() - t0:.1f}s)")

    # Generate auto_stubs.c (functions) and auto_hw_data.c (remaining hardware DAT_* globals)
    stub_c_lines = [
        "/* Auto-generated diagnostic stubs for unimplemented/gap symbols. */",
        '#include "port_host_api.h"',
        "",
    ]
    data_stubs = []
    fn_stubs = []
    for sym in undef:
        if sym.startswith(("DAT_", "G_", "D_", "UNK_", "data_", "ARR_", "A_", "B_", "END_", "PTR_", "lbl_")):
            data_stubs.append(sym)
        elif sym.startswith("func_") and f"FUN_{sym[5:]}" in defined:
            # Direct alias to existing FUN_xxxxxxxx!
            target = f"FUN_{sym[5:]}"
            stub_c_lines.append(f"extern u32 {target}(u32, u32, u32, u32);")
            stub_c_lines.append(f"u32 {sym}(u32 a, u32 b, u32 c, u32 d) {{ return {target}(a, b, c, d); }}")
        elif sym == "g_FUN_020c2fc8" and "FUN_020c2fc8" in defined:
            stub_c_lines.append("extern void FUN_020c2fc8(void);")
            stub_c_lines.append("void g_FUN_020c2fc8(void) { FUN_020c2fc8(); }")
        else:
            fn_stubs.append(sym)
            # C++ mangled names need asm label so C can define them!
            if sym.startswith("_Z"):
                safe = "stub_" + re.sub(r"[^A-Za-z0-9_]", "_", sym)
                stub_c_lines.append(f'u32 {safe}(u32 a, u32 b, u32 c, u32 d) __asm__("{sym}");')
                stub_c_lines.append(f'u32 {safe}(u32 a, u32 b, u32 c, u32 d) {{ (void)a;(void)b;(void)c;(void)d; psz_host_stub_hit((u32)(unsigned long)"{sym}"); return 0; }}')
            else:
                stub_c_lines.append(f'u32 {sym}(u32 a, u32 b, u32 c, u32 d) {{ (void)a;(void)b;(void)c;(void)d; psz_host_stub_hit((u32)(unsigned long)"{sym}"); return 0; }}')

    for ds in data_stubs:
        stub_c_lines.append(f"unsigned char {ds}[256];")

    stub_c = BUILD / "auto_stubs.c"
    stub_o = BUILD / "auto_stubs.o"
    stub_c.write_text("\n".join(stub_c_lines) + "\n", encoding="utf-8")
    run_step(f"compile auto_stubs.c ({len(fn_stubs)} fn stubs, {len(data_stubs)} hw data)", [
        WASM_CLANG, "--target=wasm32-unknown-unknown", "-c", "-O2", "-Wno-everything",
        f"-I{REPO / 'port/shim'}", str(stub_c), "-o", str(stub_o),
    ])

    # 5. Link psz_game.wasm (128 MiB linear memory so DS MMIO/VRAM/Pal/OAM sit at exact addresses!)
    # CRITICAL wasm-ld ordering: place defining .o files for all functions referenced by
    # psz_data_mem_wasm_typed.c BEFORE mem_o and BEFORE other src .o files, so any earlier
    # mismatched extern caller cannot poison the symbol's table index to 0!
    _ref_fns = set(re.findall(r"&(FUN_[A-Za-z0-9_]+)\b", typed_mem_c))
    _table_src_objs = [str(o) for o in active_src_objs if o.stem in _ref_fns]
    _other_src_objs = [str(o) for o in active_src_objs if o.stem not in _ref_fns]
    all_link_objs = [str(arenas_o)] + [str(o) for o in shim_objs] + _table_src_objs + [str(mem_o)] + _other_src_objs + [str(stub_o)]
    rsp = BUILD / "link_all.rsp"
    rsp.write_text("\n".join(all_link_objs) + "\n", encoding="utf-8")
    wasm_out = BUILD / "psz_game.wasm"
    run_step("wasm-ld -> psz_game.wasm", [
        WASM_LD,
        "--no-entry",
        "--no-gc-sections",
        "--allow-multiple-definition",
        "--global-base=1048576",
        "--initial-memory=134217728",
        "--max-memory=134217728",
        "--export=psz_boot_init",
        "--export=psz_boot_frame",
        "--export=psz_boot_shutdown",
        "--export=psz_verify_tick",
        "--export=psz_verify_set_chaos",
        "--export=psz_port_query_frontend_ui",
        "--export=psz_port_query_field_map",
        "--export=psz_port_query_shop_ui",
        "--export=psz_port_query_submenu_ui",
        "--export=psz_port_query_quick_weapons",
        "--export=psz_port_quick_equip_weapon",
        "--export=psz_port_play_ui_sfx",
        "--export=psz_port_lobby_action",
        "--export=psz_port_set_analog",
        "--export=psz_port_set_camera_opts",
        "--export=psz_port_set_extra_btns",
        "--export=psz_port_inject_name_key",
        "--export=psz_port_consume_options_request",
        "--export=psz_port_arena_count",
        "--export=psz_port_arena_ptr",
        "--export=psz_port_arena_rom_size",
        "--export=psz_port_arena_total_size",
        "--export=psz_port_set_arena_meta",
        "--export=psz_port_apply_relocs",
        f"@{rsp}",
        "-o", str(wasm_out),
    ])
    print(f"     psz_game.wasm size: {wasm_out.stat().st_size / (1024*1024):.2f} MiB")

    # 6. Translate psz_game.wasm -> 16 parallel C files via wasm2c!
    for old in W2C_DIR.glob("psz_game*"):
        old.unlink()
    w2c_base = W2C_DIR / "psz_game.c"
    run_step("wasm2c --num-outputs=16", [
        WASM2C, str(wasm_out),
        "--module-name=psz_game",
        "--num-outputs=16",
        "-o", str(w2c_base),
    ])

    # 6.5. Rewrite wasm-ld's UNREACHABLE signature_mismatch stubs into real ARM-AAPCS trampolines,
    # and make CHECK_CALL_INDIRECT ARM-AAPCS-permissive (checks bounds + non-NULL func, matching ARM32/arm64 ABI)!
    t0 = time.time()
    impl_h_path = W2C_DIR / "psz_game-impl.h"
    impl_h = impl_h_path.read_text(encoding="utf-8")
    impl_h_patched = re.sub(
        r"#define CHECK_CALL_INDIRECT\(table, ft, x\)[^\n]*\\\n[^\n]*\\\n[^\n]*",
        "extern void psz_log_call_indirect_fail(unsigned int idx, unsigned int table_size);\n#define CHECK_CALL_INDIRECT(table, ft, x) \\\n  (LIKELY((x) < (table).size && (table).data[x].func != NULL) || (psz_log_call_indirect_fail((unsigned int)(x), (unsigned int)(table).size), TRAP(CALL_INDIRECT), 0))",
        impl_h,
        count=1,
    )
    # Match ARM9 / CodeWarrior _s32_div_f (0x0200a3a0) & _u32_div_f (0x0200a5ac) exact semantics:
    # on retail DS hardware, divide-by-zero (e.g. FUN_0207aa84 point-blank Rafoie, #97/#99/#107)
    # does NOT trap: quotient = numerator (x), remainder = 0, and INT_MIN / -1 wraps to INT_MIN.
    impl_h_patched = re.sub(
        r"#define DIV_S\(ut, min, x, y\)[^\n]*\\\n[^\n]*TRAP\(DIV_BY_ZERO\)[^\n]*\\\n[^\n]*TRAP\(INT_OVERFLOW\)[^\n]*\\\n[^\n]*",
        "#define DIV_S(ut, min, x, y)                                  \\\n"
        "  ((UNLIKELY((y) == 0))                  ? (ut)(x)            \\\n"
        "   : (UNLIKELY((x) == min && (y) == -1)) ? (ut)(min)          \\\n"
        "                                         : (ut)((x) / (y)))",
        impl_h_patched,
        count=1,
    )
    impl_h_patched = re.sub(
        r"#define REM_S\(ut, min, x, y\)[^\n]*\\\n[^\n]*TRAP\(DIV_BY_ZERO\)[^\n]*\\\n[^\n]*\\\n[^\n]*",
        "#define REM_S(ut, min, x, y)                                 \\\n"
        "  ((UNLIKELY((y) == 0))                  ? (ut)0             \\\n"
        "   : (UNLIKELY((x) == min && (y) == -1)) ? (ut)0             \\\n"
        "                                         : (ut)((x) % (y)))",
        impl_h_patched,
        count=1,
    )
    impl_h_patched = re.sub(
        r"#define DIVREM_U\(op, x, y\)[^\n]*\\\n[^\n]*TRAP\(DIV_BY_ZERO\)[^\n]*\n\n#define DIV_U\(x, y\) DIVREM_U\(/, x, y\)\n#define REM_U\(x, y\) DIVREM_U\(%, x, y\)",
        "#define DIVREM_U(op, x, y) \\\n"
        "  ((UNLIKELY((y) == 0)) ? 0 : ((x)op(y)))\n\n"
        "#define DIV_U(x, y) ((UNLIKELY((y) == 0)) ? (x) : ((x) / (y)))\n"
        "#define REM_U(x, y) ((UNLIKELY((y) == 0)) ? 0 : ((x) % (y)))",
        impl_h_patched,
        count=1,
    )
    # Hook 32-bit stores into DS 3D GX engine MMIO [0x04000400, 0x04000600) so our host 3D renderer sees every command!
    store_target = "    wasm_rt_memcpy(MEM_ADDR_MEMOP(mem, addr, sizeof(t1)), &wrapped,    \\\n                   sizeof(t1));                                        \\"
    store_repl = (
        "    wasm_rt_memcpy(MEM_ADDR_MEMOP(mem, addr, sizeof(t1)), &wrapped,    \\\n"
        "                   sizeof(t1));                                        \\\n"
        "    if (sizeof(t1) == 4 && UNLIKELY((u32)(addr - 0x04000400u) < 0x200u)) { \\\n"
        "      extern void psz_gx_mmio_write32(uint8_t *ram, u32 a, u32 v);     \\\n"
        "      psz_gx_mmio_write32(mem->data, (u32)addr, (u32)value);           \\\n"
        "    }                                                                  \\"
    )
    if store_target in impl_h_patched:
        impl_h_patched = impl_h_patched.replace(store_target, store_repl, 1)
    if impl_h_patched != impl_h:
        impl_h_path.write_text(impl_h_patched, encoding="utf-8")
        impl_h = impl_h_patched
    proto_re = re.compile(r"^(void|u32|u64|f32|f64)\s+(w2c_psz__game_([A-Za-z0-9_]+))\(([^)]*)\);", re.M)
    real_protos = {}
    real_protos_norm = {}
    for m in proto_re.finditer(impl_h):
        ret_t, full_name, short_name, params_s = m.group(1), m.group(2), m.group(3), m.group(4)
        if short_name.startswith("signature_mismatch0x3A"):
            continue
        p_types = [p.strip() for p in params_s.split(",") if p.strip()][1:]  # drop instance*
        entry = (ret_t, full_name, p_types)
        real_protos[short_name] = entry
        real_protos_norm[short_name.replace("0x5F", "_")] = entry

    def adapt_args(caller_types, callee_types):
        """Map caller wasm params (var_p0..) to callee types using ARM AAPCS 32-bit word packing."""
        # Flatten caller params into 32-bit register words
        words = []
        for idx, ct in enumerate(caller_types):
            vn = f"var_p{idx}"
            if ct == "u32":
                words.append(vn)
            elif ct == "u64":
                words.append(f"(u32)({vn} & 0xffffffffu)")
                words.append(f"(u32)({vn} >> 32)")
            elif ct == "f32":
                words.append(f"((union {{ f32 f; u32 u; }}){{ .f = {vn} }}).u")
            elif ct == "f64":
                words.append(f"(u32)(((union {{ f64 d; u64 u; }}){{ .d = {vn} }}).u & 0xffffffffu)")
                words.append(f"(u32)(((union {{ f64 d; u64 u; }}){{ .d = {vn} }}).u >> 32)")
            else:
                words.append("0u")
        out_args = ["instance"]
        wi = 0
        for dt in callee_types:
            if dt == "u32":
                out_args.append(words[wi] if wi < len(words) else "0u")
                wi += 1
            elif dt == "u64":
                lo = words[wi] if wi < len(words) else "0u"
                hi = words[wi + 1] if wi + 1 < len(words) else "0u"
                out_args.append(f"(((u64)({hi}) << 32) | (u64)({lo}))")
                wi += 2
            elif dt == "f32":
                w = words[wi] if wi < len(words) else "0u"
                out_args.append(f"((union {{ u32 u; f32 f; }}){{ .u = {w} }}).f")
                wi += 1
            elif dt == "f64":
                lo = words[wi] if wi < len(words) else "0u"
                hi = words[wi + 1] if wi + 1 < len(words) else "0u"
                out_args.append(f"((union {{ u64 u; f64 d; }}){{ .u = (((u64)({hi}) << 32) | (u64)({lo})) }}).d")
                wi += 2
            else:
                out_args.append("0")
        return ", ".join(out_args)

    stub_fn_re = re.compile(
        r"^(void|u32|u64|f32|f64)\s+(w2c_psz__game_signature_mismatch0x3A([A-Za-z0-9_]+))\(([^)]*)\)\s*\{\n(.*?)\n\}",
        re.M | re.S,
    )
    bitcast_fn_re = re.compile(
        r"^(void|u32|u64|f32|f64)\s+(w2c_psz__game_0x2EL([A-Za-z0-9_]+)_bitcast(?:0x2E\d+)?)\(([^)]*)\)\s*\{\n(.*?)\n\}",
        re.M | re.S,
    )
    patched_cnt = 0
    bitcast_cnt = 0
    missed_cnt = 0
    for cf in sorted(W2C_DIR.glob("psz_game_*.c")):
        txt = cf.read_text(encoding="utf-8")
        if "signature_mismatch0x3A" not in txt:
            continue

        def emit_adapter(c_ret, stub_full, raw_target, params_s):
            nonlocal missed_cnt
            # Strip trailing wasm2c dedup suffix (0x2E1 for .1, or _0/_1) to match real target name
            proto = real_protos.get(raw_target)
            if proto is None:
                proto = real_protos.get(re.sub(r"0x2E\d+$", "", raw_target))
            if proto is None:
                proto = real_protos.get(re.sub(r"_\d+$", "", raw_target))
            if proto is None:
                # Also normalize wasm2c 0x5F escaping (e.g. leading __ vs mid-symbol __)
                norm = re.sub(r"0x2E\d+$", "", raw_target).replace("0x5F", "_")
                proto = real_protos_norm.get(norm) or real_protos_norm.get(re.sub(r"_\d+$", "", norm))
            if proto is None:
                missed_cnt += 1
                return None
            t_ret, t_full, t_params = proto
            c_params = [p.strip().split()[0] for p in params_s.split(",") if p.strip()][1:]
            # ARM EABI / mwccarm 4-byte single-field struct (Fx) sret ABI bridge:
            # In mwccarm, `Fx fn(a, b)` passes hidden sret in r0 (`void fn(u32 *out, a, b)`),
            # whereas clang-wasm32 returns `u32` directly (`u32 fn(a, b)`). Allocate a
            # 16-byte scratch slot on the WASM linear stack, pass it as `out`, and load *out!
            if (
                c_ret == "u32"
                and t_ret == "void"
                and len(c_params) + 1 == len(t_params)
                and raw_target in {"FUN_020bc5cc", "FUN_020bc610", "FUN_02086d60"}
            ):
                sret_args = ", ".join(["instance", "sret_sp"] + [f"var_p{i}" for i in range(len(c_params))])
                return (
                    f"{c_ret} {stub_full}({params_s}) {{\n"
                    f"  FUNC_PROLOGUE;\n"
                    f"  u32 sret_sp = instance->w2c_0x5F_stack_pointer - 16u;\n"
                    f"  instance->w2c_0x5F_stack_pointer = sret_sp;\n"
                    f"  {t_full}({sret_args});\n"
                    f"  u32 rv = i32_load_default32((&instance->w2c_memory)->data, (&instance->w2c_memory)->size, &instance->w2c_memory, (u64)sret_sp);\n"
                    f"  instance->w2c_0x5F_stack_pointer = sret_sp + 16u;\n"
                    f"  FUNC_EPILOGUE;\n"
                    f"  return rv;\n"
                    f"}}"
                )
            call_args = adapt_args(c_params, t_params)
            if c_ret == "void":
                return f"{c_ret} {stub_full}({params_s}) {{\n  FUNC_PROLOGUE;\n  (void){t_full}({call_args});\n  FUNC_EPILOGUE;\n}}"
            elif t_ret == "void":
                return f"{c_ret} {stub_full}({params_s}) {{\n  FUNC_PROLOGUE;\n  {t_full}({call_args});\n  FUNC_EPILOGUE;\n  return 0;\n}}"
            elif c_ret == t_ret:
                return f"{c_ret} {stub_full}({params_s}) {{\n  FUNC_PROLOGUE;\n  {c_ret} rv = {t_full}({call_args});\n  FUNC_EPILOGUE;\n  return rv;\n}}"
            elif c_ret == "u32" and t_ret == "u64":
                return f"{c_ret} {stub_full}({params_s}) {{\n  FUNC_PROLOGUE;\n  u32 rv = (u32){t_full}({call_args});\n  FUNC_EPILOGUE;\n  return rv;\n}}"
            elif c_ret == "u64" and t_ret == "u32":
                return f"{c_ret} {stub_full}({params_s}) {{\n  FUNC_PROLOGUE;\n  u64 rv = (u64){t_full}({call_args});\n  FUNC_EPILOGUE;\n  return rv;\n}}"
            elif c_ret == "f32" and t_ret == "u32":
                return f"{c_ret} {stub_full}({params_s}) {{\n  FUNC_PROLOGUE;\n  union {{ u32 u; f32 f; }} rv; rv.u = {t_full}({call_args});\n  FUNC_EPILOGUE;\n  return rv.f;\n}}"
            elif c_ret == "u32" and t_ret == "f32":
                return f"{c_ret} {stub_full}({params_s}) {{\n  FUNC_PROLOGUE;\n  union {{ f32 f; u32 u; }} rv; rv.f = {t_full}({call_args});\n  FUNC_EPILOGUE;\n  return rv.u;\n}}"
            elif c_ret == "f64" and t_ret == "u64":
                return f"{c_ret} {stub_full}({params_s}) {{\n  FUNC_PROLOGUE;\n  union {{ u64 u; f64 d; }} rv; rv.u = {t_full}({call_args});\n  FUNC_EPILOGUE;\n  return rv.d;\n}}"
            elif c_ret == "u64" and t_ret == "f64":
                return f"{c_ret} {stub_full}({params_s}) {{\n  FUNC_PROLOGUE;\n  union {{ f64 d; u64 u; }} rv; rv.d = {t_full}({call_args});\n  FUNC_EPILOGUE;\n  return rv.u;\n}}"
            else:
                return f"{c_ret} {stub_full}({params_s}) {{\n  FUNC_PROLOGUE;\n  (void){t_full}({call_args});\n  FUNC_EPILOGUE;\n  return 0;\n}}"

        def rep_stub(m):
            nonlocal patched_cnt
            c_ret, stub_full, raw_target, params_s, body = m.group(1), m.group(2), m.group(3), m.group(4), m.group(5)
            if "UNREACHABLE;" not in body:
                return m.group(0)
            out = emit_adapter(c_ret, stub_full, raw_target, params_s)
            if out is None:
                return m.group(0)
            patched_cnt += 1
            return out

        def rep_bitcast(m):
            nonlocal bitcast_cnt
            c_ret, stub_full, raw_target, params_s, body = m.group(1), m.group(2), m.group(3), m.group(4), m.group(5)
            if "signature_mismatch0x3A" not in body:
                return m.group(0)
            out = emit_adapter(c_ret, stub_full, raw_target, params_s)
            if out is None:
                return m.group(0)
            bitcast_cnt += 1
            return out

        new_txt = stub_fn_re.sub(rep_stub, txt)
        new_txt = bitcast_fn_re.sub(rep_bitcast, new_txt)
        if new_txt != txt:
            cf.write_text(new_txt, encoding="utf-8")
    print(f"[OK] Patched {patched_cnt} signature_mismatch + {bitcast_cnt} bitcast trampolines ({missed_cnt} unresolved) in {time.time() - t0:.1f}s")

    if args.w2c_only:
        print(f"\nSUCCESS! Generated & patched wasm2c C sources in {W2C_DIR} in {time.time() - t_total:.1f}s")


if __name__ == "__main__":
    main()
