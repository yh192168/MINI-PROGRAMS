#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "shogi.h"

static Position repeated_base(void)
{
    Position p;
    memset(&p, 0, sizeof(p));
    p.board[4] = MAKE_PIECE(1, KING);
    p.board[76] = MAKE_PIECE(0, KING);
    p.side_to_move = 0;
    return p;
}

static Position position_at_ply(const Position *base, int ply)
{
    Position p = *base;

    if (ply == 0 || ply % 4 == 0) {
        p.side_to_move = 0;
        return p;
    }

    p.side_to_move = (uint8_t)(ply % 2);
    p.board[10 + ply] = MAKE_PIECE(0, PAWN);
    return p;
}

static void fill_fourfold_history(GameHistory *history, int check_mode)
{
    Position base = repeated_base();

    game_history_init(history);
    for (int ply = 0; ply <= 12; ++ply) {
        Position p = position_at_ply(&base, ply);
        int gave_check = 0;

        if (check_mode == 1)
            gave_check = (ply % 2 == 1); /* Black checks on every move. */
        else if (check_mode == 2)
            gave_check = (ply > 0 && ply % 2 == 0); /* White checks. */
        else if (check_mode == 3)
            gave_check = (ply > 0 && ply != 5 && ply != 6); /* Both sides miss one. */
        else if (check_mode == 4)
            gave_check = (ply > 0); /* Both sides check on every move. */

        assert(game_history_push(history, &p, gave_check) == 1);
        if (ply < 12)
            assert(game_history_result(history) == HISTORY_NONE);
    }
}

static void test_fourfold_repetition_draw(void)
{
    GameHistory history;
    fill_fourfold_history(&history, 0);
    assert(game_history_result(&history) == HISTORY_DRAW);
    game_history_destroy(&history);
}

static void test_black_perpetual_check_loses(void)
{
    GameHistory history;
    fill_fourfold_history(&history, 1);
    assert(game_history_result(&history) == HISTORY_BLACK_LOSES);
    game_history_destroy(&history);
}

static void test_white_perpetual_check_loses(void)
{
    GameHistory history;
    fill_fourfold_history(&history, 2);
    assert(game_history_result(&history) == HISTORY_WHITE_LOSES);
    game_history_destroy(&history);
}

static void test_intermittent_check_is_draw(void)
{
    GameHistory history;
    fill_fourfold_history(&history, 3);
    assert(game_history_result(&history) == HISTORY_DRAW);
    game_history_destroy(&history);
}

static void test_both_sides_continuously_check_is_explicit(void)
{
    GameHistory history;
    fill_fourfold_history(&history, 4);
    assert(game_history_result(&history) == HISTORY_BOTH_PERPETUAL_CHECK);
    game_history_destroy(&history);
}

static void test_position_identity_includes_hands_and_turn(void)
{
    GameHistory history;
    Position p = repeated_base();

    game_history_init(&history);
    for (int i = 0; i < 4; ++i) {
        Position variant = p;
        if (i == 1)
            variant.hand[0][PAWN - PAWN] = 1;
        if (i == 2)
            variant.side_to_move = 1;
        assert(game_history_push(&history, &variant, 0) == 1);
    }
    assert(game_history_result(&history) == HISTORY_NONE);
    game_history_destroy(&history);
}


static Position position_at_ply(const Position *base, int ply)
{
    Position p = *base;

    p.move_number = (uint32_t)(ply + 1);
    if (ply == 0 || ply % 4 == 0) {
        p.side_to_move = 0;
        return p;
    }

    p.side_to_move = (uint8_t)(ply % 2);
    p.board[10 + ply] = MAKE_PIECE(0, PAWN);
    return p;
}

static void test_position_identity_ignores_move_number(void)
{
    GameHistory history;
    Position base = repeated_base();

    game_history_init(&history);
    for (int ply = 0; ply <= 12; ++ply) {
        Position position = position_at_ply(&base, ply);
        assert(game_history_push(&history, &position, 0) == 1);
        if (ply < 12)
            assert(game_history_result(&history) == HISTORY_NONE);
    }
    assert(game_history_result(&history) == HISTORY_DRAW);
    game_history_destroy(&history);
}

static void test_history_grows_and_rejects_invalid_input(void)
{
    GameHistory history;
    Position p = repeated_base();

    game_history_init(&history);
    for (int i = 0; i < 100; ++i) {
        Position variant = p;
        variant.board[10 + (i % 60)] = MAKE_PIECE(0, (i % 14) + 1);
        variant.side_to_move = (uint8_t)(i % 2);
        assert(game_history_push(&history, &variant, i % 2) == 1);
    }
    assert(history.count == 100);
    assert(history.capacity >= history.count);
    assert(game_history_push(&history, NULL, 0) == 0);
    assert(game_history_push(&history, &p, 2) == 0);
    assert(game_history_result(NULL) == -1);
    game_history_destroy(&history);
    assert(history.entries == NULL && history.count == 0);
}

int main(void)
{
    test_fourfold_repetition_draw();
    test_black_perpetual_check_loses();
    test_white_perpetual_check_loses();
    test_intermittent_check_is_draw();
    test_both_sides_continuously_check_is_explicit();
    test_position_identity_includes_hands_and_turn();
    test_position_identity_ignores_move_number();
    test_history_grows_and_rejects_invalid_input();
    puts("History tests passed.");
    return 0;
}
