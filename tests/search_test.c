#include <assert.h>
#include <stdio.h>

#include "shogi.h"

static void apply_search_result(Position *p, const SearchResult *result)
{
    if (result->is_drop)
        assert(position_apply_drop_if_king_safe(p, result->drop) == 1);
    else
        assert(position_apply_legal_move(p, result->move) == 1);
}

int main(void)
{
    Position p;
    SearchResult result;

    position_start(&p);
    assert(shogi_search_best_action(&p, 1, &result) == 1);
    assert(result.completed_depth == 1);
    assert(result.nodes > 0);
    assert(result.is_drop == 0);
    apply_search_result(&p, &result);
    assert(p.side_to_move == 1);

    assert(shogi_search_best_action(&p, 2, &result) == 1);
    assert(result.completed_depth == 2);
    assert(result.nodes > 0);
    apply_search_result(&p, &result);
    assert(p.side_to_move == 0);

    /* Depth requests outside the supported range are safely clamped. */
    assert(shogi_search_best_action(&p, 100, &result) == 1);
    assert(result.completed_depth == 8);

    assert(shogi_search_best_action(NULL, 1, &result) == 0);
    assert(shogi_search_best_action(&p, 1, NULL) == 0);

    puts("Search tests passed.");
    return 0;
}
