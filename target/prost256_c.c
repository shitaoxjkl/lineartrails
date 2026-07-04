#include "target/prost256_c.h"
#include <stdlib.h>
#include <string.h>
#include <assert.h>

void prost256_state_init(Prost256State* s) {
    if (!s) return;
    memset(s, 0, sizeof(*s));
}

Prost256State* prost256_state_clone(const Prost256State* s) {
    if (!s) return NULL;
    Prost256State* obj = (Prost256State*)malloc(sizeof(Prost256State));
    if (!obj) return NULL;
    memcpy(obj, s, sizeof(*s));
    return obj;
}

void prost256_state_print(const Prost256State* s, FILE* stream) {
    if (!s) return;
    if (!stream) stream = stdout;
    const char symbol[4] = {'#', '1', '0', '?'};
    for (int w = 0; w < 16; ++w) {
        for (int b = 31; b >= 0; --b) {
            uint8_t v = s->words[w].bitmasks[b] & 0x3;
            fputc(symbol[v], stream);
        }
        fputc('\n', stream);
    }
}

uint8_t prost256_sbox(uint8_t in) {
    static const uint8_t sbox[16] = { 0,4,8,0xF,1,5,0xE,9,2,7,0xA,0xC,0xB,0xD,6,3 };
    return sbox[in & 0xF] & 0xF;
}

void prost256_linear(const ProstBitVector in[16], ProstBitVector out[16], unsigned int parity) {
    assert(in && out);
    ProstBitVector tmp[16];
    /* Multiply by MDS Matrix (as in original reference) */
    tmp[ 0] = in[ 0] ^ in[ 4] ^ in[ 7] ^ in[10] ^ in[12] ^ in[14] ^ in[15];
    tmp[ 1] = in[ 1] ^ in[ 4] ^ in[11] ^ in[12] ^ in[15];
    tmp[ 2] = in[ 2] ^ in[ 5] ^ in[ 8] ^ in[ 9] ^ in[12];
    tmp[ 3] = in[ 3] ^ in[ 6] ^ in[ 9] ^ in[10] ^ in[13];
    tmp[ 4] = in[ 0] ^ in[ 3] ^ in[ 4] ^ in[ 8] ^ in[10] ^ in[11] ^ in[14];
    tmp[ 5] = in[ 0] ^ in[ 5] ^ in[ 8] ^ in[11] ^ in[15];
    tmp[ 6] = in[ 1] ^ in[ 6] ^ in[ 8] ^ in[12] ^ in[13];
    tmp[ 7] = in[ 2] ^ in[ 7] ^ in[ 9] ^ in[13] ^ in[14];
    tmp[ 8] = in[ 2] ^ in[ 4] ^ in[ 6] ^ in[ 7] ^ in[ 8] ^ in[12] ^ in[15];
    tmp[ 9] = in[ 3] ^ in[ 4] ^ in[ 7] ^ in[ 9] ^ in[12];
    tmp[10] = in[ 0] ^ in[ 1] ^ in[ 4] ^ in[10] ^ in[13];
    tmp[11] = in[ 1] ^ in[ 2] ^ in[ 5] ^ in[11] ^ in[14];
    tmp[12] = in[ 0] ^ in[ 2] ^ in[ 3] ^ in[ 6] ^ in[ 8] ^ in[11] ^ in[12];
    tmp[13] = in[ 0] ^ in[ 3] ^ in[ 7] ^ in[ 8] ^ in[13];
    tmp[14] = in[ 0] ^ in[ 4] ^ in[ 5] ^ in[ 9] ^ in[14];
    tmp[15] = in[ 1] ^ in[ 5] ^ in[ 6] ^ in[10] ^ in[15];

    if (!(parity & 1)) {
        /* even rounds */
        out[0*4+0] = tmp[0*4+0];
        out[0*4+1] = tmp[0*4+1];
        out[0*4+2] = tmp[0*4+2];
        out[0*4+3] = tmp[0*4+3];

        out[1*4+0] = PROST_ROTR32(tmp[1*4+0],4);
        out[1*4+1] = PROST_ROTR32(tmp[1*4+1],4);
        out[1*4+2] = PROST_ROTR32(tmp[1*4+2],4);
        out[1*4+3] = PROST_ROTR32(tmp[1*4+3],4);

        out[2*4+0] = PROST_ROTR32(tmp[2*4+0],12);
        out[2*4+1] = PROST_ROTR32(tmp[2*4+1],12);
        out[2*4+2] = PROST_ROTR32(tmp[2*4+2],12);
        out[2*4+3] = PROST_ROTR32(tmp[2*4+3],12);

        out[3*4+0] = PROST_ROTR32(tmp[3*4+0],26);
        out[3*4+1] = PROST_ROTR32(tmp[3*4+1],26);
        out[3*4+2] = PROST_ROTR32(tmp[3*4+2],26);
        out[3*4+3] = PROST_ROTR32(tmp[3*4+3],26);
    } else {
        /* odd rounds */
        out[0*4+0] = PROST_ROTR32(tmp[0*4+0],1);
        out[0*4+1] = PROST_ROTR32(tmp[0*4+1],1);
        out[0*4+2] = PROST_ROTR32(tmp[0*4+2],1);
        out[0*4+3] = PROST_ROTR32(tmp[0*4+3],1);

        out[1*4+0] = PROST_ROTR32(tmp[1*4+0],24);
        out[1*4+1] = PROST_ROTR32(tmp[1*4+1],24);
        out[1*4+2] = PROST_ROTR32(tmp[1*4+2],24);
        out[1*4+3] = PROST_ROTR32(tmp[1*4+3],24);

        out[2*4+0] = PROST_ROTR32(tmp[2*4+0],26);
        out[2*4+1] = PROST_ROTR32(tmp[2*4+1],26);
        out[2*4+2] = PROST_ROTR32(tmp[2*4+2],26);
        out[2*4+3] = PROST_ROTR32(tmp[2*4+3],26);

        out[3*4+0] = PROST_ROTR32(tmp[3*4+0],31);
        out[3*4+1] = PROST_ROTR32(tmp[3*4+1],31);
        out[3*4+2] = PROST_ROTR32(tmp[3*4+2],31);
        out[3*4+3] = PROST_ROTR32(tmp[3*4+3],31);
    }
}

