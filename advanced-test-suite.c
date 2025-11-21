#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "matrix.h"
#include "unity.h"

/*
 * Advanced Test Suite for Matrix Library
 * Tests edge cases, boundary conditions, and error handling
 */

void setUp() {}
void tearDown() {}

/*******************************************************************************
 * Edge Case: Single Element (1x1) Matrices
 ******************************************************************************/

void single_element_allocation() {
    matrix_t m;
    TEST_ASSERT_EQUAL_INT32(0, matrix_allocate(&m, 1, 1));
    TEST_ASSERT_TRUE(m.content != NULL);
    TEST_ASSERT_EQUAL_INT32(1, m.rows);
    TEST_ASSERT_EQUAL_INT32(1, m.columns);
    matrix_free(&m);
}

void single_element_identity() {
    matrix_t m;
    matrix_allocate(&m, 1, 1);
    matrix_init_identity(&m);
    TEST_ASSERT_EQUAL_INT32(1, m.content[0][0]);
    matrix_free(&m);
}

void single_element_sum() {
    matrix_t m1, m2, result;
    matrix_allocate(&m1, 1, 1);
    matrix_allocate(&m2, 1, 1);
    m1.content[0][0] = 5;
    m2.content[0][0] = 3;

    TEST_ASSERT_EQUAL_INT32(0, matrix_sum(&m1, &m2, &result));
    TEST_ASSERT_EQUAL_INT32(8, result.content[0][0]);

    matrix_free(&m1);
    matrix_free(&m2);
    matrix_free(&result);
}

void single_element_product() {
    matrix_t m1, m2, result;
    matrix_allocate(&m1, 1, 1);
    matrix_allocate(&m2, 1, 1);
    m1.content[0][0] = 4;
    m2.content[0][0] = 7;

    TEST_ASSERT_EQUAL_INT32(0, matrix_product(&m1, &m2, &result));
    TEST_ASSERT_EQUAL_INT32(28, result.content[0][0]);

    matrix_free(&m1);
    matrix_free(&m2);
    matrix_free(&result);
}

/*******************************************************************************
 * Edge Case: Large Matrices
 ******************************************************************************/

void large_matrix_allocation() {
    matrix_t m;
    int rows = 100, cols = 100;
    TEST_ASSERT_EQUAL_INT32(0, matrix_allocate(&m, rows, cols));
    TEST_ASSERT_EQUAL_INT32(rows, m.rows);
    TEST_ASSERT_EQUAL_INT32(cols, m.columns);
    matrix_free(&m);
}

void large_matrix_initialization() {
    matrix_t m;
    int rows = 50, cols = 50;
    matrix_allocate(&m, rows, cols);
    matrix_init_n(&m, 42);

    /* Check all elements */
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            TEST_ASSERT_EQUAL_INT32(42, m.content[i][j]);
        }
    }
    matrix_free(&m);
}

/*******************************************************************************
 * Edge Case: Rectangular Matrices (non-square)
 ******************************************************************************/

void rectangular_sum() {
    matrix_t m1, m2, result;
    matrix_allocate(&m1, 3, 5);
    matrix_allocate(&m2, 3, 5);
    matrix_init_n(&m1, 1);
    matrix_init_n(&m2, 2);

    TEST_ASSERT_EQUAL_INT32(0, matrix_sum(&m1, &m2, &result));
    TEST_ASSERT_EQUAL_INT32(3, result.rows);
    TEST_ASSERT_EQUAL_INT32(5, result.columns);
    TEST_ASSERT_EQUAL_INT32(3, result.content[0][0]);

    matrix_free(&m1);
    matrix_free(&m2);
    matrix_free(&result);
}

void rectangular_transposition() {
    matrix_t m, result;
    matrix_allocate(&m, 2, 5);

    /* Fill with distinct values */
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 5; j++) {
            m.content[i][j] = i * 5 + j;
        }
    }

    TEST_ASSERT_EQUAL_INT32(0, matrix_transposition(&m, &result));
    TEST_ASSERT_EQUAL_INT32(5, result.rows);
    TEST_ASSERT_EQUAL_INT32(2, result.columns);

    /* Verify transposition */
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 5; j++) {
            TEST_ASSERT_EQUAL_INT32(m.content[i][j], result.content[j][i]);
        }
    }

    matrix_free(&m);
    matrix_free(&result);
}

