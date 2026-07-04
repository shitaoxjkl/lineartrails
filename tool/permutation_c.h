#ifndef PERMUTATION_C_H
#define PERMUTATION_C_H

#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct PermutationC PermutationC;

struct PermutationC {
    unsigned int rounds;
    void** state_masks; /* array of pointers to state masks (size 2*rounds + 1) */
    void** saved_state_masks;
    unsigned int num_state_masks;
};

/* lifecycle */
PermutationC* permutation_c_create(unsigned int rounds);
void permutation_c_free(PermutationC* p);
PermutationC* permutation_c_clone(const PermutationC* p);

/* utilities */
void permutation_c_touchall(PermutationC* p);
void permutation_c_print_with_probability(const PermutationC* p, FILE* stream, unsigned int offset);

#ifdef __cplusplus
}
#endif

#endif /* PERMUTATION_C_H */
