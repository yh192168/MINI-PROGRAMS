#include "shogi.h"

#define INPUT_CAPACITY 8192
#define READ_CAPACITY 256

static Position current_position;
static int position_valid = 1;

static long linux_read(void *buffer, unsigned long length)
{
    long result;

    __asm__ volatile (
        "syscall"
        : "=a"(result)
        : "0"(0L), "D"(0L), "S"(buffer), "d"(length)
        : "rcx", "r11", "memory"
    );
    return result;
}

static long linux_write(const void *buffer, unsigned long length)
{
    long result;

    __asm__ volatile (
        "syscall"
        : "=a"(result)
        : "0"(1L), "D"(1L), "S"(buffer), "d"(length)
        : "rcx", "r11", "memory"
    );
    return result;
}

static void write_all(const char *text, unsigned long length)
{
    while (length != 0) {
        long written = linux_write(text, length);
        if (written <= 0)
            return;
        text += written;
        length -= (unsigned long)written;
    }
}

static unsigned long text_length(const char *text)
{
    unsigned long length = 0;

    while (text[length] != '\0')
        ++length;
    return length;
}

static void write_line(const char *text)
{
    write_all(text, text_length(text));
    write_all("\n", 1);
}

static int text_equal(const char *left, const char *right)
{
    while (*left != '\0' && *left == *right) {
        ++left;
        ++right;
    }
    return *left == '\0' && *right == '\0';
}

static char *next_token(char **cursor)
{
    char *start;

    while (**cursor == ' ' || **cursor == '\t' ||
           **cursor == '\r' || **cursor == '\n')
        ++*cursor;
    if (**cursor == '\0')
        return 0;

    start = *cursor;
    while (**cursor != '\0' && **cursor != ' ' && **cursor != '\t' &&
           **cursor != '\r' && **cursor != '\n')
        ++*cursor;
    if (**cursor != '\0') {
        **cursor = '\0';
        ++*cursor;
    }
    return start;
}

static int select_first_legal_action(const Position *position, char out[8])
{
    Move moves[SHOGI_MAX_MOVES];
    Drop drops[SHOGI_MAX_MOVES];
    int count;

    if (position == 0 || position->side_to_move > 1)
        return 0;

    count = generate_pseudo_legal(position, moves, SHOGI_MAX_MOVES);
    if (count < 0 || count > SHOGI_MAX_MOVES)
        return 0;

    for (int i = 0; i < count; ++i) {
        Position next = *position;
        Move candidate = moves[i];

        candidate.promote = 0;
        if (position_apply_legal_move(&next, candidate))
            return format_usi_move(candidate, out);

        next = *position;
        candidate.promote = 1;
        if (position_apply_legal_move(&next, candidate))
            return format_usi_move(candidate, out);
    }

    count = generate_pseudo_legal_drops(position, drops, SHOGI_MAX_MOVES);
    if (count < 0 || count > SHOGI_MAX_MOVES)
        return 0;

    for (int i = 0; i < count; ++i) {
        Position next = *position;
        if (position_apply_drop_if_king_safe(&next, drops[i]))
            return format_usi_drop(drops[i], out);
    }

    return 0;
}

static int apply_position_line(char *cursor)
{
    Position next;
    char *token = next_token(&cursor);

    if (token == 0 || !text_equal(token, "startpos"))
        return 0;

    position_start(&next);
    token = next_token(&cursor);
    if (token != 0) {
        if (!text_equal(token, "moves"))
            return 0;
        while ((token = next_token(&cursor)) != 0)
            if (!position_apply_usi_move(&next, token))
                return 0;
    }

    current_position = next;
    return 1;
}

static void send_bestmove(void)
{
    char move[8] = "resign";

    if (position_valid && select_first_legal_action(&current_position, move)) {
        write_all("bestmove ", 9);
        write_all(move, text_length(move));
        write_all("\n", 1);
    } else {
        write_line("bestmove resign");
    }
}

static void process_line(char *line)
{
    char *cursor = line;
    char *command = next_token(&cursor);

    if (command == 0)
        return;

    if (text_equal(command, "usi")) {
        write_line("id name MINI-SHOGI");
        write_line("id author YH192-Studio");
        write_line("usiok");
    } else if (text_equal(command, "isready")) {
        write_line("readyok");
    } else if (text_equal(command, "usinewgame")) {
        position_start(&current_position);
        position_valid = 1;
    } else if (text_equal(command, "position")) {
        position_valid = apply_position_line(cursor);
        if (!position_valid)
            write_line("info string invalid position");
    } else if (text_equal(command, "go")) {
        char *option = next_token(&cursor);
        if (option != 0 && text_equal(option, "mate")) {
            write_line("checkmate notimplemented");
        } else {
            send_bestmove();
        }
    } else if (text_equal(command, "quit")) {
        /* The caller notices this command through the global exit flag. */
        position_valid = -1;
    }
}

/* Minimal freestanding implementations for compiler-generated structure copies. */
void *memcpy(void *destination, const void *source, size_t length)
{
    unsigned char *out = (unsigned char *)destination;
    const unsigned char *in = (const unsigned char *)source;

    for (size_t i = 0; i < length; ++i)
        out[i] = in[i];
    return destination;
}

void *memset(void *destination, int value, size_t length)
{
    unsigned char *out = (unsigned char *)destination;

    for (size_t i = 0; i < length; ++i)
        out[i] = (unsigned char)value;
    return destination;
}

int memcmp(const void *left, const void *right, size_t length)
{
    const unsigned char *a = (const unsigned char *)left;
    const unsigned char *b = (const unsigned char *)right;

    for (size_t i = 0; i < length; ++i)
        if (a[i] != b[i])
            return a[i] < b[i] ? -1 : 1;
    return 0;
}

int tiny_linux_main(void)
{
    char input[READ_CAPACITY];
    char line[INPUT_CAPACITY];
    unsigned long line_length = 0;
    int overflow = 0;

    position_start(&current_position);

    for (;;) {
        long count = linux_read(input, sizeof(input));
        if (count <= 0)
            break;

        for (long i = 0; i < count; ++i) {
            char value = input[i];

            if (value == '\n') {
                if (!overflow) {
                    line[line_length] = '\0';
                    process_line(line);
                }
                line_length = 0;
                overflow = 0;
                if (position_valid == -1)
                    return 0;
            } else if (value != '\r') {
                if (line_length + 1 < INPUT_CAPACITY)
                    line[line_length++] = value;
                else
                    overflow = 1;
            }
        }
    }
    return 0;
}
