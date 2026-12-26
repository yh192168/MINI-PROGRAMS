#ifndef MINI_CONNECT_FOUR_H
#define MINI_CONNECT_FOUR_H
#include <stdint.h>
typedef struct { uint64_t x, o; uint8_t turn; } ConnectFourPosition;
enum { CF_ONGOING=0, CF_X_WINS=1, CF_O_WINS=2, CF_DRAW=3, CF_INVALID=4 };
void cf_start(ConnectFourPosition *p);
int cf_status(const ConnectFourPosition *p);
uint8_t cf_legal_columns(const ConnectFourPosition *p);
int cf_play(ConnectFourPosition *p,unsigned column);
int cf_first_column(const ConnectFourPosition *p); /* 0..6, -1 finished, -2 invalid */
#endif
