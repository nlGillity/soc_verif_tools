#include "testboard.h"

void test_run(test_field *field) {
    field->result = field->test();
}

void testboard_reset(testboard *board) {
    for (int i = 0; i < board->num; ++i)
        board->tests[i].result = TEST_NONE;
}

void testboard_run(testboard *board) {
    for (int i = 0; i < board->num; ++i)
        test_run(&board->tests[i]);
}

uint32_t testboard_count_passed(const testboard *board) {
    uint32_t count;
    for (int i = 0; i < board->num; ++i)
        count += board->tests[i].result == TEST_PASS ? 1 : 0;
    return count;
}

uint32_t testboard_count_failed(const testboard *board) {
    uint32_t count;
    for (int i = 0; i < board->num; ++i)
        count += board->tests[i].result == TEST_FAIL ? 1 : 0;
    return count;
}

uint32_t testboard_count_skiped(const testboard *board) {
    uint32_t count;
    for (int i = 0; i < board->num; ++i)
        count += board->tests[i].result == TEST_NONE ? 1 : 0;
    return count;
}