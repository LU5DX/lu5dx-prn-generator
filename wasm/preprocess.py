#!/usr/bin/env python3
"""Preprocess voacapl Fortran (F77 + 3 trivial F90 modules) into pure F77 for f2c.

Steps:
  1. strip CR (CRLF -> LF)
  2. resolve cpp conditionals (#ifdef _WIN / _WIN32 / #if defined(VERSION)) -> all false on Linux
  3. expand Fortran INCLUDE 'x.hdr' (no nesting) and skip INCLUDE <...> (Windows-only)
  4. convert `use voacapl_defs` / `use crun_directory` / `use cversn` -> F77 common/parameter
"""
import pathlib, re, sys, shutil

SRC = pathlib.Path("/home/lu5dx/Documentos/voacapl-src/src")
OUT = pathlib.Path("/home/lu5dx/Documentos/voacapl-src/f2c-src")

MODULE_INCS = {
    "voacapl_defs": (
        "c ---- converted from module voacapl_defs ----\n"
        "      character*1 PATH_SEPARATOR\n"
        "      integer MAX_AREA_MONTHS\n"
        "      character*16 VOACAPL_VERSION\n"
        "      parameter (PATH_SEPARATOR='/')\n"
        "      parameter (MAX_AREA_MONTHS=25)\n"
        "      parameter (VOACAPL_VERSION='Test')\n"
    ),
    "crun_directory": (
        "c ---- converted from module crun_directory ----\n"
        "      integer VOA_PATH_LEN\n"
        "      parameter (VOA_PATH_LEN=128)\n"
        "      character*128 run_directory\n"
        "      character*128 root_directory\n"
        "      character*128 area_directory\n"
        "      character*128 area_inv_directory\n"
        "      common /crun_directory/ run_directory, root_directory,\n"
        "     +     area_directory, area_inv_directory\n"
    ),
    "cversn": (
        "c ---- converted from module cversn ----\n"
        "      character*8 versn\n"
        "      common /cversn/ versn\n"
    ),
}

# cpp conditionals that are all FALSE on Linux
CPP_IF = re.compile(r'^\s*#\s*(ifdef|ifndef|if)\b(.*)$')
CPP_ELSE = re.compile(r'^\s*#\s*(else|elif)\b')
CPP_ENDIF = re.compile(r'^\s*#\s*endif\b')
CPP_OTHER = re.compile(r'^\s*#\s*(define|undef|include|error|pragma)\b')

def resolve_cpp(lines):
    """Drop cpp directives; since every #if is false on Linux, drop then-branch, keep else-branch."""
    out = []
    # state: list of dicts {in_false_branch: bool, seen_else: bool, active: bool}
    # active = whether current lines are emitted. Start True.
    # stack of (condition_true, seen_else)
    stack = []
    active = True  # active at top level

    for raw in lines:
        line = raw.rstrip('\n')
        m_if = CPP_IF.match(line)
        m_else = CPP_ELSE.match(line)
        m_endif = CPP_ENDIF.match(line)
        if m_if:
            directive = m_if.group(1)
            cond = m_if.group(2).strip()
            # evaluate: only `defined(X)` or bare identifier
            def true(cond):
                if cond.startswith("defined"):
                    name = re.search(r'defined\s*\(?\s*(\w+)', cond).group(1)
                    return name in ("_WIN", "_WIN32", "WIN32", "_MSC_VER", "VERSION") and name in ("__linux__", "__unix__")  # always false here
                # bare identifier
                name = cond.strip()
                return name in ("__linux__", "__unix__", "__GNUC__")
            condition_true = (directive == "ifndef") ^ true(cond) if directive in ("ifndef",) else true(cond)
            # push: we are now inside. If condition false, skip until else.
            stack.append({"cond_true": condition_true, "seen_else": False})
            # determine current active
            active = condition_true
            continue
        if m_else:
            if stack:
                top = stack[-1]
                if not top["seen_else"]:
                    active = (not top["cond_true"])
                    top["seen_else"] = True
                else:
                    active = False
            continue
        if m_endif:
            if stack:
                stack.pop()
                active = True if not stack else True
                # recompute active: at top level True; else depends on enclosing
                # simplest: recompute from remaining stack (all our blocks are simple)
                active = True
                for s in stack:
                    if not s["seen_else"]:
                        active = s["cond_true"]
                    else:
                        active = (not s["cond_true"])
            continue
        if CPP_OTHER.match(line):
            continue  # drop #define/#undef etc
        if active:
            out.append(line)
    return out

