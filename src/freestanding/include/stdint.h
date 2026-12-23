#ifndef MINI_SHOGI_FREESTANDING_STDINT_H
#define MINI_SHOGI_FREESTANDING_STDINT_H

/* Minimal fixed-width integer types for the -m32 freestanding profile.
   These definitions intentionally avoid multilib libc headers. */
typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef signed short int16_t;
typedef unsigned short uint16_t;
typedef signed int int32_t;
typedef unsigned int uint32_t;
typedef signed long long int64_t;
typedef unsigned long long uint64_t;

#define INT8_MAX 127
#define INT8_MIN (-128)
#define UINT8_MAX 255u
#define INT16_MAX 32767
#define UINT16_MAX 65535u
#define INT32_MAX 2147483647
#define INT32_MIN (-2147483647 - 1)
#define UINT32_MAX 4294967295u
#define UINT64_MAX 18446744073709551615ull

#endif
