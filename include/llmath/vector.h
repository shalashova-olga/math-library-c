#ifndef LLMATH_VECTOR_H
#define LLMATH_VECTOR_H

#include <stddef.h>
#include "common.h"

typedef struct {
    size_t size;
    double *data;
} Vector;

llmath_status vector_create(Vector *v, size_t size);
void vector_free(Vector *v);

llmath_status vector_set(Vector *v, size_t index, double value);
llmath_status vector_get(const Vector *v, size_t index, double *value);

llmath_status vector_add(const Vector *a, const Vector *b, Vector *result);
llmath_status vector_sub(const Vector *a, const Vector *b, Vector *result);
llmath_status vector_scalar_mul(const Vector *v, double scalar, Vector *result);
llmath_status vector_dot(const Vector *a, const Vector *b, double *result);
llmath_status vector_norm(const Vector *v, double *result);

void vector_print(const Vector *v);

#endif