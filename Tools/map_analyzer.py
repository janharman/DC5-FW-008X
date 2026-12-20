#!/usr/bin/env python3
"""
Build Analyzer for GNU ld .map files (STM32CubeIDE-like).

Shows a tree: memory region -> output section -> object file -> symbol,
with sizes and percentages.

Usage:
    python Tools/map_analyzer.py Debug_DLL/DC5F008X.map [options]

Options:
    --region NAME   show only one memory region (e.g. FLASH, RAM)
    --top N         max symbols listed per file (default 10, 0 = all)
    --min N         hide symbols smaller than N bytes (default 0)
    --flat          flat list of biggest symbols instead of a tree
"""
import argparse
import re
import sys
from collections import defaultdict


def human(n):
    if n >= 1024 and n % 1024 == 0:
        return f"{n // 1024} KB"
    if n >= 10240:
        return f"{n / 1024:.1f} KB"
    return f"{n} B"


def parse_map(path):
    with open(path, encoding="utf-8", errors="replace") as fh:
        lines = fh.read().splitlines()

    # ---- Memory Configuration ----
    regions = []  # (name, origin, length)
    in_mem = False
    for ln in lines:
        if ln.startswith("Memory Configuration"):
            in_mem = True
            continue
        if in_mem:
            if ln.startswith("Linker script"):
                break
            m = re.match(r"^(\S+)\s+(0x[0-9a-fA-F]+)\s+(0x[0-9a-fA-F]+)", ln)
            if m and m.group(1) != "*default*":
                regions.append((m.group(1), int(m.group(2), 16), int(m.group(3), 16)))

    # ---- Linker script and memory map ----
    try:
        start = next(i for i, ln in enumerate(lines) if ln.startswith("Linker script and memory map"))
    except StopIteration:
        sys.exit("error: 'Linker script and memory map' not found in map file")

    out_sections = []  # dicts: name, vma, size, lma, symbols=[(name, addr, size, obj)]
    cur = None
    pending = None  # wrapped long input-section name

    re_out = re.compile(r"^(\.[\w.]+)\s+(0x[0-9a-fA-F]+)\s+(0x[0-9a-fA-F]+)(?:\s+load address\s+(0x[0-9a-fA-F]+))?")
    re_out_name_only = re.compile(r"^(\.[\w.]+)\s*$")
    re_in = re.compile(r"^ ([\.\*][\S]*)\s+(0x[0-9a-fA-F]+)\s+(0x[0-9a-fA-F]+)\s*(\S.*)?$")
    re_in_cont = re.compile(r"^\s+(0x[0-9a-fA-F]+)\s+(0x[0-9a-fA-F]+)\s*(\S.*)?$")
    re_fill = re.compile(r"^ \*fill\*\s+(0x[0-9a-fA-F]+)\s+(0x[0-9a-fA-F]+)")

    pending_out = None
    for ln in lines[start + 1:]:
        if ln.startswith("OUTPUT(") or ln.startswith("Cross Reference"):
            break

        if pending_out is not None:  # wrapped output-section header
            m = re.match(r"^\s+(0x[0-9a-fA-F]+)\s+(0x[0-9a-fA-F]+)(?:\s+load address\s+(0x[0-9a-fA-F]+))?", ln)
            if m:
                cur = dict(name=pending_out, vma=int(m.group(1), 16), size=int(m.group(2), 16),
                           lma=int(m.group(3), 16) if m.group(3) else None, symbols=[])
                out_sections.append(cur)
            pending_out = None
            continue

        if pending is not None:  # wrapped input-section name
            m = re_in_cont.match(ln)
            if m and cur is not None:
                obj = (m.group(3) or "").strip()
                cur["symbols"].append((pending, int(m.group(1), 16), int(m.group(2), 16), obj))
            pending = None
            continue

        if ln and not ln.startswith(" "):
            m = re_out.match(ln)
            if m:
                cur = dict(name=m.group(1), vma=int(m.group(2), 16), size=int(m.group(3), 16),
                           lma=int(m.group(4), 16) if m.group(4) else None, symbols=[])
                out_sections.append(cur)
                continue
            m = re_out_name_only.match(ln)
            if m:
                pending_out = m.group(1)
                continue
            cur = None
            continue

        if cur is None or not ln.startswith(" "):
            continue

        m = re_fill.match(ln)
        if m:
            cur["symbols"].append(("*fill*", int(m.group(1), 16), int(m.group(2), 16), "(padding)"))
            continue

        m = re_in.match(ln)
        if m:
            obj = (m.group(4) or "").strip()
            cur["symbols"].append((m.group(1), int(m.group(2), 16), int(m.group(3), 16), obj))
            continue

        # input-section name alone on its line (too long), addr/size on next line
        if re.match(r"^ [\.\*]\S+\s*$", ln):
            pending = ln.strip()

    return regions, out_sections