def expand_includes(lines, curdir):
    """Expand INCLUDE 'file' (search curdir then voacapw dir). Skip INCLUDE <...>."""
    out = []
    inc_re = re.compile(r"^(\s*)INCLUDE\s+'([^']+)'\s*$", re.IGNORECASE)
    inc_angle = re.compile(r"^\s*INCLUDE\s*<", re.IGNORECASE)
    for line in lines:
        m = inc_re.match(line)
        if m:
            fname = m.group(2)
            target = None
            for base in (curdir, SRC / "voacapw"):
                p = base / fname
                if p.is_file():
                    target = p
                    break
            if target is None:
                sys.stderr.write(f"  !! INCLUDE not found: {fname} (from {curdir})\n")
                out.append(line)
                continue
            sub = target.read_text().replace('\r', '').splitlines()
            out.extend(expand_includes(sub, target.parent))
            continue
        if inc_angle.match(line):
            continue  # skip Windows-only INCLUDE <WINDOWS.INS>
        out.append(line)
    return out

USE_RE = re.compile(r"^(\s*)use\s+(\w+)\s*$", re.IGNORECASE)
# routine boundary: subroutine/function/program keyword followed by a NAME
# (not '='; avoids matching `PROGRAM=exe` as a variable). Also block data.
USE_SCOPE_RESET = re.compile(
    r"^\s*(subroutine|function|program)\s+[A-Za-z]|^\s*block\s*data\b", re.IGNORECASE)

def convert_uses(lines):
    out = []
    seen = set()  # modules already injected in the current routine scope
    for line in lines:
        if USE_SCOPE_RESET.match(line):
            seen = set()
            out.append(line)
            continue
        m = USE_RE.match(line)
        if m:
            mod = m.group(2).lower()
            if mod in seen:
                continue  # duplicate `use` in the same scope (e.g. re-included via .hdr)
            seen.add(mod)
            if mod in MODULE_INCS:
                out.extend(MODULE_INCS[mod].rstrip('\n').split('\n'))
                continue
            # unknown use -> leave (will fail loudly in f2c)
            out.append(line)
            continue
        out.append(line)
    return out

# ---- F90 string intrinsics -> F77 (voa_lib already has lenchar) ----
TRIM_RE = re.compile(r"\btrim\s*\(\s*([A-Za-z][A-Za-z0-9_]*)\s*\)", re.IGNORECASE)
LEN_TRIM_RE = re.compile(r"\blen_trim\s*\(\s*([A-Za-z][A-Za-z0-9_]*)\s*\)", re.IGNORECASE)
LEN_OF_TRIM_RE = re.compile(r"\blen\s*\(\s*trim\s*\(\s*([A-Za-z][A-Za-z0-9_]*)\s*\)\s*\)", re.IGNORECASE)

def fix_string_intrinsics(lines):
    out = []
    for line in lines:
        line = LEN_OF_TRIM_RE.sub(lambda m: f"lenchar({m.group(1)})", line)
        line = LEN_TRIM_RE.sub(lambda m: f"lenchar({m.group(1)})", line)
        line = TRIM_RE.sub(lambda m: f"{m.group(1)}(1:lenchar({m.group(1)}))", line)
        out.append(line)
    return out