void rectangular_matrix_product() {
    /* 2x3 * 3x2 = 2x2 */
    matrix_t m1, m2, result;
    matrix_allocate(&m1, 2, 3);
    matrix_allocate(&m2, 3, 2);

    /* m1 = [[1, 2, 3], [4, 5, 6]] */
    m1.content[0][0] = 1; m1.content[0][1] = 2; m1.content[0][2] = 3;
    m1.content[1][0] = 4; m1.content[1][1] = 5; m1.content[1][2] = 6;

    /* m2 = [[7, 8], [9, 10], [11, 12]] */
    m2.content[0][0] = 7;  m2.content[0][1] = 8;
    m2.content[1][0] = 9;  m2.content[1][1] = 10;
    m2.content[2][0] = 11; m2.content[2][1] = 12;

    TEST_ASSERT_EQUAL_INT32(0, matrix_product(&m1, &m2, &result));
    TEST_ASSERT_EQUAL_INT32(2, result.rows);
    TEST_ASSERT_EQUAL_INT32(2, result.columns);

    /* Expected: [[1*7+2*9+3*11, 1*8+2*10+3*12], [4*7+5*9+6*11, 4*8+5*10+6*12]]
     *         = [[58, 64], [139, 154]] */
    TEST_ASSERT_EQUAL_INT32(58, result.content[0][0]);
    TEST_ASSERT_EQUAL_INT32(64, result.content[0][1]);
    TEST_ASSERT_EQUAL_INT32(139, result.content[1][0]);
    TEST_ASSERT_EQUAL_INT32(154, result.content[1][1]);

    matrix_free(&m1);
    matrix_free(&m2);
    matrix_free(&result);
}

/*******************************************************************************
 * Edge Case: Zero Matrices
 ******************************************************************************/

void zero_matrix_operations() {
    matrix_t m1, m2, result;
    matrix_allocate(&m1, 3, 3);
    matrix_allocate(&m2, 3, 3);
    matrix_init_zeros(&m1);
    matrix_init_zeros(&m2);

    TEST_ASSERT_EQUAL_INT32(0, matrix_sum(&m1, &m2, &result));
    TEST_ASSERT_EQUAL_INT32(0, result.content[1][1]);

    matrix_free(&m1);
    matrix_free(&m2);
    matrix_free(&result);
}

void zero_matrix_product() {
    matrix_t m1, m2, result;
    matrix_allocate(&m1, 3, 3);
    matrix_allocate(&m2, 3, 3);
    matrix_init_zeros(&m1);
    matrix_init_n(&m2, 5);

    TEST_ASSERT_EQUAL_INT32(0, matrix_product(&m1, &m2, &result));
    TEST_ASSERT_EQUAL_INT32(0, result.content[0][0]);
    TEST_ASSERT_EQUAL_INT32(0, result.content[2][2]);

    matrix_free(&m1);
    matrix_free(&m2);
    matrix_free(&result);
}

/*******************************************************************************
 * Edge Case: Negative Numbers
 ******************************************************************************/

void negative_number_operations() {
    matrix_t m1, m2, result;
    matrix_allocate(&m1, 2, 2);
    matrix_allocate(&m2, 2, 2);

    m1.content[0][0] = -5;  m1.content[0][1] = 3;
    m1.content[1][0] = 2;   m1.content[1][1] = -7;

    m2.content[0][0] = 4;   m2.content[0][1] = -1;
    m2.content[1][0] = -3;  m2.content[1][1] = 6;

    TEST_ASSERT_EQUAL_INT32(0, matrix_sum(&m1, &m2, &result));
    TEST_ASSERT_EQUAL_INT32(-1, result.content[0][0]);  /* -5 + 4 */
    TEST_ASSERT_EQUAL_INT32(2, result.content[0][1]);   /* 3 + (-1) */

    matrix_free(&m1);
    matrix_free(&m2);
    matrix_free(&result);
}

void negative_scalar_product() {
    matrix_t m, result;
    matrix_allocate(&m, 2, 2);
    m.content[0][0] = 2;  m.content[0][1] = -3;
    m.content[1][0] = 4;  m.content[1][1] = 5;

    TEST_ASSERT_EQUAL_INT32(0, matrix_scalar_product(&m, -2, &result));
    TEST_ASSERT_EQUAL_INT32(-4, result.content[0][0]);   /* 2 * -2 */
    TEST_ASSERT_EQUAL_INT32(6, result.content[0][1]);    /* -3 * -2 */
    TEST_ASSERT_EQUAL_INT32(-8, result.content[1][0]);   /* 4 * -2 */
    TEST_ASSERT_EQUAL_INT32(-10, result.content[1][1]);  /* 5 * -2 */

    matrix_free(&m);
    matrix_free(&result);
}

