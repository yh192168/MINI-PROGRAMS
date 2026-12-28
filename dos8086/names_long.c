int _start(void) {
    volatile unsigned int source_square = 37;
    volatile unsigned int target_square = 52;
    volatile unsigned int resulting_square = source_square + target_square;
    return (int)resulting_square;
}
