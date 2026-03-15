#include "testboard.h"

void testboard_update(testboard *board, test_type_t type, test_res_t res) {
    switch (type) {
        case TEST_RESET:
            board->reset = res;
            break;

        case TEST_READ:
            board->read = res;
            break;

        case TEST_WRITE:
            board->write = res;
            break;

        case TEST_NEG:
            board->neg = res;
            break;
    
        default:
            break;
    }
}