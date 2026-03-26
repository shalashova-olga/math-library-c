#ifndef LLMATH_COMMON_H
#define LLMATH_COMMON_H

typedef enum {
    LLMATH_OK = 0,
    LLMATH_ERR_NULL = 1,
    LLMATH_ERR_SIZE = 2,
    LLMATH_ERR_ALLOC = 3,
    LLMATH_ERR_INDEX = 4
} llmath_status;

#endif