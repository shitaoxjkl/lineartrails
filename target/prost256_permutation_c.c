#include "target/prost256_permutation_c.h"
#include <stdlib.h>
#include <string.h>
#include <assert.h>

Prost256PermutationC* prost256_permutation_c_create(unsigned int rounds) {
    Prost256PermutationC* p = (Prost256PermutationC*)malloc(sizeof(Prost256PermutationC));
    if (!p) return NULL;
    p->base = permutation_c_create(rounds);
    if (!p->base) { free(p); return NULL; }
    unsigned int n = p->base->num_state_masks;
    /* allocate Prost256State instances and assign into base arrays */
    for (unsigned int i = 0; i < n; ++i) {
        Prost256State* s = (Prost256State*)malloc(sizeof(Prost256State));
        if (!s) { prost256_permutation_c_free(p); return NULL; }
        prost256_state_init(s);
        p->base->state_masks[i] = s;
        /* also create saved state masks */
        Prost256State* ss = (Prost256State*)malloc(sizeof(Prost256State));
        if (!ss) { prost256_permutation_c_free(p); return NULL; }
        prost256_state_init(ss);
        p->base->saved_state_masks[i] = ss;
    }
    /* layers placeholders */
    p->sbox_layers = NULL;
    p->linear_layers = NULL;
    p->saved_sbox_layers = NULL;
    p->saved_linear_layers = NULL;
    return p;
}

void prost256_permutation_c_free(Prost256PermutationC* p) {
    if (!p) return;
    if (p->base) {
        if (p->base->state_masks) {
            for (unsigned int i = 0; i < p->base->num_state_masks; ++i) {
                if (p->base->state_masks[i]) {
                    free(p->base->state_masks[i]);
                    p->base->state_masks[i] = NULL;
                }
                if (p->base->saved_state_masks[i]) {
                    free(p->base->saved_state_masks[i]);
                    p->base->saved_state_masks[i] = NULL;
                }
            }
        }
        permutation_c_free(p->base);
        p->base = NULL;
    }
    if (p->sbox_layers) free(p->sbox_layers);
    if (p->linear_layers) free(p->linear_layers);
    if (p->saved_sbox_layers) free(p->saved_sbox_layers);
    if (p->saved_linear_layers) free(p->saved_linear_layers);
    free(p);
}

Prost256PermutationC* prost256_permutation_c_clone(const Prost256PermutationC* p) {
    if (!p) return NULL;
    Prost256PermutationC* c = prost256_permutation_c_create(p->base->rounds);
    if (!c) return NULL;
    unsigned int n = p->base->num_state_masks;
    /* deep copy state contents */
    for (unsigned int i = 0; i < n; ++i) {
        if (p->base->state_masks[i]) {
            memcpy(c->base->state_masks[i], p->base->state_masks[i], sizeof(Prost256State));
        }
        if (p->base->saved_state_masks[i]) {
            memcpy(c->base->saved_state_masks[i], p->base->saved_state_masks[i], sizeof(Prost256State));
        }
    }
    return c;
}

void prost256_permutation_c_touchall(Prost256PermutationC* p) {
    if (!p) return;
    permutation_c_touchall(p->base);
}

void prost256_permutation_c_print_with_probability(const Prost256PermutationC* p, FILE* stream, unsigned int offset) {
    permutation_c_print_with_probability(p ? p->base : NULL, stream, offset);
}