void prost256_get_vertical_mask(unsigned int b, const Prost256State* s, Prost256VerticalMask* out) {
    assert(s && out);
    unsigned int lane_group = (b / 32) * 4;
    unsigned int bit = b % 32;
    out->bitmasks[0] = s->words[lane_group + 3].bitmasks[bit];
    out->bitmasks[1] = s->words[lane_group + 2].bitmasks[bit];
    out->bitmasks[2] = s->words[lane_group + 1].bitmasks[bit];
    out->bitmasks[3] = s->words[lane_group + 0].bitmasks[bit];
    out->caremask.canbe1 = (uint8_t)( ((s->words[lane_group+3].caremask.canbe1 >> bit) & 1U) << 3 |
                                      ((s->words[lane_group+2].caremask.canbe1 >> bit) & 1U) << 2 |
                                      ((s->words[lane_group+1].caremask.canbe1 >> bit) & 1U) << 1 |
                                      ((s->words[lane_group+0].caremask.canbe1 >> bit) & 1U) << 0 );
    out->caremask.care = (uint8_t)( ((s->words[lane_group+3].caremask.care >> bit) & 1U) << 3 |
                                    ((s->words[lane_group+2].caremask.care >> bit) & 1U) << 2 |
                                    ((s->words[lane_group+1].caremask.care >> bit) & 1U) << 1 |
                                    ((s->words[lane_group+0].caremask.care >> bit) & 1U) << 0 );
}

void prost256_set_vertical_mask(unsigned int b, Prost256State* s, const Prost256VerticalMask* mask) {
    assert(s && mask);
    unsigned int lane_group = (b / 32) * 4;
    unsigned int bit = b % 32;
    s->words[lane_group + 0].bitmasks[bit] = mask->bitmasks[3];
    s->words[lane_group + 1].bitmasks[bit] = mask->bitmasks[2];
    s->words[lane_group + 2].bitmasks[bit] = mask->bitmasks[1];
    s->words[lane_group + 3].bitmasks[bit] = mask->bitmasks[0];
    uint32_t m = ~(1u << bit);
    s->words[lane_group + 0].caremask.canbe1 = (s->words[lane_group + 0].caremask.canbe1 & m) | (uint32_t)(((mask->caremask.canbe1 >> 0) & 1U) << bit);
    s->words[lane_group + 1].caremask.canbe1 = (s->words[lane_group + 1].caremask.canbe1 & m) | (uint32_t)(((mask->caremask.canbe1 >> 1) & 1U) << bit);
    s->words[lane_group + 2].caremask.canbe1 = (s->words[lane_group + 2].caremask.canbe1 & m) | (uint32_t)(((mask->caremask.canbe1 >> 2) & 1U) << bit);
    s->words[lane_group + 3].caremask.canbe1 = (s->words[lane_group + 3].caremask.canbe1 & m) | (uint32_t)(((mask->caremask.canbe1 >> 3) & 1U) << bit);
    s->words[lane_group + 0].caremask.care = (s->words[lane_group + 0].caremask.care & m) | (uint32_t)(((mask->caremask.care >> 0) & 1U) << bit);
    s->words[lane_group + 1].caremask.care = (s->words[lane_group + 1].caremask.care & m) | (uint32_t)(((mask->caremask.care >> 1) & 1U) << bit);
    s->words[lane_group + 2].caremask.care = (s->words[lane_group + 2].caremask.care & m) | (uint32_t)(((mask->caremask.care >> 2) & 1U) << bit);
    s->words[lane_group + 3].caremask.care = (s->words[lane_group + 3].caremask.care & m) | (uint32_t)(((mask->caremask.care >> 3) & 1U) << bit);
}
