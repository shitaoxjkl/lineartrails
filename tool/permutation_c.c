#include "tool/permutation_c.h"
#include <string.h>

PermutationC* permutation_c_create(unsigned int rounds) {
    PermutationC* p = (PermutationC*)malloc(sizeof(PermutationC));
    if (!p) return NULL;
    p->rounds = rounds;
    p->num_state_masks = 2 * rounds + 1;
    p->state_masks = (void**)calloc(p->num_state_masks, sizeof(void*));
    p->saved_state_masks = (void**)calloc(p->num_state_masks, sizeof(void*));
    return p;
}

void permutation_c_free(PermutationC* p) {
    if (!p) return;
    if (p->state_masks) {
        free(p->state_masks);
    }
    if (p->saved_state_masks) {
        free(p->saved_state_masks);
    }
    free(p);
}

PermutationC* permutation_c_clone(const PermutationC* p) {
    if (!p) return NULL;
    PermutationC* c = permutation_c_create(p->rounds);
    if (!c) return NULL;
    /* shallow copy pointers (deep clone of states should be done by caller if needed) */
    memcpy(c->state_masks, p->state_masks, sizeof(void*) * p->num_state_masks);
    memcpy(c->saved_state_masks, p->saved_state_masks, sizeof(void*) * p->num_state_masks);
    return c;
}

void permutation_c_touchall(PermutationC* p) {
    (void)p; /* no-op for now */
}

void permutation_c_print_with_probability(const PermutationC* p, FILE* stream, unsigned int offset) {
    if (!stream) stream = stdout;
    fprintf(stream, "PermutationC: rounds=%u, offset=%u\n", p ? p->rounds : 0, offset);
}
