#ifndef __MWERKS__
// The host's C library declares these its own way.
#include <stdio.h>
#else
#ifndef _STDIO_H_
#define _STDIO_H_

#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif

int puts(const char *s);
int printf(const char *, ...);
int sprintf(char *s, const char *format, ...);
int vprintf(const char *format, va_list arg);
int vsprintf(char *s, const char *format, va_list arg);
int sscanf(const char *s, const char *format, ...);

#ifdef __cplusplus
}
#endif

#endif
#endif
