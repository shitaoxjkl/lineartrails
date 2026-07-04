#ifndef PROST256_C_H
#define PROST256_C_H

#include <stdint.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef uint32_t ProstBitVector;

typedef struct {
    uint8_t bitmasks[32];
    struct {
        uint32_t canbe1;
        uint32_t care;
    } caremask;
} ProstWord;

typedef struct {
    ProstWord words[16];
} Prost256State;

typedef struct {
    uint8_t bitmasks[4];
    struct {
        uint8_t canbe1; /* low 4 bits */
        uint8_t care;   /* low 4 bits */
    } caremask;
} Prost256VerticalMask;

#define PROST_ROTR32(x,n) ((((x) >> (n)) | ((x) << (32 - (n)))) & 0xFFFFFFFFu)

/* State helpers */
void prost256_state_init(Prost256State* s);
Prost256State* prost256_state_clone(const Prost256State* s);
void prost256_state_print(const Prost256State* s, FILE* stream);

/* S-box */
uint8_t prost256_sbox(uint8_t in);

/* Linear layer: parity = 0 (even) or 1 (odd) */
void prost256_linear(const ProstBitVector in[16], ProstBitVector out[16], unsigned int parity);

/* Vertical mask helpers */
void prost256_get_vertical_mask(unsigned int b, const Prost256State* s, Prost256VerticalMask* out);
void prost256_set_vertical_mask(unsigned int b, Prost256State* s, const Prost256VerticalMask* mask);

#ifdef __cplusplus
}
#endif

#endif /* PROST256_C_H */
