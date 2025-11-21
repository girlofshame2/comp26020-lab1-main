#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>

#include "matrix.h"
#include "unity.h"

/*
 * Robustness Test Suite for Matrix Library
 * Tests API misuse, error conditions, and edge cases
 */

void setUp() {}
void tearDown() {}

/*******************************************************************************
 * Negative/Zero Dimensions Tests
 ******************************************************************************/

void test_zero_rows_allocation() {
    matrix_t m;
    m.content = NULL;
    /* Allocating with 0 rows should fail or handle gracefully */
    int result = matrix_allocate(&m, 0, 5);
    /* Either returns error or creates valid (but empty) matrix */
    if (result == 0) {
        /* If it succeeded, it should have set rows to 0 */
        TEST_ASSERT_EQUAL_INT32(0, m.rows);
        matrix_free(&m);
    } else {
        /* If it failed, that's also acceptable */
        TEST_ASSERT_TRUE(result != 0);
    }
}

void test_zero_columns_allocation() {
    matrix_t m;
    m.content = NULL;
    int result = matrix_allocate(&m, 5, 0);
    if (result == 0) {
        TEST_ASSERT_EQUAL_INT32(0, m.columns);
        matrix_free(&m);
    } else {
        TEST_ASSERT_TRUE(result != 0);
    }
}

void test_negative_rows_allocation() {
    matrix_t m;
    m.content = NULL;
    /* Should fail with negative dimensions */
    int result = matrix_allocate(&m, -5, 5);
    TEST_ASSERT_NOT_EQUAL(0, result);
}

void test_negative_columns_allocation() {
    matrix_t m;
    m.content = NULL;
    int result = matrix_allocate(&m, 5, -5);
    TEST_ASSERT_NOT_EQUAL(0, result);
}

void test_negative_both_dimensions() {
    matrix_t m;
    m.content = NULL;
    int result = matrix_allocate(&m, -10, -10);
    TEST_ASSERT_NOT_EQUAL(0, result);
}

/*******************************************************************************
 * Operation on Mismatched Dimensions
 ******************************************************************************/

void test_sum_dimension_mismatch_rows() {
    matrix_t m1, m2, result;
    matrix_allocate(&m1, 2, 3);
    matrix_allocate(&m2, 3, 3);

    int status = matrix_sum(&m1, &m2, &result);
    TEST_ASSERT_NOT_EQUAL(0, status);

    matrix_free(&m1);
    matrix_free(&m2);
}

void test_sum_dimension_mismatch_columns() {
    matrix_t m1, m2, result;
    matrix_allocate(&m1, 3, 2);
    matrix_allocate(&m2, 3, 3);

    int status = matrix_sum(&m1, &m2, &result);
    TEST_ASSERT_NOT_EQUAL(0, status);

    matrix_free(&m1);
    matrix_free(&m2);
}

void test_product_incompatible_dimensions() {
    matrix_t m1, m2, result;
    /* 2x3 * 2x3 is invalid (m1.columns must equal m2.rows) */
    matrix_allocate(&m1, 2, 3);
    matrix_allocate(&m2, 2, 3);

    int status = matrix_product(&m1, &m2, &result);
    TEST_ASSERT_NOT_EQUAL(0, status);

    matrix_free(&m1);
    matrix_free(&m2);
}

void test_product_valid_then_check_result_dims() {
    matrix_t m1, m2, result;
    /* 2x3 * 3x4 = 2x4 */
    matrix_allocate(&m1, 2, 3);
    matrix_allocate(&m2, 3, 4);

    TEST_ASSERT_EQUAL_INT32(0, matrix_product(&m1, &m2, &result));
    TEST_ASSERT_EQUAL_INT32(2, result.rows);
    TEST_ASSERT_EQUAL_INT32(4, result.columns);

    matrix_free(&m1);
    matrix_free(&m2);
    matrix_free(&result);
}