/*******************************************************************************
 * Edge Case: Identity Matrix Properties
 ******************************************************************************/

void identity_multiplication() {
    matrix_t m, identity, result;
    matrix_allocate(&m, 3, 3);
    matrix_allocate(&identity, 3, 3);

    matrix_init_n(&m, 0);
    m.content[0][0] = 1; m.content[0][1] = 2; m.content[0][2] = 3;
    m.content[1][0] = 4; m.content[1][1] = 5; m.content[1][2] = 6;
    m.content[2][0] = 7; m.content[2][1] = 8; m.content[2][2] = 9;

    matrix_init_identity(&identity);

    TEST_ASSERT_EQUAL_INT32(0, matrix_product(&m, &identity, &result));

    /* M * I should equal M */
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            TEST_ASSERT_EQUAL_INT32(m.content[i][j], result.content[i][j]);
        }
    }

    matrix_free(&m);
    matrix_free(&identity);
    matrix_free(&result);
}

/*******************************************************************************
 * Edge Case: Scalar Product with Zero
 ******************************************************************************/

void scalar_product_zero() {
    matrix_t m, result;
    matrix_allocate(&m, 2, 2);
    matrix_init_n(&m, 42);

    TEST_ASSERT_EQUAL_INT32(0, matrix_scalar_product(&m, 0, &result));
    TEST_ASSERT_EQUAL_INT32(0, result.content[0][0]);
    TEST_ASSERT_EQUAL_INT32(0, result.content[1][1]);

    matrix_free(&m);
    matrix_free(&result);
}

/*******************************************************************************
 * Edge Case: Scalar Product with One
 ******************************************************************************/

void scalar_product_one() {
    matrix_t m, result;
    matrix_allocate(&m, 2, 2);
    m.content[0][0] = 1; m.content[0][1] = 2;
    m.content[1][0] = 3; m.content[1][1] = 4;

    TEST_ASSERT_EQUAL_INT32(0, matrix_scalar_product(&m, 1, &result));

    /* Scalar product by 1 should return equal matrix */
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            TEST_ASSERT_EQUAL_INT32(m.content[i][j], result.content[i][j]);
        }
    }

    matrix_free(&m);
    matrix_free(&result);
}

/*******************************************************************************
 * Edge Case: Double Transposition
 ******************************************************************************/

void double_transposition() {
    matrix_t m, trans1, trans2;
    matrix_allocate(&m, 2, 3);

    m.content[0][0] = 1; m.content[0][1] = 2; m.content[0][2] = 3;
    m.content[1][0] = 4; m.content[1][1] = 5; m.content[1][2] = 6;

    matrix_transposition(&m, &trans1);
    matrix_transposition(&trans1, &trans2);

    /* M^T^T should equal M */
    TEST_ASSERT_EQUAL_INT32(m.rows, trans2.rows);
    TEST_ASSERT_EQUAL_INT32(m.columns, trans2.columns);

    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.columns; j++) {
            TEST_ASSERT_EQUAL_INT32(m.content[i][j], trans2.content[i][j]);
        }
    }

    matrix_free(&m);
    matrix_free(&trans1);
    matrix_free(&trans2);
}

/*******************************************************************************
 * Memory Management: Multiple Allocations and Frees
 ******************************************************************************/

void repeated_allocation_deallocation() {
    for (int iter = 0; iter < 10; iter++) {
        matrix_t m;
        TEST_ASSERT_EQUAL_INT32(0, matrix_allocate(&m, 5, 5));
        matrix_init_n(&m, iter);
        TEST_ASSERT_EQUAL_INT32(iter, m.content[2][2]);
        matrix_free(&m);
    }
}

/*******************************************************************************
 * File I/O: Edge Cases
 ******************************************************************************/