def sym_name(section_name):
    """'.text.TaskMgr' -> 'TaskMgr'; '.rodata.FanMode' -> 'FanMode'."""
    parts = section_name.split(".")
    return parts[-1] if len(parts) > 2 else section_name


def obj_label(obj):
    if not obj:
        return "(linker)"
    obj = obj.replace("\\", "/")
    if "(" in obj:  # archive(member.o)
        ar, member = obj.rstrip(")").rsplit("(", 1)
        return f"{ar.rsplit('/', 1)[-1]}({member})"
    return obj.rsplit("/", 1)[-1]


def main():
    ap = argparse.ArgumentParser(description="GNU ld map file analyzer")
    ap.add_argument("mapfile")
    ap.add_argument("--region")
    ap.add_argument("--top", type=int, default=10)
    ap.add_argument("--min", type=int, default=0)
    ap.add_argument("--flat", action="store_true")
    args = ap.parse_args()

    regions, sections = parse_map(args.mapfile)

    def find_region(addr):
        for name, org, length in regions:
            if org <= addr < org + length:
                return name
        return None

    # region -> section -> obj -> [(symbol, size)]
    tree = defaultdict(lambda: defaultdict(lambda: defaultdict(list)))
    region_used = defaultdict(int)

    for sec in sections:
        if sec["size"] == 0:
            continue
        targets = set()
        r = find_region(sec["vma"])
        if r:
            targets.add(r)
        if sec["lma"] is not None:  # e.g. .data: VMA in RAM, LMA in FLASH
            r2 = find_region(sec["lma"])
            if r2:
                targets.add(r2)
        for r in targets:
            region_used[r] += sec["size"]
            for name, addr, size, obj in sec["symbols"]:
                if size == 0:
                    continue
                tree[r][sec["name"]][obj_label(obj)].append((sym_name(name), size))

    if args.flat:
        flat = []
        for r, secs in tree.items():
            if args.region and r != args.region:
                continue
            for s, objs in secs.items():
                for o, syms in objs.items():
                    for n, sz in syms:
                        flat.append((sz, n, o, s, r))
        flat.sort(reverse=True)
        print(f"{'Size':>9}  {'Symbol':<42} {'File':<28} {'Section':<16} Region")
        for sz, n, o, s, r in flat[: args.top or None]:
            print(f"{sz:>9}  {n:<42} {o:<28} {s:<16} {r}")
        return

    for rname, org, length in regions:
        if args.region and rname != args.region:
            continue
        used = region_used.get(rname, 0)
        if used == 0 and args.region is None:
            continue
        pct = f" ({100 * used / length:.1f}%)" if length else ""
        print(f"\n{rname}  [0x{org:08x}, {human(length)}]  used {human(used)}{pct}")

        secs = sorted(tree[rname].items(), key=lambda kv: -sum(sz for syms in kv[1].values() for _, sz in syms))
        for sname, objs in secs:
            sec_total = sum(sz for syms in objs.values() for _, sz in syms)
            if sec_total < args.min:
                continue
            print(f"  {sname}  {human(sec_total)}")
            files = sorted(objs.items(), key=lambda kv: -sum(sz for _, sz in kv[1]))
            for fname, syms in files:
                f_total = sum(sz for _, sz in syms)
                if f_total < args.min:
                    continue
                print(f"    {fname:<40} {human(f_total):>10}")
                syms = sorted(syms, key=lambda t: -t[1])
                shown = syms[: args.top] if args.top else syms
                for n, sz in shown:
                    if sz < args.min:
                        break
                    print(f"      {n:<42} {sz:>8} B")
                rest = syms[len(shown):]
                if rest:
                    print(f"      ... (+{len(rest)} more, {sum(sz for _, sz in rest)} B)")


if __name__ == "__main__":
    main()