def fix_decl_colons(lines):
    """Convert F90 '::' declarations to F77."""
    out = []
    for line in lines:
        if not line or line[0] in 'cC!*' or '::' not in line:
            out.append(line)
            continue
        indent = line[:len(line) - len(line.lstrip())]
        left, right = line.split('::', 1)
        left = re.sub(r'!.*', '', left).strip()
        right = re.sub(r'!.*', '', right).strip()
        # character(len=N) -> character*N  (N may be a constant expr with nested
        # parens, e.g. max(12+MAX_AREA_MONTHS*7, 90))
        lm = re.match(r'(?i)character\s*\(\s*len\s*=', left)
        if lm:
            # left looks like "character(len=EXPR)" (possibly with trailing content).
            # Walk from after 'len=' to find the matching close of the (len=...) group.
            i = lm.end()
            depth = 1
            k = i
            while k < len(left) and depth > 0:
                if left[k] == '(':
                    depth += 1
                elif left[k] == ')':
                    depth -= 1
                k += 1
            expr = left[i:k - 1].strip()   # inner expression (before outer close)
            rest = left[k:]
            expr = expr.replace('VOA_PATH_LEN', '128').replace('MAX_AREA_MONTHS', '25')
            try:
                expr = str(int(eval(expr)))
            except Exception:
                pass
            left = f"character*{expr}" + rest
        else:
            left = re.sub(r'(?i)\(\s*len\s*=\s*[^)]*\)', '', left)
        has_param = bool(re.search(r'(?i)\bparameter\b', left))
        left = re.sub(r'(?i)\s*,?\s*parameter\b', '', left).strip()
        # split vars, capture =init
        names, inits = [], []
        for v in right.split(','):
            v = v.strip()
            if not v:
                continue
            if '=' in v:
                nm, val = v.split('=', 1)
                names.append(nm.strip())
                inits.append((nm.strip(), val.strip()))
            else:
                names.append(v)
        out.append(indent + f"{left} {', '.join(names)}".rstrip())
        if has_param and inits:
            out.append("      parameter (" + ", ".join(f"{n}={v}" for n, v in inits) + ")")
    return out

def fix_advance(lines):
    """Remove F90 'advance='no'' iocontrol from WRITE statements."""
    out = []
    for line in lines:
        if 'advance' in line.lower():
            line = re.sub(r"(?i)\s*,?\s*advance\s*=\s*'no'", '', line)
        out.append(line)
    return out

def fix_backslash(lines):
    """Double backslashes inside single-quoted string literals.

    f2c has C-style \\ escapes; VOACAP was built with gfortran -fno-backslash,
    so every backslash in a string is literal (e.g. DOS path separators, or
    formfeed='\\n\\f'). Doubling them makes f2c emit the same literal bytes.
    """
    out = []
    for line in lines:
        if not line or line[0] in 'cC*' or '\\' not in line:
            out.append(line)
            continue
        res = []
        in_str = False
        i = 0
        n = len(line)
        while i < n:
            ch = line[i]
            if not in_str:
                if ch == '!':
                    res.append(line[i:])   # inline comment: copy verbatim
                    break
                if ch == "'":
                    in_str = True
                    res.append(ch)
                else:
                    res.append(ch)
            else:
                if ch == "'":
                    if i + 1 < n and line[i + 1] == "'":
                        res.append("''")   # doubled quote inside a string
                        i += 1
                    else:
                        in_str = False
                        res.append(ch)
                elif ch == '\\':
                    res.append('\\\\')
                else:
                    res.append(ch)
            i += 1
        out.append(''.join(res))
    return out

# routine keyword followed by a NAME (not '='; avoids matching `PROGRAM=exe` as a variable)
ROUTINE_HEADER_RE = re.compile(r"^\s*(subroutine|program|function)\s+[A-Za-z]", re.IGNORECASE)

def is_cont(line):
    """fixed-form continuation: column 6 (index 5) non-blank and non-'0', and not a comment."""
    return (len(line) >= 6 and line[5] not in (' ', '0')
            and (not line or line[0] not in 'cC!*'))

