"""Readable-layer audit (src-readable/): verify each human-readable file
against its byte-matched twin in src/ across arm9 and overlays ov000..ov031.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
import pathlib
import re
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))

from match import (DEFAULT_FLAGS, DSD_EXTRACT, MODULES, apply_flags_marker,
                   body_addr, compare, compile_c, extract_func, symbol_marker,
                   verify_relocs, version_marker)

ROOT = HERE.parent.parent
SRC_ROOT = ROOT / "src"
READ_ROOT = ROOT / "src-readable"

ASM_TOKENS = re.compile(r"\basm\b")
MARKER_FLAGS = "// flags: "
MARKER_VERSION = "// version: "

DECL_RE = re.compile(
    r"^\s*(?:u8|u16|u32|s8|s16|s32|int|unsigned|char|void)\s*\*?\s*"
    r"([A-Za-z_]\w*)\s*(?:;|=|\[)", re.M)
NAME_PROV_RE = re.compile(r"^(?:\s*//|\s*\*\s*)name-prov:\s*([A-Za-z_]\w*)\s*-\s*(.+)$", re.M)
FUNC_NAME_RE = re.compile(r"\bFUN_(?:overlay_\d+__)?[0-9a-fA-F]+\s*\([^)]*\)\s*\{")
OV_NAME_RE = re.compile(r"^FUN_overlay_(\d+)__([0-9a-fA-F]{8})$")
ARM9_NAME_RE = re.compile(r"^FUN_([0-9a-fA-F]{8})$")


def body_local_names(text):
    m = FUNC_NAME_RE.search(text)
    if not m:
        return set()
    body = text[m.end():]
    depth, out = 1, []
    for ch_idx, ch in enumerate(body):
        if ch == '{':
            depth += 1
        elif ch == '}':
            depth -= 1
            if depth == 0:
                break
        elif ch == ';' and depth == 1:
            stmt = body[:ch_idx].rsplit('\n', 1)[-1].strip()
            dm = DECL_RE.match(stmt + ';')
            if dm:
                out.append(dm.group(1))
    return set(out)


def carried_names(read_text, twin_text):
    return body_local_names(read_text) & body_local_names(twin_text)


def name_prov_unacked(read_text, carried):
    prov = dict((m.group(1), m.group(2)) for m in NAME_PROV_RE.finditer(read_text))
    return sorted(n for n in carried if n not in prov)


def read_file(p):
    return p.read_text(encoding="utf-8", errors="replace")


def check_plain_c(name, text):
    if MARKER_FLAGS in text:
        return f"carries {MARKER_FLAGS.strip()!r} - flags are inherited from the twin"
    if MARKER_VERSION in text:
        return f"carries {MARKER_VERSION.strip()!r} - version is inherited from the twin"
    if ASM_TOKENS.search(text):
        return "mentions the inline-assembly keyword - readable files are plain C only"
    if "__asm" in text:
        return "carries __asm - readable files are plain C only"
    return None


def parse_module_and_addr(rp: pathlib.Path):
    name = rp.stem
    m_ov = OV_NAME_RE.match(name)
    if m_ov:
        oid = int(m_ov.group(1))
        addr = int(m_ov.group(2), 16)
        mod = f"ov{oid:03d}"
        return mod, addr
    m_a9 = ARM9_NAME_RE.match(name)
    if m_a9:
        return "arm9", int(m_a9.group(1), 16)
    return None, None


def twin_state(mod, addr, name, twin_path, twin_text):
    flags = apply_flags_marker(DEFAULT_FLAGS, twin_text)
    version = version_marker(twin_text)
    sym = symbol_marker(twin_text, name)
    obj = compile_c(twin_path, version, flags)
    if obj is None:
        return None, f"twin does not COMPILE under its own markers ({version})"
    code, relocs, rinfo = extract_func(obj, sym)
    if code is None:
        return None, f"twin object has no symbol {sym}"
    rel_bin, base = MODULES[mod]
    baddr = body_addr(mod, addr, twin_text)
    tgt = DSD_EXTRACT.joinpath(rel_bin).read_bytes()[
        baddr - base: baddr - base + len(code)]
    thumb = "-thumb" in flags
    ok, ndiff = compare(tgt, code, relocs, verbose=False)
    badrel = [x for x in verify_relocs(baddr, tgt, rinfo, thumb) if x[4] is False]
    if not ok or badrel:
        why = f"twin does not VERIFY (word diff {ndiff}, {len(badrel)} bad relocs)"
        return None, why
    return (code, relocs, rinfo, flags, version, sym), None


def audit_one(rp: pathlib.Path):
    name = rp.stem
    mod, addr = parse_module_and_addr(rp)
    if mod is None:
        return ("fail", name, f"unrecognized readable filename {rp.name}", [])
    twin_path = SRC_ROOT / mod / rp.name
    text = read_file(rp)
    line1 = text.split("\n", 1)[0]
    m = re.match(r"// \S+ - readable\. matched: (\S+\.c)$", line1.rstrip())
    expected_ref = f"src/{mod}/{rp.name}"
    if not m:
        return ("fail", name, f"header line 1 must be '// {name} - readable. matched: {expected_ref}'", [])
    twin_ref = m.group(1)
    if twin_ref != expected_ref:
        return ("fail", name, f"// matched: points at {twin_ref}, expected {expected_ref}", [])
    if not twin_path.is_file():
        return ("skip", name, f"twin {twin_ref} does not exist", [])

    why = check_plain_c(name, text)
    if why:
        return ("fail", name, why, [])

    twin_text = read_file(twin_path)
    st, err = twin_state(mod, addr, name, twin_path, twin_text)
    if err:
        return ("fail", name, err, [])
    code, relocs, rinfo, flags, version, sym = st

    robj = compile_c(rp, version, flags)
    if robj is None:
        return ("fail", name, f"compile failed under twin's flags ({version})", [])
    rcode, rrelocs, rrinfo = extract_func(robj, sym)
    if rcode is None:
        return ("fail", name, f"readable object has no symbol {sym}", [])

    mode = "thumb" if "-thumb" in flags else "arm"
    if rcode != code:
        return ("fail", name,
                f"code bytes differ from twin (readable 0x{len(rcode):x} vs twin 0x{len(code):x}, {mode})", [])
    if rrelocs != relocs:
        return ("fail", name,
                f"reloc OFFSET SET differs from twin (readable {sorted(rrelocs)} vs twin {sorted(relocs)})", [])
    if rrinfo != rinfo:
        return ("fail", name, "reloc ENTRIES differ from twin (types/symbols)", [])

    notes = []
    carried = carried_names(text, twin_text)
    if carried:
        unacked = name_prov_unacked(text, carried)
        notes.append(f"  NAME-AUDIT {name}: carried {sorted(carried)} unacked {unacked if unacked else 'none'}")
        if unacked:
            notes.append(f"    ! {name}: carried name(s) {unacked} lack a name-prov line (procedure 8 item 4)")
    return ("pass", name, (mode, len(code), version), notes)


def collect_targets(paths):
    if not paths:
        out = []
        a9 = READ_ROOT / "arm9"
        if a9.is_dir():
            out.extend(sorted(a9.glob("FUN_*.c")))
        for ov in sorted(READ_ROOT.glob("ov*")):
            if ov.is_dir():
                out.extend(sorted(ov.glob("FUN_*.c")))
        return out
    out = []
    for raw in paths:
        p = pathlib.Path(raw)
        if not p.is_absolute():
            p = ROOT / p
        if p.is_dir():
            out.extend(sorted(p.rglob("FUN_*.c")))
        elif p.is_file():
            out.append(p)
    return out


def main(argv=None):
    ap = argparse.ArgumentParser(description="Byte-verify src-readable/ files against src/ twins")
    ap.add_argument("paths", nargs="*", help="Files or directories to audit (default: all of src-readable/)")
    ap.add_argument("-j", "--jobs", type=int, default=1, help="Parallel worker threads")
    ap.add_argument("-q", "--quiet", action="store_true", help="Only print failures and summary")
    args = ap.parse_args(argv)

    readable = collect_targets(args.paths)
    if not readable:
        print("no readable files found - nothing to audit")
        return

    if args.jobs > 1:
        with ThreadPoolExecutor(max_workers=args.jobs) as ex:
            results = list(ex.map(audit_one, readable))
    else:
        results = [audit_one(rp) for rp in readable]

    passed, failures, skipped = [], [], []
    for kind, name, info, notes in results:
        for n in notes:
            if not args.quiet:
                print(n)
        if kind == "pass":
            passed.append((name, info[0], info[1], info[2]))
        elif kind == "fail":
            failures.append((name, info))
        else:
            skipped.append((name, info))

    if not args.quiet:
        for name, mode, size, version in passed:
            print(f"  OK   {name} (0x{size:x}, {mode}, {version})")
    for name, why in failures:
        print(f"  FAIL {name}: {why}")
    for name, why in skipped:
        print(f"  SKIP {name} ({why})")
    print(f"\nreadable audit: {len(passed)}/{len(readable)} PASS (+{len(skipped)} skipped, {len(failures)} failed)")
    if failures:
        sys.exit(1)


if __name__ == "__main__":
    main()