/*******************************************************************************
 * File I/O Error Handling
 ******************************************************************************/

void test_load_nonexistent_file() {
    matrix_t m;
    int status = matrix_allocate_and_init_file(&m, "/nonexistent/path/file.txt");
    TEST_ASSERT_NOT_EQUAL(0, status);
}

void test_load_directory_as_file() {
    matrix_t m;
    /* Try to load a directory as if it were a file */
    int status = matrix_allocate_and_init_file(&m, "matrix-samples/");
    TEST_ASSERT_NOT_EQUAL(0, status);
}

void test_dump_to_invalid_path() {
    matrix_t m;
    matrix_allocate(&m, 2, 2);
    matrix_init_n(&m, 5);

    /* Try to dump to a path that doesn't exist */
    int status = matrix_dump_file(&m, "/nonexistent/path/file.txt");
    TEST_ASSERT_NOT_EQUAL(0, status);

    matrix_free(&m);
}

/*******************************************************************************
 * Malformed File Format Tests
 ******************************************************************************/

void test_load_empty_file() {
    matrix_t m;
    char *file = "test_empty.txt";

    FILE *f = fopen(file, "w");
    fclose(f);

    int status = matrix_allocate_and_init_file(&m, file);
    /* Empty file should fail - no valid data */
    TEST_ASSERT_NOT_EQUAL(0, status);

    remove(file);
}

void test_load_file_with_only_spaces() {
    matrix_t m;
    char *file = "test_only_spaces.txt";

    FILE *f = fopen(file, "w");
    fprintf(f, "   \n   \n   \n");
    fclose(f);

    int status = matrix_allocate_and_init_file(&m, file);
    TEST_ASSERT_NOT_EQUAL(0, status);

    remove(file);
}

void test_load_file_with_non_numeric_data() {
    matrix_t m;
    char *file = "test_non_numeric.txt";

    FILE *f = fopen(file, "w");
    fprintf(f, "abc def ghi\n");
    fclose(f);

    int status = matrix_allocate_and_init_file(&m, file);
    TEST_ASSERT_NOT_EQUAL(0, status);

    remove(file);
}

void test_load_file_with_mixed_numeric_non_numeric() {
    matrix_t m;
    char *file = "test_mixed.txt";

    FILE *f = fopen(file, "w");
    fprintf(f, "1 2 abc\n");
    fclose(f);

    int status = matrix_allocate_and_init_file(&m, file);
    /* May fail or may read only first 2 elements - implementation dependent */
    /* At minimum, it should handle gracefully */
    if (status == 0) {
        /* If successful, verify the matrix is valid */
        TEST_ASSERT_TRUE(m.rows > 0);
        TEST_ASSERT_TRUE(m.columns > 0);
        matrix_free(&m);
    }

    remove(file);
}

void test_load_file_with_inconsistent_columns() {
    matrix_t m;
    char *file = "test_inconsistent.txt";

    FILE *f = fopen(file, "w");
    fprintf(f, "1 2 3\n");
    fprintf(f, "4 5\n");  /* Only 2 columns in second row */
    fprintf(f, "6 7 8\n");
    fclose(f);

    int status = matrix_allocate_and_init_file(&m, file);
    /* Based on first row, it expects 3 columns */
    /* Second row has only 2 - should fail on reading the missing element */
    TEST_ASSERT_NOT_EQUAL(0, status);

    remove(file);
}

void test_load_file_with_only_newlines() {
    matrix_t m;
    char *file = "test_only_newlines.txt";

    FILE *f = fopen(file, "w");
    fprintf(f, "\n\n\n");
    fclose(f);

    int status = matrix_allocate_and_init_file(&m, file);
    TEST_ASSERT_NOT_EQUAL(0, status);

    remove(file);
}

/*******************************************************************************
 * Free/Allocation Edge Cases
 ******************************************************************************/

