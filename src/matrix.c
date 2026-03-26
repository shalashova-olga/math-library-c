#include <stdio.h>
#include <stdlib.h>
#include "llmath/matrix.h"

static size_t matrix_index(const Matrix *m, size_t row, size_t col) {
    return row * m->cols + col;
}

llmath_status matrix_create(Matrix *m, size_t rows, size_t cols) {
    if (m == NULL) return LLMATH_ERR_NULL;
    if (rows == 0 || cols == 0) return LLMATH_ERR_SIZE;

    m->data = (double *)calloc(rows * cols, sizeof(double));
    if (m->data == NULL) {
        m->rows = 0;
        m->cols = 0;
        return LLMATH_ERR_ALLOC;
    }

    m->rows = rows;
    m->cols = cols;
    return LLMATH_OK;
}

void matrix_free(Matrix *m) {
    if (m == NULL) return;
    free(m->data);
    m->data = NULL;
    m->rows = 0;
    m->cols = 0;
}

llmath_status matrix_set(Matrix *m, size_t row, size_t col, double value) {
    if (m == NULL || m->data == NULL) return LLMATH_ERR_NULL;
    if (row >= m->rows || col >= m->cols) return LLMATH_ERR_INDEX;

    m->data[matrix_index(m, row, col)] = value;
    return LLMATH_OK;
}

llmath_status matrix_get(const Matrix *m, size_t row, size_t col, double *value) {
    if (m == NULL || m->data == NULL || value == NULL) return LLMATH_ERR_NULL;
    if (row >= m->rows || col >= m->cols) return LLMATH_ERR_INDEX;

    *value = m->data[matrix_index(m, row, col)];
    return LLMATH_OK;
}

llmath_status matrix_add(const Matrix *a, const Matrix *b, Matrix *result) {
    if (a == NULL || b == NULL || result == NULL) return LLMATH_ERR_NULL;
    if (a->data == NULL || b->data == NULL) return LLMATH_ERR_NULL;
    if (a->rows != b->rows || a->cols != b->cols) return LLMATH_ERR_SIZE;

    llmath_status status = matrix_create(result, a->rows, a->cols);
    if (status != LLMATH_OK) return status;

    for (size_t i = 0; i < a->rows * a->cols; i++) {
        result->data[i] = a->data[i] + b->data[i];
    }

    return LLMATH_OK;
}

llmath_status matrix_sub(const Matrix *a, const Matrix *b, Matrix *result) {
    if (a == NULL || b == NULL || result == NULL) return LLMATH_ERR_NULL;
    if (a->data == NULL || b->data == NULL) return LLMATH_ERR_NULL;
    if (a->rows != b->rows || a->cols != b->cols) return LLMATH_ERR_SIZE;

    llmath_status status = matrix_create(result, a->rows, a->cols);
    if (status != LLMATH_OK) return status;

    for (size_t i = 0; i < a->rows * a->cols; i++) {
        result->data[i] = a->data[i] - b->data[i];
    }

    return LLMATH_OK;
}

llmath_status matrix_scalar_mul(const Matrix *m, double scalar, Matrix *result) {
    if (m == NULL || result == NULL) return LLMATH_ERR_NULL;
    if (m->data == NULL) return LLMATH_ERR_NULL;

    llmath_status status = matrix_create(result, m->rows, m->cols);
    if (status != LLMATH_OK) return status;

    for (size_t i = 0; i < m->rows * m->cols; i++) {
        result->data[i] = m->data[i] * scalar;
    }

    return LLMATH_OK;
}

llmath_status matrix_mul(const Matrix *a, const Matrix *b, Matrix *result) {
    if (a == NULL || b == NULL || result == NULL) return LLMATH_ERR_NULL;
    if (a->data == NULL || b->data == NULL) return LLMATH_ERR_NULL;
    if (a->cols != b->rows) return LLMATH_ERR_SIZE;

    llmath_status status = matrix_create(result, a->rows, b->cols);
    if (status != LLMATH_OK) return status;

    for (size_t i = 0; i < a->rows; i++) {
        for (size_t j = 0; j < b->cols; j++) {
            double sum = 0.0;
            for (size_t k = 0; k < a->cols; k++) {
                sum += a->data[matrix_index(a, i, k)] * b->data[matrix_index(b, k, j)];
            }
            result->data[matrix_index(result, i, j)] = sum;
        }
    }

    return LLMATH_OK;
}

llmath_status matrix_transpose(const Matrix *m, Matrix *result) {
    if (m == NULL || result == NULL) return LLMATH_ERR_NULL;
    if (m->data == NULL) return LLMATH_ERR_NULL;

    llmath_status status = matrix_create(result, m->cols, m->rows);
    if (status != LLMATH_OK) return status;

    for (size_t i = 0; i < m->rows; i++) {
        for (size_t j = 0; j < m->cols; j++) {
            result->data[matrix_index(result, j, i)] = m->data[matrix_index(m, i, j)];
        }
    }

    return LLMATH_OK;
}

void matrix_print(const Matrix *m) {
    if (m == NULL || m->data == NULL) {
        printf("Matrix is NULL\n");
        return;
    }

    for (size_t i = 0; i < m->rows; i++) {
        printf("[");
        for (size_t j = 0; j < m->cols; j++) {
            printf("%.2f", m->data[matrix_index(m, i, j)]);
            if (j + 1 < m->cols) printf(", ");
        }
        printf("]\n");
    }
}