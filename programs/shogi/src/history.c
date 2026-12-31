#include "shogi.h"

#include <stdint.h>
#ifndef MINI_SHOGI_FIXED_HISTORY
#include <stdlib.h>
#endif

static int same_position(const Position *a, const Position *b)
{
    if (a->side_to_move != b->side_to_move)
        return 0;

    for (int square = 0; square < SHOGI_SQUARES; ++square)
        if (a->board[square] != b->board[square])
            return 0;

    for (int side = 0; side < 2; ++side)
        for (int kind = 0; kind < SHOGI_HAND_TYPES; ++kind)
            if (a->hand[side][kind] != b->hand[side][kind])
                return 0;

    return 1;
}

#ifdef MINI_SHOGI_FIXED_HISTORY
#ifndef MINI_SHOGI_HISTORY_CAPACITY
#define MINI_SHOGI_HISTORY_CAPACITY 65536u
#endif
/* Zero-initialized BSS: it increases runtime memory, not the executable file. */
static HistoryEntry fixed_history[MINI_SHOGI_HISTORY_CAPACITY];

void game_history_init(GameHistory *history)
{
    if (history == NULL)
        return;
    history->entries = fixed_history;
    history->count = 0;
    history->capacity = MINI_SHOGI_HISTORY_CAPACITY;
}

void game_history_destroy(GameHistory *history)
{
    if (history == NULL)
        return;
    history->entries = NULL;
    history->count = 0;
    history->capacity = 0;
}

int game_history_push(GameHistory *history, const Position *position,
                      int gave_check)
{
    if (history == NULL || position == NULL ||
        history->entries != fixed_history ||
        history->count > history->capacity ||
        (gave_check != 0 && gave_check != 1) ||
        history->count == history->capacity)
        return 0;

    history->entries[history->count].position = *position;
    history->entries[history->count].gave_check = (uint8_t)gave_check;
    ++history->count;
    return 1;
}
#else
void game_history_init(GameHistory *history)
{
    if (history == NULL)
        return;
    history->entries = NULL;
    history->count = 0;
    history->capacity = 0;
}

void game_history_destroy(GameHistory *history)
{
    if (history == NULL)
        return;
    free(history->entries);
    history->entries = NULL;
    history->count = 0;
    history->capacity = 0;
}

int game_history_push(GameHistory *history, const Position *position,
                      int gave_check)
{
    HistoryEntry *grown;
    size_t new_capacity;

    if (history == NULL || position == NULL ||
        history->count > history->capacity ||
        (history->capacity != 0 && history->entries == NULL) ||
        position->side_to_move > 1 ||
        (gave_check != 0 && gave_check != 1))
        return 0;

    if (history->count == history->capacity) {
        new_capacity = history->capacity == 0 ? 16 : history->capacity * 2;
        if (new_capacity < history->capacity ||
            new_capacity > SIZE_MAX / sizeof(*history->entries))
            return 0;

        grown = realloc(history->entries,
                        new_capacity * sizeof(*history->entries));
        if (grown == NULL)
            return 0;

        history->entries = grown;
        history->capacity = new_capacity;
    }

    history->entries[history->count].position = *position;
    history->entries[history->count].gave_check = (uint8_t)gave_check;
    ++history->count;
    return 1;
}
#endif

int game_history_result(const GameHistory *history)
{
    const Position *latest;
    size_t first = 0;
    int occurrences = 0;
    int black_moves = 0;
    int white_moves = 0;
    int black_always_checked = 1;
    int white_always_checked = 1;

    if (history == NULL ||
        history->count > history->capacity ||
        (history->count != 0 && history->entries == NULL))
        return -1;
    if (history->count < 4)
        return HISTORY_NONE;

    latest = &history->entries[history->count - 1].position;

    /* Find the four most recent occurrences of the current position. */
    for (size_t i = history->count; i > 0; --i) {
        if (same_position(&history->entries[i - 1].position, latest)) {
            ++occurrences;
            if (occurrences == 4) {
                first = i - 1;
                break;
            }
        }
    }
    if (occurrences < 4)
        return HISTORY_NONE;

    /*
     * Entry i records whether the move from entry i-1 gave check.
     * The mover is the side that was to move in entry i-1.
     */
    for (size_t i = first + 1; i < history->count; ++i) {
        int mover = history->entries[i - 1].position.side_to_move;
        int gave_check = history->entries[i].gave_check;

        if (mover == 0) {
            ++black_moves;
            if (!gave_check)
                black_always_checked = 0;
        } else {
            ++white_moves;
            if (!gave_check)
                white_always_checked = 0;
        }
    }

    if (black_moves == 0 || white_moves == 0)
        return -1;

    if (black_always_checked && white_always_checked)
        return HISTORY_BOTH_PERPETUAL_CHECK;
    if (black_always_checked)
        return HISTORY_BLACK_LOSES;
    if (white_always_checked)
        return HISTORY_WHITE_LOSES;
    return HISTORY_DRAW;
}
