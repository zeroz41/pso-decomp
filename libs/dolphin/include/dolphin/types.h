#ifndef _DOLPHIN_TYPES_H_
#define _DOLPHIN_TYPES_H_

typedef signed   char          s8;
typedef unsigned char          u8;
typedef signed   short int     s16;
typedef unsigned short int     u16;
/* long is 32 bits under CodeWarrior and 64 on most 64-bit hosts. */
#ifdef __MWERKS__
typedef signed   long          s32;
typedef unsigned long          u32;
#else
typedef signed   int           s32;
typedef unsigned int           u32;
#endif
typedef signed   long long int s64;
typedef unsigned long long int u64;

typedef float  f32;
typedef double f64;

/* An integer that holds an address: 32 bits on the console, a pointer's width in a port. */
#ifdef __MWERKS__
typedef u32 uaddr;
typedef s32 saddr;
#else
#include <stdint.h>
typedef uintptr_t uaddr;
typedef intptr_t  saddr;
#endif

typedef volatile u8  vu8;
typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef volatile u64 vu64;
typedef volatile s8  vs8;
typedef volatile s16 vs16;
typedef volatile s32 vs32;
typedef volatile s64 vs64;
typedef volatile f32 vf32;
typedef volatile f64 vf64;

typedef char *Ptr;
#ifdef __MWERKS__
typedef unsigned int uintptr_t;
#endif
typedef unsigned int uint;
#if !defined(__cplusplus) && !defined(nullptr)
#define nullptr 0
#endif

typedef int BOOL;

#define FALSE 0
#define TRUE 1

#ifdef __MWERKS__
#define AT_ADDRESS(addr) : (addr)
#else
#define AT_ADDRESS(addr) __attribute__((weak))
#endif

#define ATTRIBUTE_ALIGN(num) __attribute__((aligned(num)))

#ifdef __MWERKS__
#define __REGISTER register
#else
#define __REGISTER
#endif

#ifdef __MWERKS__
#define INT_MIN -2147483648
#define INT_MAX 2147483647
#else
#include <limits.h>
#endif

#ifndef NULL
#ifndef __cplusplus
#define NULL ((void*)0)
#else
#define NULL 0
#endif
#endif

#ifdef __MWERKS__
#include "libc/stdio.h"
#include "libc/stdarg.h"
#include "libc/string.h"
#include "libc/ctype.h"

#include "libc/math.h"
#else
#include <ctype.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#endif

#endif
