/* Tiny string builders (avoids pulling printf into the firmware). */
#ifndef UTIL_H
#define UTIL_H
#include <stdint.h>

static inline char *s_put(char *p, const char *s) { while (*s) *p++ = *s++; *p = 0; return p; }
static inline char *s_chr(char *p, char c) { *p++ = c; *p = 0; return p; }
static inline char *s_2d(char *p, unsigned v)
{
    *p++ = (char)('0' + (v / 10) % 10); *p++ = (char)('0' + v % 10); *p = 0; return p;
}
static inline char *s_int(char *p, int32_t v)
{
    char t[12]; int n = 0;
    uint32_t u = v < 0 ? (uint32_t)(-(int64_t)v) : (uint32_t)v;
    if (v < 0) *p++ = '-';
    do { t[n++] = (char)('0' + u % 10); u /= 10; } while (u);
    while (n) *p++ = t[--n];
    *p = 0; return p;
}
#endif
