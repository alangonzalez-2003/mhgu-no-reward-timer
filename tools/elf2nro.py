#!/usr/bin/env python3
"""Convert a 32-bit ARM ELF shared object linked with linker/nro32.ld into a Switch/Forge NRO0 binary."""
import hashlib
import struct
import sys
from pathlib import Path

PT_LOAD = 1
SHT_NOTE = 7
PAGE_SIZE = 0x1000


def align_up(val: int, align: int = PAGE_SIZE) -> int:
    return (val + align - 1) & ~(align - 1)


def parse_elf32(raw: bytes):
    if raw[:4] != b"\x7fELF" or raw[4] != 1 or raw[5] != 1:
        raise ValueError("Input is not a 32-bit little-endian ELF")
    e_machine = struct.unpack_from("<H", raw, 0x12)[0]
    if e_machine != 40:  # EM_ARM
        raise ValueError(f"Unexpected ELF machine {e_machine} (expected EM_ARM=40)")

    e_phoff, e_shoff = struct.unpack_from("<II", raw, 0x1C)
    e_phentsize, e_phnum, e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHHHH", raw, 0x2A)

    load_segs = []
    for i in range(e_phnum):
        off = e_phoff + i * e_phentsize
        p_type, p_offset, p_vaddr, p_paddr, p_filesz, p_memsz, p_flags, p_align = struct.unpack_from("<8I", raw, off)
        if p_type == PT_LOAD:
            load_segs.append({
                "offset": p_offset,
                "vaddr": p_vaddr,
                "filesz": p_filesz,
                "memsz": p_memsz,
                "flags": p_flags,
            })

    if len(load_segs) != 3:
        raise ValueError(f"Expected exactly 3 PT_LOAD segments (text, rodata, data), found {len(load_segs)}")

    # Extract GNU build-id if present
    build_id = b""
    if e_shoff and e_shnum:
        for i in range(e_shnum):
            soff = e_shoff + i * e_shentsize
            sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size = struct.unpack_from("<6I", raw, soff)
            if sh_type == SHT_NOTE and sh_size >= 16:
                note = raw[sh_offset:sh_offset + sh_size]
                namesz, descsz, ntype = struct.unpack_from("<3I", note, 0)
                if ntype == 3 and note[12:12 + namesz].rstrip(b"\x00") == b"GNU":
                    desc_off = 12 + align_up(namesz, 4)
                    build_id = note[desc_off:desc_off + min(descsz, 0x20)]
                    break

    # Look up __bss_start__ and __bss_end__ in .symtab/.dynsym if needed
    return load_segs, build_id


def elf_to_nro(elf_path: Path, nro_path: Path) -> None:
    raw = elf_path.read_bytes()
    segs, build_id = parse_elf32(raw)

    text_seg, ro_seg, rw_seg = segs[0], segs[1], segs[2]
    if text_seg["vaddr"] != 0:
        raise ValueError(f".text vaddr must be 0x0, got 0x{text_seg['vaddr']:x}")
    if (ro_seg["vaddr"] & 0xFFF) or (rw_seg["vaddr"] & 0xFFF):
        raise ValueError(f"Segments must be 0x1000-aligned: ro=0x{ro_seg['vaddr']:x}, rw=0x{rw_seg['vaddr']:x}")

    text_off = 0
    text_size = ro_seg["vaddr"] - text_off
    ro_off = ro_seg["vaddr"]
    ro_size = rw_seg["vaddr"] - ro_off
    rw_off = rw_seg["vaddr"]
    rw_size = align_up(max(rw_seg["filesz"], 1), PAGE_SIZE)
    nro_size = rw_off + rw_size

    img = bytearray(nro_size)
    for seg in (text_seg, ro_seg, rw_seg):
        vaddr = seg["vaddr"]
        filesz = seg["filesz"]
        foff = seg["offset"]
        img[vaddr:vaddr + filesz] = raw[foff:foff + filesz]

    # Verify MOD0 at mod_offset (stored at 0x04 by crt0.s)
    mod_off = struct.unpack_from("<I", img, 0x04)[0]
    if img[mod_off:mod_off + 4] != b"MOD0":
        raise ValueError(f"MOD0 magic missing at 0x{mod_off:x} (found {img[mod_off:mod_off + 4]!r})")

    bss_start_rel, bss_end_rel = struct.unpack_from("<ii", img, mod_off + 8)
    bss_start = mod_off + bss_start_rel
    bss_end = mod_off + bss_end_rel
    if bss_start != nro_size:
        raise ValueError(f"__bss_start__ (0x{bss_start:x}) does not match NRO file end (0x{nro_size:x})")
    bss_size = align_up(max(bss_end - bss_start, 1), PAGE_SIZE)

    if not build_id:
        build_id = hashlib.sha256(img).digest()[:20]
    module_id = build_id.ljust(0x20, b"\x00")[:0x20]

    # Populate NroHeader (0x00..0x80) preserving 0x00 (0) and 0x04 (mod_offset)
    struct.pack_into("<4sIII", img, 0x10, b"NRO0", 0, nro_size, 0)
    struct.pack_into("<IIIIIII", img, 0x20,
                     text_off, text_size,
                     ro_off, ro_size,
                     rw_off, rw_size,
                     bss_size)
    img[0x40:0x60] = module_id

    nro_path.parent.mkdir(parents=True, exist_ok=True)
    nro_path.write_bytes(img)
    print(f"[elf2nro] Wrote {nro_path} ({len(img):,} bytes, .text=0x{text_size:x}, .ro=0x{ro_size:x}, .rw=0x{rw_size:x}, .bss=0x{bss_size:x})")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        print(f"Usage: {sys.argv[0]} <input.elf> <output.nro>", file=sys.stderr)
        sys.exit(1)
    elf_to_nro(Path(sys.argv[1]), Path(sys.argv[2]))
