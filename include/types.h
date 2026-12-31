#ifndef TYPES_H
#define TYPES_H

// Every C++ file of the game saw math.h before its first constant: see sqrtf there.
#ifdef __cplusplus
#include <math.h>
#endif

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
// long is 32 bits under CodeWarrior and 64 on most 64-bit hosts.
#ifdef __MWERKS__
typedef signed long s32;
typedef unsigned long u32;
#else
typedef signed int s32;
typedef unsigned int u32;
#endif
typedef signed long long s64;
typedef unsigned long long u64;

typedef float f32;
typedef double f64;

/* An integer that holds an address, as wide as a pointer: 32 bits on the console. */
#ifdef __MWERKS__
typedef u32 uaddr;
typedef s32 saddr;
#else
#include <stdint.h>
typedef uintptr_t uaddr;
typedef intptr_t saddr;
#endif

typedef volatile u8 vu8;
typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef volatile u64 vu64;
typedef volatile s8 vs8;
typedef volatile s16 vs16;
typedef volatile s32 vs32;
typedef volatile s64 vs64;
typedef volatile f32 vf32;
typedef volatile f64 vf64;

typedef int BOOL;
#define TRUE  1
#define FALSE 0

#ifndef NULL
#ifdef __cplusplus
#define NULL 0
#else
#define NULL ((void *)0)
#endif
#endif

#ifndef _SIZE_T_DEFINED
#define _SIZE_T_DEFINED
#ifndef __SIZE_TYPE__
typedef unsigned long size_t;
#else
typedef __SIZE_TYPE__ size_t;
#endif
#endif

#if !defined(__cplusplus) || __cplusplus < 201103L
#ifndef nullptr
#define nullptr NULL
#endif
#ifndef override
#define override
#endif
#endif

/* CodeWarrior places a variable at a fixed address; elsewhere it is one shared definition. */
#ifdef __MWERKS__
#define AT_ADDRESS(addr) : (addr)
#else
#define AT_ADDRESS(addr) __attribute__((weak))
#endif
#define ATTRIBUTE_ALIGN(num) __attribute__((aligned(num)))
/* CodeWarrior: an aligned parameter gets an aligned home in the frame; its value and how it is passed are unchanged. */
#ifdef __MWERKS__
#define ATTRIBUTE_ALIGN_PARAM(num) __attribute__((aligned(num)))
#else
#define ATTRIBUTE_ALIGN_PARAM(num)
#endif
#define DECL_WEAK __declspec(weak)
/* An inline that other units call through a plain declaration. CodeWarrior emits it as a weak copy at the end of
   its unit, after __sinit, and those calls link to that copy; elsewhere it is the plain definition they link to. */
#ifdef __MWERKS__
#define SHARED_INLINE inline
#else
#define SHARED_INLINE
#endif
/* C++17 dropped the register keyword. */
#ifdef __MWERKS__
#define __REGISTER register
#else
#define __REGISTER
#endif

/* Checks the console's layout at compile time; pointers and vtables are placed otherwise elsewhere. */
#ifdef __MWERKS__
#define LAYOUT_ASSERT(name, cond) typedef char name[(cond) ? 1 : -1]
#else
#define LAYOUT_ASSERT(name, cond)
#endif

#endif