def add_lenchar_decl(lines):
    """If lenchar is used, declare it integer external in EVERY routine scope (after any header continuation)."""
    if not any('lenchar(' in l for l in lines):
        return lines
    out = []
    i = 0
    n = len(lines)
    while i < n:
        line = lines[i]
        out.append(line)
        if ROUTINE_HEADER_RE.match(line):
            j = i + 1
            while j < n and is_cont(lines[j]):
                out.append(lines[j])
                j += 1
            out.append("      integer lenchar")
            out.append("      external lenchar")
            i = j
            continue
        i += 1
    return out

# f2c lexer bug: inside an I/O statement (open/read/write), a substring bound of
# the form `name(1:lenchar(name))` breaks when `name` is >= 11 chars ("unbalanced
# quotes/parentheses"). The 4 crun_directory character vars are all >= 13 chars.
# Rename them (globally, consistently) to short names so f2c parses them.
# COMMON blocks match by position, not member name, so this is runtime-neutral.
RENAME = {
    "area_inv_directory": "areainv",
    "area_directory": "areadir",
    "root_directory": "rootdir",
    "run_directory": "rundir",
    "PATH_SEPARATOR": "sep",
    "MAX_AREA_MONTHS": "maxam",
    "VOACAPL_VERSION": "voaver",
    "VOA_PATH_LEN": "vpl",
}

def rename_vars(lines):
    out = []
    for line in lines:
        for old, new in RENAME.items():
            line = re.sub(rf"\b{old}\b", new, line)
        out.append(line)
    return out

# Per-file fixes for the F90 "long tail" that general rules can't express.
# Keys are the OUTPUT relative path (post-rename). Applied after rename_vars.
# Each entry is a (compiled_regex, replacement) pair run over the whole file text.
LONGTAIL = {
    "voacapw/curmuf.f": [
        # declaration-after-DATA: hoist `DIMENSION LX(3)` above the DATA block
        (re.compile(
            r"(      COMMON /CON / D2R, DCL, GAMA, PI, PI2, PIO2, R2D, RZ, VOFL\n)"
            r"(      DATA FQDEL/0\.1/, NFQ/ 4/\n)"
            r"(      DATA AE/0\.5/, A1/0\.5/, A2/0\.5/\n)"
            r"(      DATA DZF/2000\./,BEX/9\.5/\n)"
            r"(c>>>>>A\.S\.\n)"
            r"(      DIMENSION LX\(3\)\n)"
            r"(      DATA LX/2,3,4/\n)"
            r"(c<<<<<[ \t]*\n)"),
            lambda m: (m.group(1) + "      DIMENSION LX(3)\n" + m.group(2)
                       + m.group(3) + m.group(4) + m.group(5)
                       + m.group(7) + m.group(8))),
    ],
    "voacapw/settxr.f": [
        # declaration-after-DATA: move LOGICAL FOUND before DATA LX
        (re.compile(
            r"(      DIMENSION LX\(3\)\n)"
            r"(      DATA LX/1,3,5/\n)"
            r"(      LOGICAL FOUND\n)"),
            r"\1\3\2"),
    ],
    "voacapw/voacapw.f": [
        # logical*1 -> logical (f2c INQUIRE exist= requires a 4-byte LOGICAL)
        (re.compile(r"\blogical\*1\s+doesit\b"), "logical doesit"),
        (re.compile(r"\blogical\*1\s+fexists\b"), "logical fexists"),
        # F90 command-line intrinsics -> libf2c
        (re.compile(r"\bcall\s+get_command_argument\b"), "call getarg"),
        (re.compile(r"\bCOMMAND_ARGUMENT_COUNT\s*\(\s*\)"), "iargc()"),
        # scan("WIAa", c) -> index("WIAa", c)
        (re.compile(r'\bscan\("WIAa",\s*c_arg\(19:19\)\)'), 'index("WIAa", c_arg(19:19))'),
        # position='rewind' (F2003) -> drop
        (re.compile(r",\s*position\s*=\s*'rewind'"), ""),
        # adjustl(ci) -> manual left-justify
        (re.compile(r"^(\s*)ci = adjustl\(ci\)\s*$", re.MULTILINE),
         r"\1nch = lenchar(ci)\n\1ci = ci(nch:)"),
        # bare `exit` (loop exit) -> goto; add target after the loop's `end do`
        (re.compile(r"if \(c_arg\(1:1\)\.ne\.'-'\) exit"),
         "if (c_arg(1:1).ne.'-') goto 2090"),
        (re.compile(r"^(\s*)end do\s*$", re.MULTILINE),
         r"\1end do\n2090  continue"),
        # nested trim(trim(run_directory)//sep//fileout) -> trim last operand
        (re.compile(r"trim\(rundir\(1:lenchar\(rundir\)\)//sep//fileout\)"),
         "rundir(1:lenchar(rundir))//sep//fileout(1:lenchar(fileout))"),
    ],
}

