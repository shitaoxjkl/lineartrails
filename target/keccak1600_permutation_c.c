#include "target/keccak1600_permutation_c.h"
#include <stdlib.h>
#include <string.h>
#include <assert.h>

Keccak1600PermutationC* keccak1600_permutation_c_create(unsigned int rounds) {
    Keccak1600PermutationC* p = (Keccak1600PermutationC*)malloc(sizeof(Keccak1600PermutationC));
    if (!p) return NULL;
    p->base = permutation_c_create(rounds);
    if (!p->base) { free(p); return NULL; }
    unsigned int n = p->base->num_state_masks;
    for (unsigned int i = 0; i < n; ++i) {
        Keccak1600State* s = (Keccak1600State*)malloc(sizeof(Keccak1600State));
        if (!s) { keccak1600_permutation_c_free(p); return NULL; }
        keccak1600_state_init(s);
        p->base->state_masks[i] = s;
        Keccak1600State* ss = (Keccak1600State*)malloc(sizeof(Keccak1600State));
        if (!ss) { keccak1600_permutation_c_free(p); return NULL; }
        keccak1600_state_init(ss);
        p->base->saved_state_masks[i] = ss;
    }
    p->sbox_layers = NULL;
    p->linear_layers = NULL;
    p->saved_sbox_layers = NULL;
    p->saved_linear_layers = NULL;
    return p;
}

void keccak1600_permutation_c_free(Keccak1600PermutationC* p) {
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

Keccak1600PermutationC* keccak1600_permutation_c_clone(const Keccak1600PermutationC* p) {
    if (!p) return NULL;
    Keccak1600PermutationC* c = keccak1600_permutation_c_create(p->base->rounds);
    if (!c) return NULL;
    unsigned int n = p->base->num_state_masks;
    for (unsigned int i = 0; i < n; ++i) {
        if (p->base->state_masks[i]) {
            memcpy(c->base->state_masks[i], p->base->state_masks[i], sizeof(Keccak1600State));
        }
        if (p->base->saved_state_masks[i]) {
            memcpy(c->base->saved_state_masks[i], p->base->saved_state_masks[i], sizeof(Keccak1600State));
        }
    }
    return c;
}

int keccak1600_permutation_c_update(Keccak1600PermutationC* p) {
    /* NOTE: full update requires SboxLayer/LinearLayer implementations in C.
       For now, this function is a placeholder returning success. */
    (void)p;
    return 1;
}

void keccak1600_permutation_c_touchall(Keccak1600PermutationC* p) {
    if (!p) return;
    permutation_c_touchall(p->base);
}

void keccak1600_permutation_c_print_with_probability(const Keccak1600PermutationC* p, FILE* stream, unsigned int offset) {
    permutation_c_print_with_probability(p ? p->base : NULL, stream, offset);
}
