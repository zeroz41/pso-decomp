#ifndef PSO_SYSTEM_FOURCC_H
#define PSO_SYSTEM_FOURCC_H

// A four-character chunk or file tag as a big-endian word: FOURCC('N', 'J', 'T', 'L') == 0x4E4A544C.
#define FOURCC(a, b, c, d) (((a) << 24) | ((b) << 16) | ((c) << 8) | (d))
// The same tag as a little-endian word, its characters in reverse byte order:
// FOURCC_LE('G', 'V', 'R', 'T') == 0x54525647.
#define FOURCC_LE(a, b, c, d) FOURCC(d, c, b, a)

#endif
