#include "shogi.h"

#include <limits.h>
#include <string.h>

#define SEARCH_INFINITY 32000
#define SEARCH_MATE 30000
#define SEARCH_MAX_DEPTH 8

typedef struct {
    uint64_t nodes;
} SearchContext;

static int piece_value(int kind)
{
    switch (kind) {
    case PAWN: return 100;
    case LANCE: return 300;
    case KNIGHT: return 320;
    case SILVER: return 450;
    case GOLD: return 550;
    case BISHOP: return 800;
    case ROOK: return 1000;
    case KING: return 0;
    case PRO_PAWN:
    case PRO_LANCE:
    case PRO_KNIGHT:
    case PRO_SILVER: return 550;
    case HORSE: return 950;
    case DRAGON: return 1150;
    default: return 0;
    }
}

static int evaluate_position(const Position *p)
{
    int score = 0;

    for (int square = 0; square < SHOGI_SQUARES; ++square) {
        uint8_t piece = p->board[square];
        int kind;
        int side;
        int rank;
        int advance;
        int value;

        if (piece == EMPTY)
            continue;
        kind = PIECE_KIND(piece);
        side = PIECE_SIDE(piece);
        rank = square / 9;
        advance = side ? rank : 8 - rank;
        value = piece_value(kind);

        /* A small advancement bonus encourages useful pawn development. */
        if (kind == PAWN || kind == LANCE || kind == KNIGHT)
            value += advance * 3;
        score += side ? -value : value;
    }

    for (int side = 0; side < 2; ++side) {
        for (int kind = PAWN; kind <= ROOK; ++kind) {
            int value = piece_value(kind);
            score += (side ? -1 : 1) *
                     value * p->hand[side][kind - PAWN];
        }
    }

    return p->side_to_move ? -score : score;
}

static int search_node(const Position *p, int depth, int alpha, int beta,
                       int ply, SearchContext *context)
{
    Move moves[SHOGI_MAX_MOVES];
    Drop drops[SHOGI_MAX_MOVES];
    int count;
    int best = -SEARCH_INFINITY;
    int legal_count = 0;
    int checked;

    ++context->nodes;
    checked = position_in_check(p, p->side_to_move);
    if (checked < 0)
        return 0;
    if (depth <= 0) {
        /* Do not evaluate a checkmated leaf as an ordinary material position. */
        if (checked && position_has_legal_move(p) == 0)
            return -SEARCH_MATE + ply;
        return evaluate_position(p);
    }

    count = generate_pseudo_legal(p, moves, SHOGI_MAX_MOVES);
    if (count < 0 || count > SHOGI_MAX_MOVES)
        return evaluate_position(p);

    for (int i = 0; i < count; ++i) {
        for (int promote = 0; promote <= 1; ++promote) {
            Position next = *p;
            Move candidate = moves[i];
            int score;

            candidate.promote = (uint8_t)promote;
            if (!position_apply_legal_move(&next, candidate))
                continue;

            ++legal_count;
            score = -search_node(&next, depth - 1, -beta, -alpha,
                                 ply + 1, context);
            if (score > best)
                best = score;
            if (score > alpha)
                alpha = score;
            if (alpha >= beta)
                return best;
        }
    }

    count = generate_pseudo_legal_drops(p, drops, SHOGI_MAX_MOVES);
    if (count < 0 || count > SHOGI_MAX_MOVES)
        return legal_count ? best : evaluate_position(p);

    for (int i = 0; i < count; ++i) {
        Position next = *p;
        int score;

        if (!position_apply_drop_if_king_safe(&next, drops[i]))
            continue;
        ++legal_count;
        score = -search_node(&next, depth - 1, -beta, -alpha,
                             ply + 1, context);
        if (score > best)
            best = score;
        if (score > alpha)
            alpha = score;
        if (alpha >= beta)
            return best;
    }

    if (legal_count == 0)
        return -SEARCH_MATE + ply;
    return best;
}

int shogi_search_best_action(const Position *p, int depth,
                             SearchResult *result)
{
    Move moves[SHOGI_MAX_MOVES];
    Drop drops[SHOGI_MAX_MOVES];
    SearchContext context = {0};
    int count;
    int alpha = -SEARCH_INFINITY;
    int best = -SEARCH_INFINITY;
    int legal_count = 0;
    SearchResult next_result;

    if (p == NULL || result == NULL || p->side_to_move > 1)
        return 0;
    if (position_in_check(p, p->side_to_move) < 0)
        return 0;
    if (depth < 1)
        depth = 1;
    if (depth > SEARCH_MAX_DEPTH)
        depth = SEARCH_MAX_DEPTH;

    memset(&next_result, 0, sizeof(next_result));
    count = generate_pseudo_legal(p, moves, SHOGI_MAX_MOVES);
    if (count < 0 || count > SHOGI_MAX_MOVES)
        return 0;

    for (int i = 0; i < count; ++i) {
        for (int promote = 0; promote <= 1; ++promote) {
            Position child = *p;
            Move candidate = moves[i];
            int score;

            candidate.promote = (uint8_t)promote;
            if (!position_apply_legal_move(&child, candidate))
                continue;

            ++legal_count;
            score = -search_node(&child, depth - 1,
                                 -SEARCH_INFINITY, -alpha, 1, &context);
            if (score > best) {
                best = score;
                next_result.move = candidate;
                next_result.is_drop = 0;
            }
            if (score > alpha)
                alpha = score;
        }
    }

    count = generate_pseudo_legal_drops(p, drops, SHOGI_MAX_MOVES);
    if (count < 0 || count > SHOGI_MAX_MOVES)
        return 0;

    for (int i = 0; i < count; ++i) {
        Position child = *p;
        int score;

        if (!position_apply_drop_if_king_safe(&child, drops[i]))
            continue;

        ++legal_count;
        score = -search_node(&child, depth - 1,
                             -SEARCH_INFINITY, -alpha, 1, &context);
        if (score > best) {
            best = score;
            next_result.drop = drops[i];
            next_result.is_drop = 1;
        }
        if (score > alpha)
            alpha = score;
    }

    if (legal_count == 0)
        return 0;

    next_result.score = best;
    next_result.nodes = context.nodes;
    next_result.completed_depth = depth;
    *result = next_result;
    return 1;
}
