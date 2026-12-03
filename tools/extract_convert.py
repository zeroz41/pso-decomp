#!/usr/bin/env python3
"""Write a typed initializer list for a file extracted from the DOL.

An `extract` entry in config.yml with a `custom_type` has the split step write
only the binary; this script turns that binary into the header the array's
definition includes, as values of the declared type instead of bytes:

  s16        big-endian 16-bit words
  NJD_CV_VN  a Ninja chunk vertex list of positions and normals: the chunk
             header and index/count words, {{x, y, z}, {nx, ny, nz}} per
             vertex, then the end word

usage: extract_convert.py TYPE BINARY HEADER
"""

import math
import struct
import sys
from pathlib import Path


def f32(word: int) -> str:
    # The shortest decimal that reads back as the same single-precision value.
    value = struct.unpack(">f", struct.pack(">I", word))[0]
    if math.isnan(value) or math.isinf(value):
        sys.exit(f"0x{word:08X} is not a finite float")
    for digits in range(1, 10):
        text = f"{value:.{digits}g}"
        if struct.pack(">f", float(text)) == struct.pack(">I", word):
            break
    if not any(c in text for c in ".e"):
        text += ".0"
    return text + "f"


def convert_s16(data: bytes) -> str:
    if len(data) % 2:
        sys.exit(f"s16: {len(data)} bytes is not a whole number of halfwords")
    words = [f"0x{w:04X}" for (w,) in struct.iter_unpack(">H", data)]
    return "".join(", ".join(words[i:i + 12]) + ",\n" for i in range(0, len(words), 12))


def convert_cv_vn(data: bytes) -> str:
    # NJD_CV_VN chunk: head, (index offset, count), count * 6 floats, NJD_CE.
    if len(data) % 4:
        sys.exit(f"NJD_CV_VN: {len(data)} bytes is not a whole number of words")
    words = [w for (w,) in struct.iter_unpack(">I", data)]
    count = words[1] >> 16 if len(words) >= 3 else 0
    if len(words) < 3 or len(words) != 3 + count * 6:
        sys.exit(f"NJD_CV_VN: {len(words)} words for {count} vertices")
    if words[0] & 0xFF != 0x29 or words[0] >> 16 != 1 + count * 6:
        sys.exit(f"NJD_CV_VN: head 0x{words[0]:08X} is not an NJD_CV_VN chunk of {count} vertices")
    if words[-1] != 0xFF:
        sys.exit(f"NJD_CV_VN: ends with 0x{words[-1]:08X}, not NJD_CE")
    lines = [f"0x{words[0]:08X}, 0x{words[1]:08X},", "{"]
    for i in range(count):
        v = [f32(w) for w in words[2 + i * 6:8 + i * 6]]
        lines.append(f"    {{{{{v[0]}, {v[1]}, {v[2]}}}, {{{v[3]}, {v[4]}, {v[5]}}}}},")
    lines += ["},", f"0x{words[-1]:08X},"]
    return "\n".join(lines) + "\n"


CONVERTERS = {"s16": convert_s16, "NJD_CV_VN": convert_cv_vn}


def main() -> None:
    if len(sys.argv) != 4 or sys.argv[1] not in CONVERTERS:
        sys.exit(f"usage: {sys.argv[0]} {{{','.join(CONVERTERS)}}} BINARY HEADER")
    kind, binary, header = sys.argv[1], Path(sys.argv[2]), Path(sys.argv[3])
    text = CONVERTERS[kind](binary.read_bytes())
    # Leave an unchanged header alone so its users are not rebuilt (the rule is restat).
    if not header.exists() or header.read_text(encoding="utf-8") != text:
        header.parent.mkdir(parents=True, exist_ok=True)
        header.write_text(text, encoding="utf-8")


if __name__ == "__main__":
    main()
