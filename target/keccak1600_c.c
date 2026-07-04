#include "target/keccak1600_c.h"
#include <string.h>
#include <assert.h>

void keccak1600_state_init(Keccak1600State* s) {
    if (!s) return;
    memset(s, 0, sizeof(*s));
}

Keccak1600State* keccak1600_state_clone(const Keccak1600State* s) {
    if (!s) return NULL;
    Keccak1600State* obj = (Keccak1600State*)malloc(sizeof(Keccak1600State));
    if (!obj) return NULL;
    memcpy(obj, s, sizeof(*s));
    return obj;
}

void keccak1600_state_print(const Keccak1600State* s, FILE* stream) {
    if (!s) return;
    if (!stream) stream = stdout;
    /* Default textual representation: print each lane as 64 symbols based on bitmasks */
    const char symbol[4] = {'#', '1', '0', '?'};
    for (int w = 0; w < 25; ++w) {
        /* print MSB first (bit 63 down to 0) to match original code which iterated rbegin */
        for (int b = 63; b >= 0; --b) {
            uint8_t v = s->words[w].bitmasks[b] & 0x3;
            fputc(symbol[v], stream);
        }
        fputc('\n', stream);
    }
}

void keccak1600_linear(const BitVector in[25], BitVector out[25]) {
    assert(in && out);
    BitVector t[25];
    BitVector p[5];
    static const int R[5][5] = {
        {  0, 36,  3, 41, 18 },
        {  1, 44, 10, 45,  2 },
        { 62,  6, 43, 15, 61 },
        { 28, 55, 25, 21, 56 },
        { 27, 20, 39,  8, 14 } };
    /* parity of each lane */
    p[0] = in[0] ^ in[5] ^ in[10] ^ in[15] ^ in[20];
    p[1] = in[1] ^ in[6] ^ in[11] ^ in[16] ^ in[21];
    p[2] = in[2] ^ in[7] ^ in[12] ^ in[17] ^ in[22];
    p[3] = in[3] ^ in[8] ^ in[13] ^ in[18] ^ in[23];
    p[4] = in[4] ^ in[9] ^ in[14] ^ in[19] ^ in[24];
    /* theta without parity */
    t[0] = in[0] ^ p[4] ^ KECCAK_ROTL(p[1], 1);
    t[1] = in[1] ^ p[0] ^ KECCAK_ROTL(p[2], 1);
    t[2] = in[2] ^ p[1] ^ KECCAK_ROTL(p[3], 1);
    t[3] = in[3] ^ p[2] ^ KECCAK_ROTL(p[4], 1);
    t[4] = in[4] ^ p[3] ^ KECCAK_ROTL(p[0], 1);
    t[5] = in[5] ^ p[4] ^ KECCAK_ROTL(p[1], 1);
    t[6] = in[6] ^ p[0] ^ KECCAK_ROTL(p[2], 1);
    t[7] = in[7] ^ p[1] ^ KECCAK_ROTL(p[3], 1);
    t[8] = in[8] ^ p[2] ^ KECCAK_ROTL(p[4], 1);
    t[9] = in[9] ^ p[3] ^ KECCAK_ROTL(p[0], 1);
    t[10] = in[10] ^ p[4] ^ KECCAK_ROTL(p[1], 1);
    t[11] = in[11] ^ p[0] ^ KECCAK_ROTL(p[2], 1);
    t[12] = in[12] ^ p[1] ^ KECCAK_ROTL(p[3], 1);
    t[13] = in[13] ^ p[2] ^ KECCAK_ROTL(p[4], 1);
    t[14] = in[14] ^ p[3] ^ KECCAK_ROTL(p[0], 1);
    t[15] = in[15] ^ p[4] ^ KECCAK_ROTL(p[1], 1);
    t[16] = in[16] ^ p[0] ^ KECCAK_ROTL(p[2], 1);
    t[17] = in[17] ^ p[1] ^ KECCAK_ROTL(p[3], 1);
    t[18] = in[18] ^ p[2] ^ KECCAK_ROTL(p[4], 1);
    t[19] = in[19] ^ p[3] ^ KECCAK_ROTL(p[0], 1);
    t[20] = in[20] ^ p[4] ^ KECCAK_ROTL(p[1], 1);
    t[21] = in[21] ^ p[0] ^ KECCAK_ROTL(p[2], 1);
    t[22] = in[22] ^ p[1] ^ KECCAK_ROTL(p[3], 1);
    t[23] = in[23] ^ p[2] ^ KECCAK_ROTL(p[4], 1);
    t[24] = in[24] ^ p[3] ^ KECCAK_ROTL(p[0], 1);
    /* rho, pi */
    for (int y = 0; y < 5; ++y) {
        for (int x = 0; x < 5; ++x) {
            int dst = 5 * (((2 * x + 3 * y) % 5)) + y;
            int src = x + 5 * y;
            int rot = (64 - R[x][y]) % 64;
            out[dst] = KECCAK_ROTR(t[src], rot);
        }
    }
}

