#include <stdio.h>
#include <math.h>
#include "llmath/vector.h"
#include "llmath/matrix.h"

#define ASSERT(cond, msg) \
    do { \
        if (cond) printf("[OK] %s\n", msg); \
        else printf("[FAIL] %s\n", msg); \
    } while (0)

static void test_vector_add(void) {
    Vector a, b, c;
    vector_create(&a, 3);
    vector_create(&b, 3);

    vector_set(&a, 0, 1);
    vector_set(&a, 1, 2);
    vector_set(&a, 2, 3);

    vector_set(&b, 0, 4);
    vector_set(&b, 1, 5);
    vector_set(&b, 2, 6);

    llmath_status status = vector_add(&a, &b, &c);
    ASSERT(status == LLMATH_OK, "vector_add status");

    double x0, x1, x2;
    vector_get(&c, 0, &x0);
    vector_get(&c, 1, &x1);
    vector_get(&c, 2, &x2);

    ASSERT(x0 == 5 && x1 == 7 && x2 == 9, "vector_add values");

    vector_free(&a);
    vector_free(&b);
    vector_free(&c);
}

static void test_vector_dot(void) {
    Vector a, b;
    vector_create(&a, 3);
    vector_create(&b, 3);

    vector_set(&a, 0, 1);
    vector_set(&a, 1, 2);
    vector_set(&a, 2, 3);

    vector_set(&b, 0, 4);
    vector_set(&b, 1, 5);
    vector_set(&b, 2, 6);

    double result = 0.0;
    llmath_status status = vector_dot(&a, &b, &result);

    ASSERT(status == LLMATH_OK, "vector_dot status");
    ASSERT(result == 32.0, "vector_dot value");

    vector_free(&a);
    vector_free(&b);
}

static void test_vector_norm(void) {
    Vector v;
    vector_create(&v, 2);

    vector_set(&v, 0, 3);
    vector_set(&v, 1, 4);

    double result = 0.0;
    llmath_status status = vector_norm(&v, &result);

    ASSERT(status == LLMATH_OK, "vector_norm status");
    ASSERT(fabs(result - 5.0) < 1e-9, "vector_norm value");

    vector_free(&v);
}

static void test_matrix_add(void) {
    Matrix a, b, c;
    matrix_create(&a, 2, 2);
    matrix_create(&b, 2, 2);

    matrix_set(&a, 0, 0, 1);
    matrix_set(&a, 0, 1, 2);
    matrix_set(&a, 1, 0, 3);
    matrix_set(&a, 1, 1, 4);

    matrix_set(&b, 0, 0, 5);
    matrix_set(&b, 0, 1, 6);
    matrix_set(&b, 1, 0, 7);
    matrix_set(&b, 1, 1, 8);

    llmath_status status = matrix_add(&a, &b, &c);
    ASSERT(status == LLMATH_OK, "matrix_add status");

    double x;
    matrix_get(&c, 1, 1, &x);
    ASSERT(x == 12.0, "matrix_add value");

    matrix_free(&a);
    matrix_free(&b);
    matrix_free(&c);
}

static void test_matrix_mul(void) {
    Matrix a, b, c;
    matrix_create(&a, 2, 3);
    matrix_create(&b, 3, 2);

    matrix_set(&a, 0, 0, 1);
    matrix_set(&a, 0, 1, 2);
    matrix_set(&a, 0, 2, 3);
    matrix_set(&a, 1, 0, 4);
    matrix_set(&a, 1, 1, 5);
    matrix_set(&a, 1, 2, 6);

    matrix_set(&b, 0, 0, 7);
    matrix_set(&b, 0, 1, 8);
    matrix_set(&b, 1, 0, 9);
    matrix_set(&b, 1, 1, 10);
    matrix_set(&b, 2, 0, 11);
    matrix_set(&b, 2, 1, 12);

    llmath_status status = matrix_mul(&a, &b, &c);
    ASSERT(status == LLMATH_OK, "matrix_mul status");

    double x;
    matrix_get(&c, 0, 0, &x);
    ASSERT(x == 58.0, "matrix_mul value (0,0)");

    matrix_free(&a);
    matrix_free(&b);
    matrix_free(&c);
}

static void test_matrix_transpose(void) {
    Matrix a, t;
    matrix_create(&a, 2, 3);

    matrix_set(&a, 0, 0, 1);
    matrix_set(&a, 0, 1, 2);
    matrix_set(&a, 0, 2, 3);
    matrix_set(&a, 1, 0, 4);
    matrix_set(&a, 1, 1, 5);
    matrix_set(&a, 1, 2, 6);

    llmath_status status = matrix_transpose(&a, &t);
    ASSERT(status == LLMATH_OK, "matrix_transpose status");

    double x;
    matrix_get(&t, 2, 1, &x);
    ASSERT(x == 6.0, "matrix_transpose value");

    matrix_free(&a);
    matrix_free(&t);
}

static void test_vector_size_error(void) {
    Vector a, b, c;
    vector_create(&a, 2);
    vector_create(&b, 3);

    llmath_status status = vector_add(&a, &b, &c);
    ASSERT(status == LLMATH_ERR_SIZE, "vector_add size mismatch");

    vector_free(&a);
    vector_free(&b);
}

static void test_matrix_size_error(void) {
    Matrix a, b, c;
    matrix_create(&a, 2, 3);
    matrix_create(&b, 2, 2);

    llmath_status status = matrix_mul(&a, &b, &c);
    ASSERT(status == LLMATH_ERR_SIZE, "matrix_mul size mismatch");

    matrix_free(&a);
    matrix_free(&b);
}

static void test_vector_scalar_mul(void) {
    Vector a, b;
    vector_create(&a, 3);

    vector_set(&a, 0, 1);
    vector_set(&a, 1, -2);
    vector_set(&a, 2, 3);

    llmath_status status = vector_scalar_mul(&a, 2.0, &b);
    ASSERT(status == LLMATH_OK, "vector_scalar_mul status");

    double x0, x1, x2;
    vector_get(&b, 0, &x0);
    vector_get(&b, 1, &x1);
    vector_get(&b, 2, &x2);

    ASSERT(x0 == 2.0 && x1 == -4.0 && x2 == 6.0, "vector_scalar_mul values");

    vector_free(&a);
    vector_free(&b);
}

static void test_matrix_scalar_mul(void) {
    Matrix a, b;
    matrix_create(&a, 2, 2);

    matrix_set(&a, 0, 0, 1);
    matrix_set(&a, 0, 1, 2);
    matrix_set(&a, 1, 0, 3);
    matrix_set(&a, 1, 1, 4);

    llmath_status status = matrix_scalar_mul(&a, 3.0, &b);
    ASSERT(status == LLMATH_OK, "matrix_scalar_mul status");

    double x;
    matrix_get(&b, 1, 1, &x);
    ASSERT(x == 12.0, "matrix_scalar_mul value");

    matrix_free(&a);
    matrix_free(&b);
}



int main(void) {
    test_vector_add();
    test_vector_dot();
    test_vector_norm();
    test_vector_scalar_mul();
    test_vector_size_error();

    test_matrix_add();
    test_matrix_mul();
    test_matrix_transpose();
    test_matrix_scalar_mul();
    test_matrix_size_error();

    return 0;
}