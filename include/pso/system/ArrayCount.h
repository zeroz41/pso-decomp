#ifndef PSO_SYSTEM_ARRAY_COUNT_H
#define PSO_SYSTEM_ARRAY_COUNT_H

// The number of elements of an array (not a pointer), as an int.
#define ARRAY_COUNT(arr) ((int)(sizeof(arr) / sizeof((arr)[0])))

#endif
