#ifndef PROST256_PERMUTATION_C_H
#define PROST256_PERMUTATION_C_H

#include "tool/permutation_c.h"
#include "target/prost256_c.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Prost256PermutationC Prost256PermutationC;

struct Prost256PermutationC {
    PermutationC* base;
    void** sbox_layers; /* placeholders for layer pointers (not yet implemented) */
    void** linear_layers;
    void** saved_sbox_layers;
    void** saved_linear_layers;
};

/* lifecycle */
Prost256PermutationC* prost256_permutation_c_create(unsigned int rounds);
void prost256_permutation_c_free(Prost256PermutationC* p);
Prost256PermutationC* prost256_permutation_c_clone(const Prost256PermutationC* p);

/* utilities */
void prost256_permutation_c_touchall(Prost256PermutationC* p);
void prost256_permutation_c_print_with_probability(const Prost256PermutationC* p, FILE* stream, unsigned int offset);

#ifdef __cplusplus
}
#endif

#endif /* PROST256_PERMUTATION_C_H */