void test_free_null_pointer() {
    matrix_t m;
    m.content = NULL;
    m.rows = 5;
    m.columns = 5;

    /* Should handle gracefully without crash */
    matrix_free(&m);
    TEST_ASSERT_NULL(m.content);
}

void test_multiple_free_calls() {
    matrix_t m;
    matrix_allocate(&m, 2, 2);
    matrix_free(&m);

    /* Second free should handle gracefully */
    matrix_free(&m);
    TEST_ASSERT_NULL(m.content);
}

void test_free_then_allocate_reuse() {
    matrix_t m;

    matrix_allocate(&m, 2, 2);
    matrix_init_n(&m, 5);
    matrix_free(&m);

    /* Reuse same matrix_t struct */
    TEST_ASSERT_EQUAL_INT32(0, matrix_allocate(&m, 3, 3));
    TEST_ASSERT_EQUAL_INT32(3, m.rows);
    TEST_ASSERT_EQUAL_INT32(3, m.columns);

    matrix_free(&m);
}

/*******************************************************************************
 * Uninitialized Matrix Operations
 ******************************************************************************/

void test_free_without_allocate() {
    matrix_t m;
    m.content = NULL;

    /* Should not crash */
    matrix_free(&m);
    TEST_ASSERT_NULL(m.content);
}

void test_operation_on_partially_initialized() {
    matrix_t m;
    m.content = NULL;
    m.rows = 5;
    m.columns = 5;

    matrix_t result;
    /* Trying to use m in operation should fail - not properly allocated */
    int status = matrix_scalar_product(&m, 2, &result);
    /* Should fail because allocation wasn't successful */
    TEST_ASSERT_NOT_EQUAL(0, status);
}

/*******************************************************************************
 * Integer Overflow / Large Value Tests
 ******************************************************************************/

void test_operations_with_large_values() {
    matrix_t m1, m2, result;
    matrix_allocate(&m1, 2, 2);
    matrix_allocate(&m2, 2, 2);

    /* Set large values that could overflow */
    m1.content[0][0] = 1000000;
    m1.content[0][1] = 2000000;
    m1.content[1][0] = 3000000;
    m1.content[1][1] = 4000000;

    m2.content[0][0] = 1000000;
    m2.content[0][1] = 2000000;
    m2.content[1][0] = 3000000;
    m2.content[1][1] = 4000000;

    /* Operations should complete without crashing */
    /* Overflow behavior is undefined but shouldn't crash */
    int status = matrix_sum(&m1, &m2, &result);
    TEST_ASSERT_EQUAL_INT32(0, status);

    matrix_free(&m1);
    matrix_free(&m2);
    matrix_free(&result);
}

void test_scalar_product_overflow() {
    matrix_t m, result;
    matrix_allocate(&m, 2, 2);
    m.content[0][0] = 1000000;
    m.content[0][1] = 1000000;
    m.content[1][0] = 1000000;
    m.content[1][1] = 1000000;

    /* Multiply by large scalar - may overflow but shouldn't crash */
    int status = matrix_scalar_product(&m, 10000, &result);
    TEST_ASSERT_EQUAL_INT32(0, status);

    matrix_free(&m);
    matrix_free(&result);
}

/*******************************************************************************
 * Equality with Edge Cases
 ******************************************************************************/

void test_equal_same_matrix() {
    matrix_t m;
    matrix_allocate(&m, 2, 2);
    matrix_init_n(&m, 5);

    /* Comparing a matrix with itself */
    TEST_ASSERT_EQUAL_INT32(1, matrix_equal(&m, &m));

    matrix_free(&m);
}

void test_equal_with_zero_dimensions() {
    matrix_t m1, m2;
    m1.rows = 0;
    m1.columns = 0;
    m1.content = NULL;

    m2.rows = 0;
    m2.columns = 0;
    m2.content = NULL;

    /* Two empty matrices should be equal */
    TEST_ASSERT_EQUAL_INT32(1, matrix_equal(&m1, &m2));
}

