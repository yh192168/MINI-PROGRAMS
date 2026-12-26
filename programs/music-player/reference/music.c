#include "music.h"
unsigned short music_pit_divisor(unsigned hz) {
    if(!hz) return 0;
    return (unsigned short)(1193180u/hz);
}
