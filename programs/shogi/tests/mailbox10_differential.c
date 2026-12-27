#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "shogi.h"

int generate_pseudo_legal_ref(const Position *, Move *, int);
int generate_pseudo_legal_drops_ref(const Position *, Drop *, int);
int generate_pseudo_legal_mailbox10(const Position *, Move *, int);
int generate_pseudo_legal_drops_mailbox10(const Position *, Drop *, int);

static uint32_t rng_state = 0x91e10da5u;

static uint32_t rnd(void)
{
    rng_state = rng_state * 1664525u + 1013904223u;
    return rng_state;
}

static int cmp_move(const void *aa, const void *bb)
{
    const Move *a = aa, *b = bb;
    if (a->from != b->from) return (int)a->from - (int)b->from;
    return (int)a->to - (int)b->to;
}

static int cmp_drop(const void *aa, const void *bb)
{
    const Drop *a = aa, *b = bb;
    if (a->kind != b->kind) return (int)a->kind - (int)b->kind;
    return (int)a->to - (int)b->to;
}

static void compare_position(const Position *p, unsigned id)
{
    Move ref[SHOGI_MAX_MOVES], compact[SHOGI_MAX_MOVES];
    Drop ref_drops[SHOGI_MAX_MOVES], compact_drops[SHOGI_MAX_MOVES];
    int nr = generate_pseudo_legal_ref(p, ref, SHOGI_MAX_MOVES);
    int nc = generate_pseudo_legal_mailbox10(p, compact, SHOGI_MAX_MOVES);

    if (nr != nc || nr < 0 || nr > SHOGI_MAX_MOVES) {
        fprintf(stderr, "move count mismatch at case %u: ref=%d compact=%d\n",
                id, nr, nc);
        abort();
    }
    qsort(ref, (size_t)nr, sizeof(ref[0]), cmp_move);
    qsort(compact, (size_t)nc, sizeof(compact[0]), cmp_move);
    for (int i = 0; i < nr; ++i) {
        if (ref[i].from != compact[i].from || ref[i].to != compact[i].to) {
            fprintf(stderr, "move mismatch at case %u index %d: %u->%u / %u->%u\n",
                    id, i, (unsigned)ref[i].from, (unsigned)ref[i].to,
                    (unsigned)compact[i].from, (unsigned)compact[i].to);
            abort();
        }
    }

    nr = generate_pseudo_legal_drops_ref(p, ref_drops, SHOGI_MAX_MOVES);
    nc = generate_pseudo_legal_drops_mailbox10(p, compact_drops, SHOGI_MAX_MOVES);
    if (nr != nc || nr < 0 || nr > SHOGI_MAX_MOVES) {
        fprintf(stderr, "drop count mismatch at case %u: ref=%d compact=%d\n",
                id, nr, nc);
        abort();
    }
    qsort(ref_drops, (size_t)nr, sizeof(ref_drops[0]), cmp_drop);
    qsort(compact_drops, (size_t)nc, sizeof(compact_drops[0]), cmp_drop);
    for (int i = 0; i < nr; ++i) {
        if (ref_drops[i].kind != compact_drops[i].kind ||
            ref_drops[i].to != compact_drops[i].to) {
            fprintf(stderr, "drop mismatch at case %u index %d\n", id, i);
            abort();
        }
    }
}

int main(void)
{
    Position p;
    unsigned id = 0;

    /* Exhaust every piece kind, side, and source square on an empty board. */
    for (int side = 0; side < 2; ++side)
        for (int kind = PAWN; kind <= DRAGON; ++kind)
            for (int square = 0; square < SHOGI_SQUARES; ++square) {
                memset(&p, 0, sizeof(p));
                p.side_to_move = (uint8_t)side;
                p.board[square] = MAKE_PIECE(side, kind);
                compare_position(&p, id++);
            }

    /* Check all-occupancy boundaries and maximum drop candidate pressure. */
    for (int side = 0; side < 2; ++side) {
        memset(&p, 0, sizeof(p));
        p.side_to_move = (uint8_t)side;
        p.board[0] = MAKE_PIECE(1 - side, KING);
        p.board[8] = MAKE_PIECE(side, KING);
        for (int kind = PAWN; kind <= ROOK; ++kind)
            p.hand[side][kind - PAWN] = 1;
        compare_position(&p, id++);
    }

    /* Deterministic random boards exercise blockers, captures and drops. */
    for (unsigned sample = 0; sample < 20000; ++sample) {
        memset(&p, 0, sizeof(p));
        p.side_to_move = (uint8_t)(rnd() & 1u);
        for (int square = 0; square < SHOGI_SQUARES; ++square) {
            if ((rnd() & 3u) != 0) continue;
            unsigned kind = 1u + rnd() % DRAGON;
            unsigned side = rnd() & 1u;
            p.board[square] = MAKE_PIECE(side, kind);
        }
        for (int side = 0; side < 2; ++side)
            for (int kind = 0; kind < SHOGI_HAND_TYPES; ++kind)
                p.hand[side][kind] = (uint8_t)(rnd() % 4u);
        compare_position(&p, id++);
    }

    puts("Mailbox10 differential tests passed.");
    return 0;
}
