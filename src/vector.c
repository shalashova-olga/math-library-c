#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "llmath/vector.h"

llmath_status vector_create(Vector *v, size_t size) {
    if (v == NULL) return LLMATH_ERR_NULL;
    if (size == 0) return LLMATH_ERR_SIZE;

    v->data = (double *)calloc(size, sizeof(double));
    if (v->data == NULL) {
        v->size = 0;
        return LLMATH_ERR_ALLOC;
    }

    v->size = size;
    return LLMATH_OK;
}

void vector_free(Vector *v) {
    if (v == NULL) return;
    free(v->data);
    v->data = NULL;
    v->size = 0;
}

llmath_status vector_set(Vector *v, size_t index, double value) {
    if (v == NULL || v->data == NULL) return LLMATH_ERR_NULL;
    if (index >= v->size) return LLMATH_ERR_INDEX;

    v->data[index] = value;
    return LLMATH_OK;
}

llmath_status vector_get(const Vector *v, size_t index, double *value) {
    if (v == NULL || v->data == NULL || value == NULL) return LLMATH_ERR_NULL;
    if (index >= v->size) return LLMATH_ERR_INDEX;

    *value = v->data[index];
    return LLMATH_OK;
}

llmath_status vector_add(const Vector *a, const Vector *b, Vector *result) {
    if (a == NULL || b == NULL || result == NULL) return LLMATH_ERR_NULL;
    if (a->data == NULL || b->data == NULL) return LLMATH_ERR_NULL;
    if (a->size != b->size) return LLMATH_ERR_SIZE;

    llmath_status status = vector_create(result, a->size);
    if (status != LLMATH_OK) return status;

    for (size_t i = 0; i < a->size; i++) {
        result->data[i] = a->data[i] + b->data[i];
    }

    return LLMATH_OK;
}

llmath_status vector_sub(const Vector *a, const Vector *b, Vector *result) {
    if (a == NULL || b == NULL || result == NULL) return LLMATH_ERR_NULL;
    if (a->data == NULL || b->data == NULL) return LLMATH_ERR_NULL;
    if (a->size != b->size) return LLMATH_ERR_SIZE;

    llmath_status status = vector_create(result, a->size);
    if (status != LLMATH_OK) return status;

    for (size_t i = 0; i < a->size; i++) {
        result->data[i] = a->data[i] - b->data[i];
    }

    return LLMATH_OK;
}

llmath_status vector_scalar_mul(const Vector *v, double scalar, Vector *result) {
    if (v == NULL || result == NULL) return LLMATH_ERR_NULL;
    if (v->data == NULL) return LLMATH_ERR_NULL;

    llmath_status status = vector_create(result, v->size);
    if (status != LLMATH_OK) return status;

    for (size_t i = 0; i < v->size; i++) {
        result->data[i] = v->data[i] * scalar;
    }

    return LLMATH_OK;
}

llmath_status vector_dot(const Vector *a, const Vector *b, double *result) {
    if (a == NULL || b == NULL || result == NULL) return LLMATH_ERR_NULL;
    if (a->data == NULL || b->data == NULL) return LLMATH_ERR_NULL;
    if (a->size != b->size) return LLMATH_ERR_SIZE;

    *result = 0.0;
    for (size_t i = 0; i < a->size; i++) {
        *result += a->data[i] * b->data[i];
    }

    return LLMATH_OK;
}

llmath_status vector_norm(const Vector *v, double *result) {
    if (v == NULL || result == NULL) return LLMATH_ERR_NULL;
    if (v->data == NULL) return LLMATH_ERR_NULL;

    double sum = 0.0;
    for (size_t i = 0; i < v->size; i++) {
        sum += v->data[i] * v->data[i];
    }

    *result = sqrt(sum);
    return LLMATH_OK;
}

void vector_print(const Vector *v) {
    if (v == NULL || v->data == NULL) {
        printf("Vector is NULL\n");
        return;
    }

    printf("[");
    for (size_t i = 0; i < v->size; i++) {
        printf("%.2f", v->data[i]);
        if (i + 1 < v->size) printf(", ");
    }
    printf("]\n");
}