void file_io_single_row() {
    matrix_t m, loaded;
    char *file = "test_single_row.txt";

    matrix_allocate(&m, 1, 5);
    for (int j = 0; j < 5; j++) {
        m.content[0][j] = j * 10;
    }

    TEST_ASSERT_EQUAL_INT32(0, matrix_dump_file(&m, file));
    TEST_ASSERT_EQUAL_INT32(0, matrix_allocate_and_init_file(&loaded, file));

    TEST_ASSERT_EQUAL_INT32(1, loaded.rows);
    TEST_ASSERT_EQUAL_INT32(5, loaded.columns);

    for (int j = 0; j < 5; j++) {
        TEST_ASSERT_EQUAL_INT32(j * 10, loaded.content[0][j]);
    }

    remove(file);
    matrix_free(&m);
    matrix_free(&loaded);
}

void file_io_single_column() {
    matrix_t m, loaded;
    char *file = "test_single_col.txt";

    matrix_allocate(&m, 5, 1);
    for (int i = 0; i < 5; i++) {
        m.content[i][0] = i * 10;
    }

    TEST_ASSERT_EQUAL_INT32(0, matrix_dump_file(&m, file));
    TEST_ASSERT_EQUAL_INT32(0, matrix_allocate_and_init_file(&loaded, file));

    TEST_ASSERT_EQUAL_INT32(5, loaded.rows);
    TEST_ASSERT_EQUAL_INT32(1, loaded.columns);

    for (int i = 0; i < 5; i++) {
        TEST_ASSERT_EQUAL_INT32(i * 10, loaded.content[i][0]);
    }

    remove(file);
    matrix_free(&m);
    matrix_free(&loaded);
}

void file_io_negative_values() {
    matrix_t m, loaded;
    char *file = "test_negative.txt";

    matrix_allocate(&m, 2, 3);
    m.content[0][0] = -100; m.content[0][1] = 50; m.content[0][2] = -1;
    m.content[1][0] = 0;    m.content[1][1] = -99; m.content[1][2] = 1000;

    TEST_ASSERT_EQUAL_INT32(0, matrix_dump_file(&m, file));
    TEST_ASSERT_EQUAL_INT32(0, matrix_allocate_and_init_file(&loaded, file));

    TEST_ASSERT_EQUAL_INT32(-100, loaded.content[0][0]);
    TEST_ASSERT_EQUAL_INT32(-99, loaded.content[1][1]);
    TEST_ASSERT_EQUAL_INT32(1000, loaded.content[1][2]);

    remove(file);
    matrix_free(&m);
    matrix_free(&loaded);
}

/*******************************************************************************
 * Equality: Edge Cases
 ******************************************************************************/

void equality_different_dimensions() {
    matrix_t m1, m2;
    matrix_allocate(&m1, 2, 2);
    matrix_allocate(&m2, 2, 3);
    matrix_init_n(&m1, 5);
    matrix_init_n(&m2, 5);

    TEST_ASSERT_EQUAL_INT32(0, matrix_equal(&m1, &m2));

    matrix_free(&m1);
    matrix_free(&m2);
}

void equality_same_values_different_order() {
    matrix_t m1, m2;
    matrix_allocate(&m1, 2, 2);
    matrix_allocate(&m2, 2, 2);

    m1.content[0][0] = 1; m1.content[0][1] = 2;
    m1.content[1][0] = 3; m1.content[1][1] = 4;

    m2.content[0][0] = 1; m2.content[0][1] = 2;
    m2.content[1][0] = 3; m2.content[1][1] = 5;

    TEST_ASSERT_EQUAL_INT32(0, matrix_equal(&m1, &m2));

    matrix_free(&m1);
    matrix_free(&m2);
}

/*******************************************************************************
 * File Format Relaxation Tests
 ******************************************************************************/

void file_io_variable_spacing() {
    /* Test that file loader handles variable amounts of spaces
     * Uses matrix-samples/variable-spacing.txt with format: "1    2    3\n" */
    matrix_t m;
    TEST_ASSERT_EQUAL_INT32(0, matrix_allocate_and_init_file(&m, "matrix-samples/variable-spacing.txt"));
    TEST_ASSERT_EQUAL_INT32(3, m.rows);
    TEST_ASSERT_EQUAL_INT32(3, m.columns);
    TEST_ASSERT_EQUAL_INT32(1, m.content[0][0]);
    TEST_ASSERT_EQUAL_INT32(2, m.content[0][1]);
    TEST_ASSERT_EQUAL_INT32(3, m.content[0][2]);
    TEST_ASSERT_EQUAL_INT32(5, m.content[1][1]);
    TEST_ASSERT_EQUAL_INT32(9, m.content[2][2]);
    matrix_free(&m);
}

