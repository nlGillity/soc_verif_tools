#ifndef _TESTBOARD_H_
#define _TESTBOARD_H_

#include <inttypes.h>
#include "test.h"

typedef enum : int8_t { TEST_NONE = -1, TEST_PASS, TEST_FAIL } test_res_t;
typedef enum : uint8_t { TEST_RESET, TEST_READ, TEST_WRITE, TEST_NEG } test_type_t;

typedef struct {
    test_res_t (*test)();
    test_res_t result;
} test_field;

void test_run(test_field *field);

typedef struct {
    test_field *tests;
    uint32_t num;
} testboard;

void testboard_reset(testboard *board);
void testboard_run(testboard *board);
uint32_t testboard_count_passed(const testboard *board);
uint32_t testboard_count_failed(const testboard *board);
uint32_t testboard_count_skiped(const testboard *board);

#endif