def fix_longtail(lines, relpath):
    if relpath not in LONGTAIL:
        return lines
    text = "\n".join(lines)
    for pat, rep in LONGTAIL[relpath]:
        text = pat.sub(rep, text)
    return text.split("\n")

def preprocess_file(src_file, out_file):
    text = src_file.read_text().replace('\r', '')
    lines = text.split('\n')
    lines = resolve_cpp(lines)
    lines = expand_includes(lines, src_file.parent)
    lines = convert_uses(lines)
    lines = fix_string_intrinsics(lines)
    lines = fix_decl_colons(lines)
    lines = fix_advance(lines)
    lines = fix_backslash(lines)
    lines = rename_vars(lines)
    relpath = str(src_file.relative_to(SRC).with_suffix('.f'))
    lines = fix_longtail(lines, relpath)
    # special-case: lenchar.for must return integer (was implicit REAL)
    if src_file.name.lower() == 'lenchar.for':
        lines = [re.sub(r'(?i)^(\s*)function\s+lenchar\b', r'\1integer function lenchar', l) for l in lines]
    else:
        lines = add_lenchar_decl(lines)
    out_file.parent.mkdir(parents=True, exist_ok=True)
    out_file.write_text('\n'.join(lines) + '\n')

# F90 module files: already inlined via `use` -> common/parameter conversion. Skip them.
# len_trim.for defines a custom len_trim; after len_trim->lenchar conversion it's dead code.
SKIP = {
    "modules/crun_directory.f95",
    "modules/cversn.f95",
    "modules/voacapl_defs.for",
    "wp10dwin/len_trim.for",
    # Dead code: not in any Makefile.am SOURCES (verified via find_dead.py), and
    # their callers are commented out or also dead. Not on the voacapl compute path.
    "voacapw/del_abt.for",
    "voa_lib/gh_exec.for",
    "voa_lib/it_exist.for",
    "wp10dwin/dirgain.for",
    "wp10dwin/getfiles.for",
    "wp10dwin/iant_idx.for",
    "wp10dwin/curnorm.for",
    "wp10dwin/file_nam.for",
    "wp10dwin/getantyp.for",
    "wp10dwin/getdirs.for",
    "voa_lib/lcase.for",
    "voacapw/outbod2.for",
    "voa_lib/set_run.for",
    "voa_lib/ucase.for",
    "voa_lib/yieldit.for",
}

def main():
    if OUT.exists():
        shutil.rmtree(OUT)
    files = sorted(list(SRC.rglob('*.for')) + list(SRC.rglob('*.f95')))
    for f in files:
        rel = f.relative_to(SRC)
        if str(rel) in SKIP:
            continue
        outfile = OUT / rel.with_suffix('.f')
        preprocess_file(f, outfile)
        print(f"  {rel} -> {outfile.relative_to(OUT)}")
    print(f"\nTOTAL: {len(files)} files preprocessed")

if __name__ == "__main__":
    main()
