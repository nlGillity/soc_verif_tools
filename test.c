#include "reg.h"
#include "test.h"

#define GENERATOR(size) DEFINE_COMP_CONTENT(size) \
                        DEFINE_RESET_TEST(size)   \
                        DEFINE_READ_TEST(size)    \
                        DEFINE_WRITE_TEST(size)   \
                        DEFINE_NEG_TEST(size)     \
                        DEFINE_AUTO_TEST(size)    \
                        DEFINE_AUTO_TEST_PIPLINE(size)

GENERATE(GENERATOR)

#undef GENERATOR