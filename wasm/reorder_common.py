#!/usr/bin/env python3
"""Reorder VOACAP common blocks so f2c's alignment check passes.

f2c requires natural alignment in COMMON: double (REAL*8/DOUBLE PRECISION/COMPLEX*16)
on 8-byte, single (REAL/INTEGER/LOGICAL/COMPLEX) on 4-byte, CHARACTER on 1-byte.
VOACAP intersperses CHARACTER (often non-multiple-of-4 length) with numerics, which
misaligns everything after. Reordering members [double][single][char] fixes it.

Deterministic by type category, so every declaration site of the same block
reorders identically (the code compiles under gfortran, so types/order are consistent).
"""
import pathlib, re, sys

SRC = pathlib.Path("/home/lu5dx/Documentos/voacapl-src/f2c-src")

# category: 0 = 8-byte (double), 1 = 4-byte (single), 2 = char
def build_type_map(lines):
    tmap = {}
    decl_re = re.compile(
        r'^(INTEGER|REAL|CHARACTER|LOGICAL|DOUBLE\s+PRECISION|COMPLEX)\b(.*)$',
        re.IGNORECASE)
    for line in lines:
        # fixed-form comment: c/C/*/! in COLUMN 1 (NOT after lstrip, or CHARACTER
        # declarations would be mistaken for comments)
        if not line or line[0] in 'cC!*':
            continue
        stripped = line.lstrip()
        # strip statement label (digits at start of fixed-form line)
        m = decl_re.match(stripped)
        if not m:
            continue
        kw = m.group(1).upper().replace(' ', '')
        rest = m.group(2)
        size = None
        m2 = re.match(r'\*(\d+)', rest)
        if m2:
            size = int(m2.group(1))
            rest = rest[m2.end():]
        # category
        if kw == 'CHARACTER':
            cat = 2
        elif kw == 'REAL' and size == 8:
            cat = 0
        elif kw == 'DOUBLEPRECISION':
            cat = 0
        elif kw == 'COMPLEX' and size == 16:
            cat = 0
        else:
            cat = 1
        # parse variable list (rest like " method, montha(10)" or " rec_dir*8,rec_file*12")
        for var in rest.split(','):
            var = var.strip()
            if not var:
                continue
            # drop anything after '(' array dims, and any *N per-var size
            var = re.sub(r'\(.*', '', var)
            var = re.sub(r'\*\d+', '', var).strip()
            if var:
                tmap[var.lower()] = cat
    return tmap

def is_continuation(line):
    # fixed-form: column 6 (index 5) non-blank and non-'0' => continuation
    if len(line) >= 6:
        ch = line[5]
        if ch not in (' ', '0'):
            # not a comment line in col 1
            if line and line[0] not in 'cC!*':
                return True
    return False

def classify(name, tmap):
    base = name.lower().strip()
    # strip array dims (should already be gone, but be safe)
    base = re.sub(r'\(.*', '', base)
    return tmap.get(base, 1)  # implicit type -> 4-byte (integer or real)

def reorder_members(members, tmap):
    # members is list of raw strings like "method", "montha(10)"
    groups = {0: [], 1: [], 2: []}
    for mem in members:
        mem = mem.strip()
        if not mem:
            continue
        name = re.sub(r'\(.*', '', mem).strip()
        groups[classify(name, tmap)].append(mem)
    return groups[0] + groups[1] + groups[2]

def reflow_common(blockname, members):
    """Re-emit a COMMON statement, wrapping with ','-leading continuation lines."""
    lines = []
    header = f"      COMMON /{blockname}/"
    cur = header
    for mem in members:
        add = mem if cur == header else "," + mem
        if len(cur) + len(add) > 66:
            lines.append(cur)
            cur = "     +     ," + mem
        else:
            cur += add
    if cur:
        lines.append(cur)
    return lines

COMMON_START = re.compile(r'^(\s*\d*)?\s*COMMON\s+/([A-Za-z0-9_]+)/', re.IGNORECASE)

def reorder_file(path):
    lines = path.read_text().split('\n')
    tmap = build_type_map(lines)
    out = []
    i = 0
    n = len(lines)
    changed = False
    while i < n:
        line = lines[i]
        m = COMMON_START.match(line)
        if not m:
            out.append(line)
            i += 1
            continue
        blockname = m.group(2)
        # first member text = everything after "COMMON /name/"
        first = line[m.end():]
        # gather members across continuations
        member_text = [first]
        j = i + 1
        while j < n and is_continuation(lines[j]):
            member_text.append(lines[j][6:] if len(lines[j]) > 6 else '')
            j += 1
        # parse members: strip comments (!...) per line, then join and split on comma
        raw = ' '.join(re.sub(r'!.*', '', t) for t in member_text)
        members = [x.strip() for x in raw.split(',') if x.strip()]
        newmembers = reorder_members(members, tmap)
        if newmembers != members:
            changed = True
        out.extend(reflow_common(blockname, newmembers))
        i = j
    if changed:
        path.write_text('\n'.join(out) + '\n')
    return changed

def main():
    total = 0
    for f in sorted(SRC.rglob('*.f')):
        if reorder_file(f):
            total += 1
            print(f"  reordered: {f.relative_to(SRC)}")
    print(f"\nfiles with reordered common blocks: {total}")

if __name__ == '__main__':
    main()
