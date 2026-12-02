#ifndef ARRAYCOUNT_H
#define ARRAYCOUNT_H

// The number of elements of an array (not a pointer), as an int.
#define ARRAY_COUNT(arr) ((int)(sizeof(arr) / sizeof((arr)[0])))

#endif
