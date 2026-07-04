#ifndef KECCAK1600_PERMUTATION_C_H
#define KECCAK1600_PERMUTATION_C_H

#include "tool/permutation_c.h"
#include "target/keccak1600_c.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Keccak1600PermutationC Keccak1600PermutationC;

struct Keccak1600PermutationC {
    PermutationC* base;
    void** sbox_layers;
    void** linear_layers;
    void** saved_sbox_layers;
    void** saved_linear_layers;
};

/* lifecycle */
Keccak1600PermutationC* keccak1600_permutation_c_create(unsigned int rounds);
void keccak1600_permutation_c_free(Keccak1600PermutationC* p);
Keccak1600PermutationC* keccak1600_permutation_c_clone(const Keccak1600PermutationC* p);

/* core */
int keccak1600_permutation_c_update(Keccak1600PermutationC* p);
void keccak1600_permutation_c_touchall(Keccak1600PermutationC* p);
void keccak1600_permutation_c_print_with_probability(const Keccak1600PermutationC* p, FILE* stream, unsigned int offset);

#ifdef __cplusplus
}
#endif

#endif /* KECCAK1600_PERMUTATION_C_H */