void file_io_empty_lines() {
    /* Test that file loader handles empty lines correctly
     * Uses matrix-samples/with-empty-lines.txt with blank lines between data */
    matrix_t m;
    TEST_ASSERT_EQUAL_INT32(0, matrix_allocate_and_init_file(&m, "matrix-samples/with-empty-lines.txt"));
    TEST_ASSERT_EQUAL_INT32(3, m.rows);
    TEST_ASSERT_EQUAL_INT32(3, m.columns);
    TEST_ASSERT_EQUAL_INT32(1, m.content[0][0]);
    TEST_ASSERT_EQUAL_INT32(4, m.content[1][0]);
    TEST_ASSERT_EQUAL_INT32(7, m.content[2][0]);
    matrix_free(&m);
}

void file_io_tabs_and_spaces() {
    /* Test that file loader handles tabs mixed with spaces
     * Uses matrix-samples/tabs.txt with tab-separated values */
    matrix_t m;
    TEST_ASSERT_EQUAL_INT32(0, matrix_allocate_and_init_file(&m, "matrix-samples/tabs.txt"));
    TEST_ASSERT_EQUAL_INT32(3, m.rows);
    TEST_ASSERT_EQUAL_INT32(3, m.columns);
    TEST_ASSERT_EQUAL_INT32(1, m.content[0][0]);
    TEST_ASSERT_EQUAL_INT32(2, m.content[0][1]);
    TEST_ASSERT_EQUAL_INT32(3, m.content[0][2]);
    matrix_free(&m);
}

void file_io_leading_trailing_whitespace() {
    /* Test that file loader handles mixed whitespace (spaces and tabs)
     * Uses matrix-samples/mixed-whitespace.txt with complex spacing */
    matrix_t m;
    TEST_ASSERT_EQUAL_INT32(0, matrix_allocate_and_init_file(&m, "matrix-samples/mixed-whitespace.txt"));
    TEST_ASSERT_EQUAL_INT32(3, m.rows);
    TEST_ASSERT_EQUAL_INT32(3, m.columns);
    TEST_ASSERT_EQUAL_INT32(1, m.content[0][0]);
    TEST_ASSERT_EQUAL_INT32(2, m.content[0][1]);
    TEST_ASSERT_EQUAL_INT32(3, m.content[0][2]);
    TEST_ASSERT_EQUAL_INT32(9, m.content[2][2]);
    matrix_free(&m);
}

/*******************************************************************************
 * Main Test Runner
 ******************************************************************************/

int main() {
    UNITY_BEGIN();

    /* Single Element Tests */
    RUN_TEST(single_element_allocation);
    RUN_TEST(single_element_identity);
    RUN_TEST(single_element_sum);
    RUN_TEST(single_element_product);

    /* Large Matrix Tests */
    RUN_TEST(large_matrix_allocation);
    RUN_TEST(large_matrix_initialization);

    /* Rectangular Matrix Tests */
    RUN_TEST(rectangular_sum);
    RUN_TEST(rectangular_transposition);
    RUN_TEST(rectangular_matrix_product);

    /* Zero Matrix Tests */
    RUN_TEST(zero_matrix_operations);
    RUN_TEST(zero_matrix_product);

    /* Negative Number Tests */
    RUN_TEST(negative_number_operations);
    RUN_TEST(negative_scalar_product);

    /* Identity Matrix Properties */
    RUN_TEST(identity_multiplication);

    /* Scalar Product Edge Cases */
    RUN_TEST(scalar_product_zero);
    RUN_TEST(scalar_product_one);

    /* Double Transposition */
    RUN_TEST(double_transposition);

    /* Memory Management */
    RUN_TEST(repeated_allocation_deallocation);

    /* File I/O Edge Cases */
    RUN_TEST(file_io_single_row);
    RUN_TEST(file_io_single_column);
    RUN_TEST(file_io_negative_values);

    /* Equality Edge Cases */
    RUN_TEST(equality_different_dimensions);
    RUN_TEST(equality_same_values_different_order);

    /* File Format Relaxation Tests */
    RUN_TEST(file_io_variable_spacing);
    RUN_TEST(file_io_empty_lines);
    RUN_TEST(file_io_tabs_and_spaces);
    RUN_TEST(file_io_leading_trailing_whitespace);

    return UNITY_END();
}
