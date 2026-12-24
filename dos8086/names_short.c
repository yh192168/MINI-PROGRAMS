int _start(void) {
    volatile unsigned int a = 37;
    volatile unsigned int b = 52;
    volatile unsigned int c = a + b;
    return (int)c;
}
