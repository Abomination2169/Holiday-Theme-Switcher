#!/usr/bin/env python3
"""Remove DWARF from the packaged mod, without changing its loaded ELF bytes."""
import argparse
import copy
import hashlib
import json
import os
from pathlib import Path
import struct
import subprocess
import tempfile
import zipfile

LIB = "libseasonalthemes.so"
EHDR = struct.Struct("<16sHHIQQQIHHHHHH")
PHDR = struct.Struct("<IIQQQQQQ")
SHDR = struct.Struct("<IIQQQQIIQQ")


def require(condition, message):
    if not condition:
        raise RuntimeError(message)


def elf(data):
    h = EHDR.unpack_from(data)
    require(h[0][:7] == b"\x7fELF\x02\x01\x01" and h[1:3] == (3, 183),
            "Expected a little-endian ARM64 ELF shared object")
    require(h[9] == PHDR.size and h[11] == SHDR.size and h[12] > 0,
            "Unexpected ELF table layout")
    ph = [PHDR.unpack_from(data, h[5] + i * h[9]) for i in range(h[10])]
    sh = [SHDR.unpack_from(data, h[6] + i * h[11]) for i in range(h[12])]
    strings = sh[h[13]]
    names = data[strings[4]:strings[4] + strings[5]]
    section_names = [names[s[0]:names.index(b"\0", s[0])].decode("ascii") for s in sh]
    return h, ph, sh, section_names


def debug_sections(names):
    return {n for n in names if n.startswith((".debug_", ".zdebug_"))}


def verify_runtime(before, after):
    bh, bp, bs, bn = elf(before)
    ah, ap, ass, an = elf(after)
    # The only permitted ELF-header changes describe the nonloaded section table.
    require(bh[:6] + bh[7:12] == ah[:6] + ah[7:12],
            "ELF runtime header changed")
    require(bp == ap, "Program headers changed")
    for p in bp:
        offset, size = p[2], p[5]
        require(offset + size <= len(before) and offset + size <= len(after),
                "Program segment extends beyond file")
        if size:
            start = max(offset, EHDR.size)
            require(before[start:offset + size] == after[start:offset + size],
                    f"Program segment bytes changed at offset {offset:#x}")
    # Preserve section metadata inspected by ELF loaders, including links by name.
    def allocated(sections, names):
        return {
            name: (s[1:6], names[s[6]], names[s[7]] if s[2] & 0x40 else s[7], s[8:])
            for s, name in zip(sections, names) if s[2] & 2
        }
    require(allocated(bs, bn) == allocated(ass, an), "Allocated section metadata changed")
    require(not debug_sections(an), "Debug sections remain")
    require(".symtab" not in bn or ".symtab" in an, "Diagnostic symbol table removed")
    print("Verified: ARM64 ELF header, program headers, program-segment bytes, "
          "allocated sections, dynamic linking, and build ID unchanged")


def optimize(qmod, strip_tool, expected_sha):
    old_size = qmod.stat().st_size
    if expected_sha:
        require(hashlib.sha256(qmod.read_bytes()).hexdigest() == expected_sha,
                "Input QMOD differs from the pinned published release")
    with tempfile.TemporaryDirectory(prefix="strip-qmod-", dir=qmod.parent) as directory:
        tmp = Path(directory)
        with zipfile.ZipFile(qmod) as original:
            infos = original.infolist()
            names = original.namelist()
            require(len(names) == len(set(names)) and LIB in names and "mod.json" in names,
                    "Unexpected QMOD archive contents")
            require(original.testzip() is None, "Input QMOD CRC failure")
            manifest = json.loads(original.read("mod.json"))
            require(manifest["id"] == "seasonalthemes" and manifest["version"] == "1.0.0"
                    and manifest["packageVersion"] == "1.47.0_38915"
                    and LIB in manifest.get("lateModFiles", []), "Unexpected QMOD target")
            before = original.read(LIB)
            _, _, _, section_names = elf(before)
            if not debug_sections(section_names):
                require(expected_sha is None, "Pinned original unexpectedly lacks debug sections")
                print("QMOD already has no DWARF debug sections; nothing to change")
                return
            native = tmp / LIB
            native.write_bytes(before)
            subprocess.run([strip_tool, "--strip-debug", str(native)], check=True)
            after = native.read_bytes()
            verify_runtime(before, after)
            require(len(after) < len(before), "Native library did not shrink")
            candidate = tmp / "optimized.qmod"
            with zipfile.ZipFile(candidate, "w") as output:
                output.comment = original.comment
                for info in infos:
                    content = after if info.filename == LIB else original.read(info)
                    output.writestr(copy.copy(info), content, compress_type=info.compress_type,
                                    compresslevel=9 if info.compress_type == zipfile.ZIP_DEFLATED else None)
            with zipfile.ZipFile(candidate) as result:
                require(result.namelist() == names, "QMOD entry list changed")
                require(result.testzip() is None, "Output QMOD CRC failure")
                require(result.read(LIB) == after, "Packaged ELF differs from validated ELF")
                for name in names:
                    if name != LIB:
                        require(result.read(name) == original.read(name), f"QMOD asset changed: {name}")
                print(f"Verified all {len(names) - 1} non-library entries byte-for-byte, including mod.json")
            candidate_size = candidate.stat().st_size
            require(candidate_size < old_size, "QMOD did not shrink")
        os.replace(candidate, qmod)
        print(f"Native library: {len(before):,} -> {len(after):,} bytes")
        print(f"QMOD: {old_size:,} -> {candidate_size:,} bytes "
              f"({(old_size-candidate_size)/old_size:.1%} smaller)")
        print(f"QMOD SHA-256: {hashlib.sha256(qmod.read_bytes()).hexdigest()}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("qmod", type=Path)
    parser.add_argument("--strip-tool", default="llvm-strip")
    parser.add_argument("--expected-sha")
    args = parser.parse_args()
    optimize(args.qmod.resolve(), args.strip_tool, args.expected_sha)


if __name__ == "__main__":
    main()
