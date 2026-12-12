#!/usr/bin/env python3
"""Extract files/PsoV3.dol from the GPOE8P disc image for gcn-recomp DOL_FIXUP.

Usage: extract_psov3.py <main.dol> <out.dol> <image.iso|image.ciso>
"""
import hashlib
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'gcn-recomp', 'recomp'))
from dol import DiscImage  # noqa: E402

EXPECTED_PSOV3_SHA1 = '0d85744b51d7379efb025a943d0cd5aaae2191a3'


def main():
    _main_dol, out_path, img_path = sys.argv[1:4]
    img = DiscImage(img_path)
    hdr = img.read(0, 0x440)
    fst_off, fst_size = struct.unpack('>2I', hdr[0x424:0x42C])
    fst = img.read(fst_off, fst_size)
    num_entries = struct.unpack('>I', fst[8:12])[0]
    strtab = fst[num_entries * 12:]

    psov3_off = None
    for i in range(1, num_entries):
        e = fst[i * 12:(i + 1) * 12]
        if e[0] != 0:
            continue
        name_off = (e[1] << 16) | (e[2] << 8) | e[3]
        name = strtab[name_off:].split(b'\x00', 1)[0].decode('latin1')
        if name == 'PsoV3.dol':
            psov3_off = struct.unpack('>I', e[4:8])[0]
            break

    if psov3_off is None:
        sys.exit('error: PsoV3.dol not found in disc FST')

    dh = img.read(psov3_off, 0x100)
    offs = struct.unpack('>18I', dh[0x00:0x48])
    sizes = struct.unpack('>18I', dh[0x90:0xD8])
    dol_size = max(o + s for o, s in zip(offs, sizes) if s)
    dol = img.read(psov3_off, dol_size)
    sha1 = hashlib.sha1(dol).hexdigest()
    if sha1 != EXPECTED_PSOV3_SHA1:
        sys.exit(f'error: PsoV3.dol SHA-1 {sha1} does not match expected {EXPECTED_PSOV3_SHA1}')

    with open(out_path, 'wb') as f:
        f.write(dol)


if __name__ == '__main__':
    main()
