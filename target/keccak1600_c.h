#ifndef KECCAK1600_C_H
#define KECCAK1600_C_H

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t BitVector;

/* Word in the state: per-bit small mask (0..3) and per-word caremask */
typedef struct {
    uint8_t bitmasks[64]; /* per-bit small mask value (0..3) */
    struct {
        uint64_t canbe1; /* bit i indicates whether bit i can be 1 */
        uint64_t care;   /* bit i indicates whether bit i is relevant (care) */
    } caremask;
} KeccakWord;

/* Full Keccak-1600 state: 25 lanes */
typedef struct {
    KeccakWord words[25];
} Keccak1600State;

/* Vertical 5-bit mask used for S-box processing */
typedef struct {
    uint8_t bitmasks[5]; /* order: bitmasks[0] corresponds to lane+4 down to bitmasks[4] lane+0 */
    struct {
        uint8_t canbe1; /* low 5 bits pack canbe1 for the 5 lanes */
        uint8_t care;   /* low 5 bits pack care for the 5 lanes */
    } caremask;
} KeccakVerticalMask;

/* Rotate macros */
#define KECCAK_ROTR(x,n) (((x)>>(n))|((x)<<(64-(n))))
#define KECCAK_ROTL(x,n) (((x)<<(n))|((x)>>(64-(n))))

/* State helpers */
void keccak1600_state_init(Keccak1600State* s);
Keccak1600State* keccak1600_state_clone(const Keccak1600State* s);
void keccak1600_state_print(const Keccak1600State* s, FILE* stream);

/* Linear layer (theta + rho + pi) */
void keccak1600_linear(const BitVector in[25], BitVector out[25]);

/* 5-bit S-box (Keccak small S-box used vertically) */
uint8_t keccak1600_sbox(uint8_t in);

/* Vertical mask helpers */
void keccak1600_get_vertical_mask(unsigned int b, const Keccak1600State* s, KeccakVerticalMask* out);
void keccak1600_set_vertical_mask(unsigned int b, Keccak1600State* s, const KeccakVerticalMask* mask);

#ifdef __cplusplus
}
#endif

#endif /* KECCAK1600_C_H */
