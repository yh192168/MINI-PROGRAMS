#ifndef MINI_CSV_H
#define MINI_CSV_H
#include <stddef.h>
int csv_parse_record(const char *in,size_t n,char *out,size_t cap,size_t *fields,size_t *used);
#endif
