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

static int random_legal_action(Position *p)
{
    Move pseudo[SHOGI_MAX_MOVES];
    Move legal[2 * SHOGI_MAX_MOVES];
    Drop pseudo_drops[SHOGI_MAX_MOVES];
    Drop legal_drops[SHOGI_MAX_MOVES];
    int count, nm = 0, nd = 0;

    count = generate_pseudo_legal_ref(p, pseudo, SHOGI_MAX_MOVES);
    assert(count >= 0 && count <= SHOGI_MAX_MOVES);
    for (int i = 0; i < count; ++i) {
        Move m = pseudo[i];
        Position trial;
        m.promote = 0;
        trial = *p;
        if (position_apply_legal_move(&trial, m))
            legal[nm++] = m;
        m.promote = 1;
        trial = *p;
        if (position_apply_legal_move(&trial, m))
            legal[nm++] = m;
    }

    count = generate_pseudo_legal_drops_ref(p, pseudo_drops, SHOGI_MAX_MOVES);
    assert(count >= 0 && count <= SHOGI_MAX_MOVES);
    for (int i = 0; i < count; ++i) {
        Position trial = *p;
        if (position_apply_drop_if_king_safe(&trial, pseudo_drops[i]))
            legal_drops[nd++] = pseudo_drops[i];
    }

    if (nm + nd == 0)
        return 0;
    {
        unsigned pick = rnd() % (unsigned)(nm + nd);
        if (pick < (unsigned)nm)
            return position_apply_legal_move(p, legal[pick]);
        return position_apply_drop_if_king_safe(p, legal_drops[pick - (unsigned)nm]);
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

    /* Put both kings on the moving side's dead rank to maximize drops. */
    for (int side = 0; side < 2; ++side) {
        Drop drops[SHOGI_MAX_MOVES];
        memset(&p, 0, sizeof(p));
        p.side_to_move = (uint8_t)side;
        if (side == 0) {
            p.board[0] = MAKE_PIECE(1, KING);
            p.board[8] = MAKE_PIECE(0, KING);
        } else {
            p.board[72] = MAKE_PIECE(0, KING);
            p.board[80] = MAKE_PIECE(1, KING);
        }
        for (int kind = PAWN; kind <= ROOK; ++kind)
            p.hand[side][kind - PAWN] = 1;
        assert(generate_pseudo_legal_drops_ref(&p, drops, SHOGI_MAX_MOVES) == 523);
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

    /* Play deterministic random legal games and compare every reached
       position, including real captures, promotions, checks and drops. */
    for (unsigned game = 0; game < 16; ++game) {
        position_start(&p);
        for (unsigned ply = 0; ply < 180; ++ply) {
            compare_position(&p, id++);
            if (!random_legal_action(&p))
                break;
        }
    }

    puts("Mailbox10 differential tests passed.");
    return 0;
}
