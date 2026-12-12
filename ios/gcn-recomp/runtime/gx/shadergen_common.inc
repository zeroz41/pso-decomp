// API-independent ShaderKey helpers shared by the GL and Metal shader generators.
// Included inside namespace gx { ... }.

bool g_dual_source = false;

uint32_t dst_alpha_mode(const uint32_t* bp) {
    const uint32_t bm = bp[0x41];
    if (!((bp[0x42] >> 8) & 1) || !((bm >> 4) & 1) || (bp[0x43] & 7) != 1) return 0;
    const bool blend = (bm & 1) && !((bm >> 11) & 1);  // subtract is ONE, ONE
    const uint32_t sf = (bm >> 8) & 7, df = (bm >> 5) & 7;
    if (!blend || (sf != 4 && sf != 5 && df != 4 && df != 5)) return 1;
    return g_dual_source ? 2 : 0;
}

ShaderKey make_shader_key(const PixelState& st) {
    ShaderKey k;
    memset(&k, 0, sizeof(k));
    const uint32_t* bp = st.bp;
    k.genmode = bp[0x00] & ~0xC000u;  // without cull mode
    uint32_t nstages = ((bp[0x00] >> 10) & 15) + 1;
    uint32_t nind = (bp[0x00] >> 16) & 7;
    for (uint32_t i = 0; i < (nstages + 1) / 2; i++) k.order[i] = bp[0x28 + i];
    for (uint32_t i = 0; i < nstages; i++) {
        k.cenv[i] = bp[0xC0 + 2 * i];
        k.aenv[i] = bp[0xC1 + 2 * i];
        k.indcmd[i] = bp[0x10 + i];
    }
    for (int i = 0; i < 8; i++) k.ksel[i] = bp[0xF6 + i];
    k.alpha_func = (bp[0xF3] >> 16) & 0xFF;
    k.iref = nind ? bp[0x27] & ((1u << (6 * nind)) - 1) : 0;
    k.num_texgens = st.num_texgens;
    k.efb_has_alpha = (bp[0x43] & 7) == 1;
    if ((bp[0xF5] >> 2) & 3) k.ztex = bp[0xF5] & 0xF;
    k.dst_alpha = dst_alpha_mode(bp);
    uint32_t used = 0;
    for (uint32_t s = 0; s < nstages; s++) {
        uint32_t order = bp[0x28 + s / 2] >> ((s & 1) * 12);
        if (order & 0x40) used |= 1u << (order & 7);
    }
    for (uint32_t i = 0; i < nind; i++) used |= 1u << ((bp[0x27] >> (6 * i)) & 7);
    for (int m = 0; m < 8; m++) {
        if (!(used & (1u << m)) || !st.tex_is_efb[m]) continue;
        k.efb_tex_mask |= 1u << m;
        if (st.tex_pal[m]) k.efb_pal_mask |= 1u << (st.tex_pal_bits[m] == 8 ? 8 + m : m);
        k.efb_conv |= (uint32_t)efb_conv_for(st.tex_efb_fmt[m]) << (4 * m);
    }
    canonicalize_shader_key(k);
    return k;
}

void canonicalize_shader_key(ShaderKey& k) {
    const uint32_t nstages = ((k.genmode >> 10) & 15) + 1;
    const uint32_t nind = (k.genmode >> 16) & 7;
    k.genmode &= (15u << 10) | (7u << 16) | (1u << 19);  // stages, indirect stages, z freeze
    uint32_t swaps = 0;
    for (uint32_t i = 0; i < 8; i++) {
        uint32_t order = 0;
        for (uint32_t h = 0; h < 2; h++) {
            const uint32_t st = 2 * i + h;
            if (st >= nstages) break;
            order |= k.order[i] & (0xFFFu << (12 * h));
            swaps |= 1u << (k.aenv[st] & 3) | 1u << ((k.aenv[st] >> 2) & 3);
        }
        k.order[i] = order;
    }
    for (uint32_t i = 0; i < 8; i++)
        k.ksel[i] = (swaps >> (i / 2)) & 1 ? k.ksel[i] & 15 : 0;
    for (uint32_t st = nstages; st < 16; st++) k.cenv[st] = k.aenv[st] = k.indcmd[st] = 0;
    for (uint32_t st = 0; st < nstages; st++) {
        const uint32_t ind = k.indcmd[st];
        const uint32_t bt = ind & 3, bs = (ind >> 7) & 3, mid = (ind >> 9) & 15;
        uint32_t keep = (7u << 13) | (7u << 16) | (1u << 20);
        if (bt < nind && (mid != 0 || bs != 0)) keep |= 0x1FFF;
        k.indcmd[st] = ind & keep;
    }
    {
        const uint32_t f0 = k.alpha_func & 7, f1 = (k.alpha_func >> 3) & 7, logic = (k.alpha_func >> 6) & 3;
        const int c0 = f0 == 7 ? 1 : f0 == 0 ? 0 : -1, c1 = f1 == 7 ? 1 : f1 == 0 ? 0 : -1;
        bool pass = false;
        if (logic == 0) pass = c0 == 1 && c1 == 1;
        else if (logic == 1) pass = c0 == 1 || c1 == 1;
        else if (c0 >= 0 && c1 >= 0) pass = logic == 2 ? c0 != c1 : c0 == c1;
        if (pass) k.alpha_func = 0x3F;
    }
    k.fog = 0;
}

EfbConv efb_conv_for(uint32_t copy_fmt) {
    if (copy_fmt & 0x10) {
        switch (copy_fmt & 15) {
        case 0: return EfbConvI4;
        case 1: return EfbConvI8;
        case 2: case 3: return EfbConvIA;
        default: return EfbConvNone;
        }
    }
    switch (copy_fmt & 15) {
    case 0: return EfbConvR4;
    case 1: case 8: return EfbConvR8;
    case 4: return EfbConvOpaque;
    case 7: return EfbConvA8;
    case 9: return EfbConvG8;
    case 10: return EfbConvB8;
    case 11: return EfbConvRG8;
    case 12: return EfbConvGB8;
    default: return EfbConvNone;
    }
}

void stage_konsts(const uint32_t* bp, const int konst[16], int out[64]) {
    static const int frac[8] = {255, 223, 191, 159, 128, 96, 64, 32};
    for (uint32_t st = 0; st < 16; st++) {
        const uint32_t ks = bp[0xF6 + st / 2] >> (10 * (st & 1));
        const uint32_t kc = (ks >> 4) & 31, ka = (ks >> 9) & 31;
        int* o = out + 4 * st;
        if (kc < 8) o[0] = o[1] = o[2] = frac[kc];
        else if (kc >= 12 && kc <= 15) for (int c = 0; c < 3; c++) o[c] = konst[4 * (kc - 12) + c];
        else if (kc >= 16) o[0] = o[1] = o[2] = konst[4 * ((kc - 16) & 3) + ((kc - 16) >> 2)];
        else o[0] = o[1] = o[2] = 255;
        if (ka < 8) o[3] = frac[ka];
        else if (ka >= 16) o[3] = konst[4 * ((ka - 16) & 3) + ((ka - 16) >> 2)];
        else o[3] = 255;
    }
}

static std::string swizzle(const ShaderKey& k, uint32_t table) {
    static const char* comp = "rgba";
    uint32_t a = k.ksel[table * 2], b = k.ksel[table * 2 + 1];
    std::string s;
    s += comp[a & 3];
    s += comp[(a >> 2) & 3];
    s += comp[b & 3];
    s += comp[(b >> 2) & 3];
    return s;
}
