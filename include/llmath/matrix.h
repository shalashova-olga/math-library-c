#ifndef LLMATH_MATRIX_H
#define LLMATH_MATRIX_H

#include <stddef.h>
#include "common.h"

typedef struct {
    size_t rows;
    size_t cols;
    double *data;
} Matrix;

llmath_status matrix_create(Matrix *m, size_t rows, size_t cols);
void matrix_free(Matrix *m);

llmath_status matrix_set(Matrix *m, size_t row, size_t col, double value);
llmath_status matrix_get(const Matrix *m, size_t row, size_t col, double *value);

llmath_status matrix_add(const Matrix *a, const Matrix *b, Matrix *result);
llmath_status matrix_sub(const Matrix *a, const Matrix *b, Matrix *result);
llmath_status matrix_scalar_mul(const Matrix *m, double scalar, Matrix *result);
llmath_status matrix_mul(const Matrix *a, const Matrix *b, Matrix *result);
llmath_status matrix_transpose(const Matrix *m, Matrix *result);

void matrix_print(const Matrix *m);

#endif