uint8_t keccak1600_sbox(uint8_t in) {
    static const uint8_t sbox[32] = {
        0, 5, 10, 11, 20, 17, 22, 23, 9, 12, 3, 2, 13, 8, 15, 14,
        18, 21, 24, 27, 6, 1, 4, 7, 26, 29, 16, 19, 30, 25, 28, 31
    };
    return sbox[in & 0x1f] & 0x1f;
}

void keccak1600_get_vertical_mask(unsigned int b, const Keccak1600State* s, KeccakVerticalMask* out) {
    assert(s && out);
    unsigned int lane_group = (b / 64) * 5;
    unsigned int bit = b % 64;
    /* order matches original: { lane+4, lane+3, lane+2, lane+1, lane+0 } */
    out->bitmasks[0] = s->words[lane_group + 4].bitmasks[bit];
    out->bitmasks[1] = s->words[lane_group + 3].bitmasks[bit];
    out->bitmasks[2] = s->words[lane_group + 2].bitmasks[bit];
    out->bitmasks[3] = s->words[lane_group + 1].bitmasks[bit];
    out->bitmasks[4] = s->words[lane_group + 0].bitmasks[bit];
    /* pack canbe1 and care low 5 bits */
    out->caremask.canbe1 = (uint8_t)( ((s->words[lane_group+4].caremask.canbe1 >> bit) & 1ULL) << 4 |
                                      ((s->words[lane_group+3].caremask.canbe1 >> bit) & 1ULL) << 3 |
                                      ((s->words[lane_group+2].caremask.canbe1 >> bit) & 1ULL) << 2 |
                                      ((s->words[lane_group+1].caremask.canbe1 >> bit) & 1ULL) << 1 |
                                      ((s->words[lane_group+0].caremask.canbe1 >> bit) & 1ULL) << 0 );
    out->caremask.care = (uint8_t)( ((s->words[lane_group+4].caremask.care >> bit) & 1ULL) << 4 |
                                    ((s->words[lane_group+3].caremask.care >> bit) & 1ULL) << 3 |
                                    ((s->words[lane_group+2].caremask.care >> bit) & 1ULL) << 2 |
                                    ((s->words[lane_group+1].caremask.care >> bit) & 1ULL) << 1 |
                                    ((s->words[lane_group+0].caremask.care >> bit) & 1ULL) << 0 );
}

void keccak1600_set_vertical_mask(unsigned int b, Keccak1600State* s, const KeccakVerticalMask* mask) {
    assert(s && mask);
    unsigned int lane_group = (b / 64) * 5;
    unsigned int bit = b % 64;
    s->words[lane_group + 0].bitmasks[bit] = mask->bitmasks[4];
    s->words[lane_group + 1].bitmasks[bit] = mask->bitmasks[3];
    s->words[lane_group + 2].bitmasks[bit] = mask->bitmasks[2];
    s->words[lane_group + 3].bitmasks[bit] = mask->bitmasks[1];
    s->words[lane_group + 4].bitmasks[bit] = mask->bitmasks[0];
    uint64_t m = ~(1ULL << bit);
    /* update per-word caremask.canbe1 */
    s->words[lane_group + 0].caremask.canbe1 = (s->words[lane_group + 0].caremask.canbe1 & m) | (uint64_t)(((mask->caremask.canbe1 >> 0) & 1U) << bit);
    s->words[lane_group + 1].caremask.canbe1 = (s->words[lane_group + 1].caremask.canbe1 & m) | (uint64_t)(((mask->caremask.canbe1 >> 1) & 1U) << bit);
    s->words[lane_group + 2].caremask.canbe1 = (s->words[lane_group + 2].caremask.canbe1 & m) | (uint64_t)(((mask->caremask.canbe1 >> 2) & 1U) << bit);
    s->words[lane_group + 3].caremask.canbe1 = (s->words[lane_group + 3].caremask.canbe1 & m) | (uint64_t)(((mask->caremask.canbe1 >> 3) & 1U) << bit);
    s->words[lane_group + 4].caremask.canbe1 = (s->words[lane_group + 4].caremask.canbe1 & m) | (uint64_t)(((mask->caremask.canbe1 >> 4) & 1U) << bit);
    /* update per-word caremask.care */
    s->words[lane_group + 0].caremask.care = (s->words[lane_group + 0].caremask.care & m) | (uint64_t)(((mask->caremask.care >> 0) & 1U) << bit);
    s->words[lane_group + 1].caremask.care = (s->words[lane_group + 1].caremask.care & m) | (uint64_t)(((mask->caremask.care >> 1) & 1U) << bit);
    s->words[lane_group + 2].caremask.care = (s->words[lane_group + 2].caremask.care & m) | (uint64_t)(((mask->caremask.care >> 2) & 1U) << bit);
    s->words[lane_group + 3].caremask.care = (s->words[lane_group + 3].caremask.care & m) | (uint64_t)(((mask->caremask.care >> 3) & 1U) << bit);
    s->words[lane_group + 4].caremask.care = (s->words[lane_group + 4].caremask.care & m) | (uint64_t)(((mask->caremask.care >> 4) & 1U) << bit);
}