/*******************************************************************************
 * File I/O Round Trip with Edge Cases
 ******************************************************************************/

void test_dump_load_single_large_value() {
    matrix_t m1, m2;
    char *file = "test_large_value.txt";

    matrix_allocate(&m1, 1, 1);
    m1.content[0][0] = 2147483647;  /* Max int32 */

    TEST_ASSERT_EQUAL_INT32(0, matrix_dump_file(&m1, file));
    TEST_ASSERT_EQUAL_INT32(0, matrix_allocate_and_init_file(&m2, file));

    TEST_ASSERT_EQUAL_INT32(m1.content[0][0], m2.content[0][0]);

    remove(file);
    matrix_free(&m1);
    matrix_free(&m2);
}

void test_dump_load_with_negative_values() {
    matrix_t m1, m2;
    char *file = "test_negative_roundtrip.txt";

    matrix_allocate(&m1, 2, 2);
    m1.content[0][0] = -100;
    m1.content[0][1] = -50;
    m1.content[1][0] = 0;
    m1.content[1][1] = -2147483648;  /* Min int32 */

    TEST_ASSERT_EQUAL_INT32(0, matrix_dump_file(&m1, file));
    TEST_ASSERT_EQUAL_INT32(0, matrix_allocate_and_init_file(&m2, file));

    TEST_ASSERT_EQUAL_INT32(-100, m2.content[0][0]);
    TEST_ASSERT_EQUAL_INT32(-50, m2.content[0][1]);
    TEST_ASSERT_EQUAL_INT32(0, m2.content[1][0]);

    remove(file);
    matrix_free(&m1);
    matrix_free(&m2);
}

/*******************************************************************************
 * Main Test Runner
 ******************************************************************************/

int main() {
    UNITY_BEGIN();

    /* Negative/Zero Dimensions */
    RUN_TEST(test_zero_rows_allocation);
    RUN_TEST(test_zero_columns_allocation);
    RUN_TEST(test_negative_rows_allocation);
    RUN_TEST(test_negative_columns_allocation);
    RUN_TEST(test_negative_both_dimensions);

    /* Operation Dimension Mismatches */
    RUN_TEST(test_sum_dimension_mismatch_rows);
    RUN_TEST(test_sum_dimension_mismatch_columns);
    RUN_TEST(test_product_incompatible_dimensions);
    RUN_TEST(test_product_valid_then_check_result_dims);

    /* File I/O Error Handling */
    RUN_TEST(test_load_nonexistent_file);
    RUN_TEST(test_load_directory_as_file);
    RUN_TEST(test_dump_to_invalid_path);

    /* Malformed File Formats */
    RUN_TEST(test_load_empty_file);
    RUN_TEST(test_load_file_with_only_spaces);
    RUN_TEST(test_load_file_with_non_numeric_data);
    RUN_TEST(test_load_file_with_mixed_numeric_non_numeric);
    RUN_TEST(test_load_file_with_inconsistent_columns);
    RUN_TEST(test_load_file_with_only_newlines);

    /* Free/Allocation Edge Cases */
    RUN_TEST(test_free_null_pointer);
    RUN_TEST(test_multiple_free_calls);
    RUN_TEST(test_free_then_allocate_reuse);

    /* Uninitialized Matrix Operations */
    RUN_TEST(test_free_without_allocate);
    RUN_TEST(test_operation_on_partially_initialized);

    /* Large Values */
    RUN_TEST(test_operations_with_large_values);
    RUN_TEST(test_scalar_product_overflow);

    /* Equality Edge Cases */
    RUN_TEST(test_equal_same_matrix);
    RUN_TEST(test_equal_with_zero_dimensions);

    /* File I/O Round Trip */
    RUN_TEST(test_dump_load_single_large_value);
    RUN_TEST(test_dump_load_with_negative_values);

    return UNITY_END();
}
