// CRI adx_dcd.c: ADX header and info decoding, ADX_GetCoefficient.
#include "types.h"
#include <cri/adx/AdxEncoder.h>
#include <cri/adx/AdxHeader.h>

#include <math.h>
#include "ByteOrder.h"
#include "IntLimits.h"



extern "C" {

s32 adx_parse_packet_header_len(u8 *hdr, s32 size, s16 *out) {
    AdxPacketHeader *p = (AdxPacketHeader *)hdr;
    if (size < 16) {
        return -1;
    }
    if (pso_read_be16(&p->type) != 0x8001) {
        return -2;
    }
    *out = pso_read_be16(&p->len) + 4;
    return 0;
}

s32 adx_parse_header_loop(u8 *hdr, s32 size, s32 *loop_enabled, s16 *loop_type, s16 *loop_count, s32 *loop_start_sample, s32 *loop_start_byte, s32 *loop_end_sample, s32 *loop_end_byte) {
    AdxHeader *h = (AdxHeader *)hdr;
    s32 err;
    u8 ver;
    s32 hsz;
    s32 off;
    AdxHeaderBlock *f;
    *loop_type = err = 0;
    if (size < 20) {
        err = -1;
    } else if (pso_read_be16(&h->magic) != 0x8000) {
        err = -2;
    } else if (pso_read_be16(&h->header_offset) < 16) {
        err = -1;
    } else {
        ver = h->version;
    }
    if (err != 0) {
        return err;
    }
    hsz = 48;
    if (ver == 4) {
        hsz = 60;
    }
    if (size < hsz) {
        return -1;
    }
    if (pso_read_be16(&h->magic) != 0x8000) {
        return -2;
    }
    if (pso_read_be16(&h->header_offset) < hsz - 4) {
        return -1;
    }
    off = 0x14;
    if (ver == 4) {
        off = 0x20;
    }
    *loop_enabled = pso_read_be16(&((AdxHeaderBlock *)(hdr + off))->loop_enabled_flag);
    f = (AdxHeaderBlock *)(off + (saddr)hdr);
    *loop_type = pso_read_be16(&f->loop_type);
    if (*loop_type != 1) {
        return -2;
    }
    *loop_count = pso_read_be16(&f->loop_count);
    *loop_start_sample = pso_read_be32(&f->loop_start_sample);
    *loop_start_byte = pso_read_be32(&f->loop_start_offset);
    *loop_end_sample = pso_read_be32(&f->loop_end_sample);
    *loop_end_byte = pso_read_be32(&f->loop_end_offset);
    return 0;
}

s32 adx_parse_header_loop_points(u8 *hdr, s32 size, u16 *out0, u16 *out1) {
    AdxHeader *h = (AdxHeader *)hdr;
    s32 err;
    u8 ver;
    if (size < 20) {
        err = -1;
    } else if (pso_read_be16(&h->magic) != 0x8000) {
        err = -2;
    } else if (pso_read_be16(&h->header_offset) < 16) {
        err = -1;
    } else {
        ver = h->version;
        err = 0;
    }
    if (err != 0) {
        return -1;
    }
    if (ver >= 4U) {
        if (size < 32) {
            return -1;
        }
        if (pso_read_be16(&h->magic) != 0x8000) {
            return -2;
        }
        if (pso_read_be16(&h->header_offset) < 28) {
            return -1;
        }
        out0[0] = pso_read_be16(&h->loop_points[0]);
        out1[0] = pso_read_be16(&h->loop_points[1]);
        out0[1] = pso_read_be16(&h->loop_points[2]);
        out1[1] = pso_read_be16(&h->loop_points[3]);
    } else {
        out0[0] = out1[0] = out0[1] = out1[1] = 0;
    }
    return 0;
}

s32 adx_parse_header_cutoff(u8 *hdr, s32 size, u16 *cutoff) {
    AdxHeader *h = (AdxHeader *)hdr;
    if (size < 18) {
        return -1;
    }
    if (pso_read_be16(&h->magic) != 0x8000) {
        return -2;
    }
    if (pso_read_be16(&h->header_offset) < 14) {
        return -1;
    }
    *cutoff = pso_read_be16(&h->cutoff);
    return 0;
}

s32 adx_parse_header_info(u8 *hdr, s32 size, s16 *len, s8 *encoding, s8 *bits, s8 *block_bytes, s8 *channels, s32 *rate, s32 *samples, s32 *block_samples) {
    if (size < 16) {
        return -1;
    }
    if ((u16)((hdr[0] << 8) | hdr[1]) != 0x8000) {
        return -2;
    }
    *len = ((hdr[2] << 8) | hdr[3]) + 4;
    *encoding = hdr[4];
    *block_bytes = hdr[5];
    *bits = hdr[6];
    *channels = hdr[7];
    *rate = (hdr[8] << 24) | (hdr[9] << 16) | (hdr[10] << 8) | hdr[11];
    *samples = (hdr[12] << 24) | (hdr[13] << 16) | (hdr[14] << 8) | hdr[15];
    if (*bits == 0) {
        *block_samples = 0;
    } else {
        *block_samples = ((*block_bytes - 2) * 8) / *bits;
    }
    return 0;
}

s32 adx_find_end_marker(s16 *samples, s32 count, s16 *out_index) {
    s16 *p = samples;
    s32 i;
    s32 best = S32_MAX;
    for (i = 0; i < count - 1; i += 2, p++) {
        if (pso_read_be16(p) == (s16)0x8000) {
            best = (i < S32_MAX) ? i : S32_MAX;
            break;
        }
    }
    if (best != S32_MAX) {
        *out_index = best;
        return 0;
    }
    *out_index = 0;
    return -1;
}
}

static inline f32 adx_cosf(f32 x) {
    f32 r = cos(x);
    return r;
}

static inline f32 adx_sqrtf(f32 x) {
    if (x > 0.0f) {
        volatile f32 r;
        f64 g = __frsqrte(x);
        g = 0.5 * g * __fnmsub(x, g * g, 3.0);
        g = 0.5 * g * __fnmsub(x, g * g, 3.0);
        g = 0.5 * g * __fnmsub(x, g * g, 3.0);
        r = (f32)(x * g);
        return r;
    }
    return x;
}

void calc_adx_predictor_coeffs(s32 cutoff, s32 rate, s16 *k0, s16 *k1) {
    f32 c;
    f64 a;
    f64 b;
    f64 x;

    c = adx_cosf(6.28318530717958 * cutoff / rate);
    a = adx_sqrtf(2.0f) - c;
    b = adx_sqrtf(2.0f) - 1.0;
    x = (a - adx_sqrtf((a + b) * (a - b))) / b;
    *k0 = 4096.0 * (2.0 * x);
    *k1 = 4096.0 * (-x * x);
}
