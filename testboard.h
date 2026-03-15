#ifndef _TESTBOARD_H_
#define _TESTBOARD_H_

#include <inttypes.h>

typedef enum : int8_t { TEST_NONE = -1, TEST_PASS, TEST_FAIL } test_res_t;
typedef enum : uint8_t { TEST_RESET, TEST_READ, TEST_WRITE, TEST_NEG } test_type_t;

typedef struct {
    test_res_t reset;
    test_res_t read;
    test_res_t write;
    test_res_t neg; 
} testboard;

void testboard_update(testboard *board, test_type_t type, test_res_t res);

#endif