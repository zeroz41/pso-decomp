#define PSO_SDK_COMPACT_MATH
#include <dolphin/os/OSThread.h>
#include "pso/audio/AdxLock.h"
#include "pso/network/TLobby.h"
#undef PSO_SDK_COMPACT_MATH
#include "pso/math/IntLimits.h"
#include <string.h>
#include "pso/audio/AdxEncoder.h"
#include "pso/audio/AdxHeader.h"

#include "types.h"
#include "pso/system/ArrayCount.h"

#define ADXENC_MAX(a, b) (((a) > (b)) ? (a) : (b))
#define ADXENC_MIN(a, b) (((a) < (b)) ? (a) : (b))

extern "C" {
s32 adx_encoder_max_scale = 0x1000;
char *adx_encoder_copyright_tag = "(c)CRI";

/* The encoder's file-local work pools: 61C4 addresses all three from one .bss base register, which CW
   only does for static data of one TU. */
static AdxEncChannel adx_encoder_channel_work_pools[16];
static AdxEncHistory adx_encoder_history_pool[16];
static AdxEncoder adx_encoder_context_pool[8];

void adx_encoder_exec_server(void) {
    s32 i;
    AdxEncoder *enc;

    enc = adx_encoder_context_pool;
    i = 0;
    do {
        if (enc[i].used == 1) {
            adx_encoder_step_context(&enc[i]);
        }
        i++;
    } while (i < ARRAY_COUNT(adx_encoder_context_pool));
}

inline void set_coef(AdxEncCoef *d, s16 coef1, s16 coef2) {
    d->coef1 = coef1;
    d->coef2 = coef2;
}

/* Reads each input's first sample as the start history; returns the channels read. */
inline s32 read_start_history(AdxEncoder *enc) {
    SjChunk b;
    s32 i;

    for (i = 0; i < enc->channels; i++) {
        enc->input[i]->interface->get_chunk(enc->input[i], 1, 2, &b);
        if (b.size == 0) {
            break;
        }
        enc->start_hist1[i] = enc->start_hist2[i] = *(s16 *)b.data;
        enc->input[i]->interface->unget_chunk(enc->input[i], 1, &b);
    }
    return i;
}

inline SjRingBuffer *adxenc_get_output(AdxEncoder *enc) {
    return enc->output;
}

/* Encoder step: state 1 primes the history and writes the ADX header, state 2 encodes. */
void adx_encoder_step_context(AdxEncoder *enc) {
    s16 coef2;
    s16 coef1;
    SjRingBuffer *out;
    s32 i;
    s32 n;

    if (enc->state == 1) {
        out = adxenc_get_output(enc);
        if (read_start_history(enc) < enc->channels) {
            return;
        }
        for (i = 0; i < enc->channels; i++) {
            enc->hist1[i] = enc->start_hist1[i];
            enc->hist2[i] = enc->start_hist2[i];
        }
        n = write_adx_header(enc, out);
        if (n == 0) {
            return;
        }
        enc->bytes_written += n;
        for (i = 0; i < enc->channels; i++) {
            AdxEncChannel *c = enc->channel[i];
            calc_adx_predictor_coeffs((s16)enc->highpass_freq, enc->sample_rate, &coef1, &coef2);
            set_coef(&c->coef, coef1, coef2);
            set_coef(&c->history->coef, coef1, coef2);
        }
        enc->state = 2;
    } else if (enc->state == 2) {
        adx_process_encoder_output(enc);
    }
}

void adx_process_encoder_output(AdxEncoder *enc) {
    s32 encoded_samples;
    for (;;) {
        if (enc->end_of_input != 0) {
            break;
        }
        do {
            encoded_samples = adx_encode_available_blocks(enc);
            if (encoded_samples == 0) {
                return;
            }
            enc->bytes_written += encoded_samples;
        } while (enc->samples_encoded < enc->total_samples);
        enc->end_of_input = 1;
    }
    if (adx_write_zero_padded_block(enc) > 0) {
        enc->state = 3;
    }
}

void adx_encoder_set_input_info(AdxEncoder *enc, s32 channels, s32 sample_rate, s32 total_samples) {
    enc->channels = channels;
    enc->sample_rate = sample_rate;
    enc->total_samples = total_samples;
    enc->header_samples = total_samples;
    enc->data_offset = 0x11C;
}

void adx_encoder_end_input(AdxEncoder *enc) {
    enc->end_of_input = 1;
}

void adx_encoder_start(AdxEncoder *enc) {
    enc->pad_28 = 0;
    enc->bytes_written = 0;
    enc->samples_encoded = 0;
    enc->end_of_input = 0;
    enc->state = 1;
}

void adx_encoder_destroy(AdxEncoder *enc) {
    AdxEncChannel *c;
    if (enc != NULL) {
        adx_lock();
        c = enc->channel[0];
        if (c != NULL && c != NULL) {
            c->used = 0;
            memset(c, 0, sizeof(AdxEncChannel));
        }
        c = enc->channel[1];
        if (c != NULL && c != NULL) {
            c->used = 0;
            memset(c, 0, sizeof(AdxEncChannel));
        }
        memset(enc, 0, 4);
        adx_unlock();
    }
}

inline AdxEncHistory *alloc_history(void) {
    AdxEncHistory *h;
    s32 i;
    for (i = 0; i < ARRAY_COUNT(adx_encoder_history_pool); i++) {
        h = &adx_encoder_history_pool[i];
        if (h->used == 0) {
            break;
        }
    }
    return (i < ARRAY_COUNT(adx_encoder_history_pool)) ? h : NULL;
}

inline AdxEncChannel *alloc_channel(s32 block_samples) {
    AdxEncHistory *h = alloc_history();
    AdxEncChannel *c;
    s32 i;
    if (h == NULL) {
        return NULL;
    }
    for (i = 0; i < ARRAY_COUNT(adx_encoder_channel_work_pools); i++) {
        c = &adx_encoder_channel_work_pools[i];
        if (c->used == 0) {
            break;
        }
    }
    c->block_samples = block_samples;
    c->history = h;
    if (i < ARRAY_COUNT(adx_encoder_channel_work_pools)) {
        c->used = 1;
    } else {
        c = NULL;
    }
    return c;
}

/* Creates an encoder reading nch PCM inputs and writing ADX to dst (CRI ADX encoder create). */
AdxEncoder *adx_encoder_create(s32 nch, SjRingBuffer **src, SjRingBuffer *dst) {
    AdxEncoder *enc;
    s32 len;
    s32 i;

    len = strlen(adx_encoder_copyright_tag);
    for (i = 0; i < ARRAY_COUNT(adx_encoder_context_pool); i++) {
        if (adx_encoder_context_pool[i].used == 0) {
            break;
        }
    }
    if (i == ARRAY_COUNT(adx_encoder_context_pool)) {
        return NULL;
    }
    enc = &adx_encoder_context_pool[i];
    enc->num_inputs = nch;
    for (i = 0; i < nch; i++) {
        enc->input[i] = src[i];
    }
    enc->output = dst;
    enc->state = 0;
    enc->pad_28 = 0;
    enc->bytes_written = 0;
    enc->samples_encoded = 0;
    enc->pad_34 = 0x7FFF0000;
    enc->data_offset = len + 0x20;
    enc->data_offset = (enc->data_offset + 3) / 4 * 4;
    enc->data_offset = (enc->data_offset - 4 > 14) ? enc->data_offset - 4 : 14;
    enc->encoding_type = 3;
    enc->channels = nch;
    enc->sample_rate = 44100;
    enc->sample_bits = 4;
    enc->block_size = 18;
    enc->block_samples = (enc->block_size - 2) * 8 / enc->sample_bits;
    enc->header_samples = 0x7FFF0000;
    enc->highpass_freq = 500;
    enc->loop_type = 0;
    enc->loop_count = 0;
    enc->loop_start_sample = 0;
    enc->loop_start_byte = 0;
    enc->loop_end_sample = 0;
    enc->loop_end_byte = 0;
    enc->pad_38 = 0;
    enc->total_samples = 0;
    enc->padded_samples = enc->block_samples * ((enc->header_samples - 1) / enc->block_samples + 1);
    enc->channel[0] = alloc_channel(enc->block_samples);
    enc->channel[1] = alloc_channel(enc->block_samples);
    enc->start_hist2[0] = 0;
    enc->start_hist1[0] = 0;
    enc->start_hist2[1] = 0;
    enc->start_hist1[1] = 0;
    enc->used = 1;
    return enc;
}

void adx_encoder_pool_finish() {
    memset(adx_encoder_context_pool, 0, sizeof(adx_encoder_context_pool));
}

void adx_encoder_pool_init() {
    memset(adx_encoder_context_pool, 0, sizeof(adx_encoder_context_pool));
}

#pragma push
#pragma opt_propagation off

inline s32 header_put8(SjRingBuffer *s, const void *v) {
    SjChunk b;
    s->interface->get_chunk(s, 0, 1, &b);
    if (b.size < 1) {
        s->interface->unget_chunk(s, 0, &b);
        return 0;
    }
    memcpy(b.data, v, 1);
    s->interface->put_chunk(s, 1, &b);
    return 1;
}

inline s32 header_put16(SjRingBuffer *s, const void *v) {
    SjChunk b;
    s->interface->get_chunk(s, 0, 2, &b);
    if (b.size < 2) {
        s->interface->unget_chunk(s, 0, &b);
        return 0;
    }
    s16 *d = (s16 *)b.data;
    *d = *(const s16 *)v;
    s->interface->put_chunk(s, 1, &b);
    return 1;
}

inline s32 header_put32(SjRingBuffer *s, const void *v) {
    SjChunk b;
    s->interface->get_chunk(s, 0, 4, &b);
    if (b.size < 4) {
        s->interface->unget_chunk(s, 0, &b);
        return 0;
    }
    s32 *d = (s32 *)b.data;
    *d = *(const s32 *)v;
    s->interface->put_chunk(s, 1, &b);
    return 1;
}

inline s32 header_put_bytes(SjRingBuffer *s, void *src, s32 n) {
    SjChunk b;
    s->interface->get_chunk(s, 0, n, &b);
    if (b.size < n) {
        s->interface->unget_chunk(s, 0, &b);
        return 0;
    }
    memcpy(b.data, src, (u16)n);
    s->interface->put_chunk(s, 1, &b);
    return n;
}

s32 write_adx_header(AdxEncoder *encoder, SjRingBuffer *s) {
    u8 c;
    u16 h;
    u16 h2;
    s32 w;
    s32 len;
    s32 total;
    s32 i;
    s32 lim;

    len = strlen(adx_encoder_copyright_tag);
    h = 0x8000;
    if (header_put16(s, &h) != 1) {
        goto fail;
    }
    h2 = encoder->data_offset;
    if (header_put16(s, &h2) != 1) {
        goto fail;
    }
    c = encoder->encoding_type;
    if (header_put8(s, &c) != 1) {
        goto fail;
    }
    c = encoder->block_size;
    if (header_put8(s, &c) != 1) {
        goto fail;
    }
    c = encoder->sample_bits;
    if (header_put8(s, &c) != 1) {
        goto fail;
    }
    c = encoder->channels;
    if (header_put8(s, &c) != 1) {
        goto fail;
    }
    w = encoder->sample_rate;
    if (header_put32(s, &w) != 1) {
        goto fail;
    }
    w = encoder->header_samples;
    if (header_put32(s, &w) != 1) {
        goto fail;
    }
    h = encoder->highpass_freq;
    if (header_put16(s, &h) != 1) {
        goto fail;
    }
    c = 4;
    if (header_put8(s, &c) != 1) {
        goto fail;
    }
    c = 0;
    if (header_put8(s, &c) != 1) {
        goto fail;
    }
    w = 0;
    if (header_put32(s, &w) != 1) {
        goto fail;
    }
    h = encoder->start_hist1[0];
    if (header_put16(s, &h) != 1) {
        goto fail;
    }
    h = encoder->start_hist2[0];
    if (header_put16(s, &h) != 1) {
        goto fail;
    }
    h = encoder->start_hist1[1];
    if (header_put16(s, &h) != 1) {
        goto fail;
    }
    h = encoder->start_hist2[1];
    if (header_put16(s, &h) != 1) {
        goto fail;
    }
    total = 0x1C;
    if (encoder->loop_count > 0) {
        h = encoder->loop_type;
        if (header_put16(s, &h) != 1) {
            goto fail;
        }
        h = encoder->loop_count;
        if (header_put16(s, &h) != 1) {
            goto fail;
        }
        total += 4;
        for (i = 0; i < encoder->loop_count; i++) {
            h = i;
            if (header_put16(s, &h) != 1) {
                goto fail;
            }
            h = 1;
            if (header_put16(s, &h) != 1) {
                goto fail;
            }
            w = encoder->loop_start_sample;
            if (header_put32(s, &w) != 1) {
                goto fail;
            }
            w = encoder->loop_start_byte;
            if (header_put32(s, &w) != 1) {
                goto fail;
            }
            w = encoder->loop_end_sample;
            if (header_put32(s, &w) != 1) {
                goto fail;
            }
            w = encoder->loop_end_byte;
            if (header_put32(s, &w) != 1) {
                goto fail;
            }
            total += 0x14;
        }
    }
    c = 0;
    lim = encoder->data_offset - len;
    for (; total < lim; total++) {
        if (header_put8(s, &c) != 1) {
            goto fail;
        }
    }
    if (header_put_bytes(s, adx_encoder_copyright_tag, len) != len) {
        goto fail;
    }
    total += len;
    return total + 4;
fail:
    return 0;
}

#pragma pop

#pragma push
#pragma opt_propagation off
inline void stream_put16(SjRingBuffer *s, const void *src) {
    SjChunk b;
    s->interface->get_chunk(s, 0, 2, &b);
    if (b.size < 2) {
        s->interface->unget_chunk(s, 0, &b);
    } else {
        s16 *d = (s16 *)b.data;
        *d = *(const s16 *)src;
        s->interface->put_chunk(s, 1, &b);
    }
}

inline void stream_put_bytes(SjRingBuffer *s, void *src, s32 n) {
    SjChunk b;
    s->interface->get_chunk(s, 0, n, &b);
    if (b.size < n) {
        s->interface->unget_chunk(s, 0, &b);
    } else {
        memcpy(b.data, src, n);
        s->interface->put_chunk(s, 1, &b);
    }
}

s32 adx_write_zero_padded_block(AdxEncoder *enc) {
    s32 len;
    s32 n;
    s32 i;
    u16 w;
    u8 zero;
    SjRingBuffer *s = enc->output;
    s32 off = enc->bytes_written;

    if (enc->loop_count <= 0) {
        n = enc->block_size;
    } else {
        n = (((off + enc->block_size + 0x7FF) / 2048) << 11) - off;
    }
    len = n - 4;
    if (s->interface->get_available(s, 0) < n) {
        return 0;
    }
    w = 0x8001;
    stream_put16(s, &w);
    w = len;
    stream_put16(s, &w);
    zero = 0;
    for (i = 0; i < len; i++) {
        stream_put_bytes(s, &zero, 1);
    }
    return n;
}
#pragma pop

/* Pulls n samples per channel from the input streams into pcm. */
inline s32 read_input_samples(AdxEncoder *enc, s16 **pcm, s32 n) {
    SjRingBuffer **in;
    SjChunk b;
    s32 got;
    s32 i;

    in = enc->input;
    got = 0;
    for (i = 0; i < enc->channels; i++) {
        got = in[i]->interface->get_available(in[i], 1) / sizeof(s16);
        if (got < n) {
            return 0;
        }
    }
    for (i = 0; i < enc->channels; i++) {
        for (got = 0; got < n;) {
            in[i]->interface->get_chunk(in[i], 1, n * sizeof(s16), &b);
            memcpy(pcm[i] + got, b.data, b.size);
            got += b.size / sizeof(s16);
            in[i]->interface->put_chunk(in[i], 0, &b);
        }
    }
    return got;
}

/* Stores a channel's predictor history into the encoder. */
inline void set_block_history(AdxEncoder *enc, s32 ch, s16 hist1, s16 hist2) {
    enc->hist1[ch] = hist1;
    enc->hist2[ch] = hist2;
}

/* Scales and quantizes one block of every channel. */
inline void encode_channels(AdxEncoder *enc) {
    s32 ch;
    AdxEncChannel *c;
    AdxEncHistory *h;

    for (ch = 0; ch < enc->channels; ch++) {
        adx_encoder_process_step(enc, ch);
        c = enc->channel[ch];
        h = c->history;
        enc->block_scale[ch] = c->scale;
        enc->block_inv_scale[ch] = c->inv_scale;
        set_block_history(enc, ch, h->hist1, h->hist2);
        adx_encoder_finish_block(enc, ch);
    }
}

inline s32 encode_block(AdxEncoder *enc) {
    s16 *pcm[2];
    s32 i;
    s32 n;

    pcm[0] = enc->pcm[0];
    pcm[1] = enc->pcm[1];
    n = (enc->block_samples < enc->total_samples - enc->samples_encoded) ? enc->block_samples
                                                                          : enc->total_samples - enc->samples_encoded;
    if (read_input_samples(enc, pcm, n) == 0) {
        return 0;
    }
    if (n < enc->block_samples) {
        for (i = 0; i < enc->channels; i++) {
            if (pcm[i] != NULL) {
                memset(pcm[i] + n, 0, (enc->block_samples - n) * sizeof(s16));
            }
        }
    }
    enc->samples_encoded += enc->block_samples;
    encode_channels(enc);
    return enc->block_samples;
}

// Encodes every complete block of the input (CRI adxsje_encode_data).
s32 adx_encode_available_blocks(AdxEncoder *enc) {
    s32 total;
    SjRingBuffer *out;

    total = 0;
    out = enc->output;
    do {
        if (out->interface->get_available(out, 0) / 18 / enc->channels <= 0) {
            break;
        }
        if (encode_block(enc) == 0) {
            break;
        }
        total += adx_write_encoded_blocks(enc);
    } while (enc->samples_encoded < enc->total_samples);
    return total;
}

s32 adx_write_encoded_blocks(AdxEncoder *enc) {
    s32 i;
    s32 total;
    u8 c;
    SjRingBuffer *s = enc->output;
    i = 0;
    total = 0;
    for (; i < enc->channels; i++) {
        s16 v = enc->block_scale[i] - 1;
        c = v >> 8;
        stream_put_bytes(s, &c, 1);
        c = v;
        stream_put_bytes(s, &c, 1);
        stream_put_bytes(s, enc->block_data[i], 16);
        total += 0x12;
    }
    return total;
}

// Quantizes one block of channel ch to ADX nibbles (the ADX encoder's block step).
void adx_encoder_finish_block(AdxEncoder *enc, s32 ch) {
    s32 i;
    s32 k;
    s32 per_byte;
    AdxEncChannel *c;
    s32 v;
    s32 q;
    s32 r;
    s16 *in;
    s16 *clamped;
    s16 *decoded;
    u8 *out;
    s32 b;

    in = enc->input_samples[ch];
    out = enc->block_data[ch];
    k = 0;
    per_byte = 8 / enc->sample_bits;
    c = enc->channel[ch];
    clamped = enc->clamped_samples[ch];
    b = -1;
    decoded = enc->decoded_samples[ch];
    for (i = 0; i < enc->block_samples; i++) {
        in[i] = (c == NULL) ? 0 : c->samples[i];
        v = (s32)(c->inv_scale * in[i]);
        r = ADXENC_MIN(S16_MAX, ADXENC_MAX(S16_MIN, v));
        clamped[i] = r;
        if (clamped[i] < 0) {
            q = (r - 0x924) / 0x1249;
        } else {
            q = (r + 0x924) / 0x1249;
        }
        q = ADXENC_MIN(ADXENC_MAX(-8, q), 7);
        v = (s32)(c->inv_scale * (q * c->scale));
        r = ADXENC_MIN(S16_MAX, ADXENC_MAX(S16_MIN, v));
        decoded[i] = r;
        if (i % per_byte == 0) {
            k = 1;
            b++;
            out[b] = 0;
        }
        out[b] |= (s8)(((u8)((u32)q << (8 - enc->sample_bits)) >> (8 - enc->sample_bits)) << (enc->sample_bits * (per_byte - k)));
        k++;
    }
}


/* Predicts sample i from the channel history and records the residual. */
inline void predict_sample(AdxEncChannel *c, s32 i, s16 smp) {
    s32 j;
    if (i == 0) {
        for (j = 0; j < c->block_samples; j++) {
            c->samples[j] = 0;
        }
        c->peak = 0;
    }
    if (c != NULL) {
        s32 d = smp - ((c->coef.coef1 * c->hist1) >> 12) - ((c->coef.coef2 * c->hist2) >> 12);
        s16 r = ADXENC_MIN(S16_MAX, ADXENC_MAX(S16_MIN, d));
        c->samples[i] = r;
        if (__abs(r) > c->peak) {
            c->peak = __abs(r);
        }
        c->hist2 = c->hist1;
        c->hist1 = smp;
    }
}

inline s16 residual(AdxEncChannel *c, s32 i) {
    if (c == NULL) {
        return 0;
    }
    return c->samples[i];
}

inline void set_history(AdxEncHistory *h, s16 hist1, s16 hist2) {
    h->hist1 = hist1;
    h->hist2 = hist2;
}

/* Runs the decoder's predictor on a quantized value to track what the decoder will see. */
inline void decode_sample(AdxEncChannel *c, s16 v) {
    AdxEncHistory *dec = c->history;
    if (dec != NULL) {
        s32 d = v + ((dec->coef.coef1 * dec->hist1 + dec->coef.coef2 * dec->hist2) >> 12);
        s16 h = ADXENC_MIN(ADXENC_MAX(d, S16_MIN), S16_MAX);
        dec->hist2 = dec->hist1;
        dec->hist1 = h;
    }
}

/* Computes the block scale of channel ch, then quantizes it against the decoder's history. */
s32 adx_encoder_process_step(AdxEncoder *enc, s32 ch) {
    s16 *smp = enc->pcm[ch];
    s32 i;
    AdxEncChannel *c = enc->channel[ch];
    AdxEncHistory *dec = c->history;
    s32 scale;

    set_history(c, enc->hist1[ch], enc->hist2[ch]);
    for (i = 0; i < enc->block_samples; i++) {
        predict_sample(c, i, smp[i]);
    }
    scale = (c->peak - 1) / 7 + 1;
    c->scale = ADXENC_MAX(ADXENC_MIN(scale, adx_encoder_max_scale), 1);
    if (c->peak == 0) {
        c->inv_scale = 32767.0;
    } else {
        c->inv_scale = 32767.0 / c->peak;
    }
    set_history(c->history, enc->hist1[ch], enc->hist2[ch]);
    for (i = 0; i < enc->block_samples; i++) {
        s16 s = *smp;
        s32 f;
        s16 v;
        s32 q;
        s32 k;
        s16 d;
        set_history(c, dec->hist1, dec->hist2);
        predict_sample(c, i, s);
        d = residual(c, i);
        f = d * c->inv_scale;
        v = ADXENC_MIN(S16_MAX, ADXENC_MAX(S16_MIN, f));
        if (v < 0) {
            q = (v - 2340) / 4681;
        } else {
            q = (v + 2340) / 4681;
        }
        k = ADXENC_MIN(ADXENC_MAX(-8, q), 7);
        c->quantized[i] = k;
        f = k * c->scale;
        d = ADXENC_MIN(S16_MAX, ADXENC_MAX(S16_MIN, f));
        decode_sample(c, d);
        smp++;
    }
    return 0;
}
}

