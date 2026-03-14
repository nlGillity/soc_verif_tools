#ifndef _TEST_H_
#define _TEST_H_

#include "reg.h"
#include "reg_types.h"
#include <inttypes.h>

// TODO: TEST_WRITE_VALUE 
#define TEST_WRITE_VALUE 0xFFFF

#define EQL(value, expected) ((value) ^ (expected)) ? FAIL : PASS

#define __TYPEDEF_TEST_FN(size) typedef test_res_t (* test ## size ## _fn)(reg ## size ## _t *reg)
#define TYPEDEF_TEST_FN(size)   __TYPEDEF_TEST_FN(size);


/////////////////////////////////////    F U N C S    D E F I N E S   //////////////////////////////////////////////////////

#define __DECLARE_COMP_CONTENT(size) test_res_t reg ## size ## _comp_content(reg ## size ## _t *reg, uint ## size ## _t value);
#define DECLARE_COMP_CONTENT(size) __DECLARE_COMP_CONTENT(size)

#define __DEFINE_COMP_CONTENT(size) inline test_res_t reg ## size ## _comp_content(reg ## size ## _t *reg, uint ## size ## _t value) { \
    return EQL(reg ## size ## _read(reg) & reg->mask, value & reg->mask ); \
}
#define DEFINE_COMP_CONTENT(size) __DEFINE_COMP_CONTENT(size)

// -------------------------------------------------------------------------------------------------------------------------

#define __DECLARE_RESET_TEST(size) test_res_t reg ## size ## _reset_test(reg ## size ## _t *reg);
#define DECLARE_RESET_TEST(size) __DECLARE_RESET_TEST(size)

#define __DEFINE_RESET_TEST(size) test_res_t reg ## size ## _reset_test(reg ## size ## _t *reg) { \
    if (reg->access != W) { \
        test_res_t res = reg ## size ## _comp_content(reg, reg->reset); \
        reg->board.reset = res; \
        return res; \
    } else { \
        reg->board.reset = NONE; \
        return NONE; \
    } \
}
#define DEFINE_RESET_TEST(size) __DEFINE_RESET_TEST(size)

// -------------------------------------------------------------------------------------------------------------------------

#define __DECLARE_READ_TEST(size) test_res_t reg ## size ## _read_test(reg ## size ## _t *reg);
#define DECLARE_READ_TEST(size) __DECLARE_READ_TEST(size)

#define __DEFINE_READ_TEST(size) test_res_t reg ## size ## _read_test(reg ## size ## _t *reg) { \
    if (reg->access == RW) { \
       test_res_t res; \
       reg ## size ## _write(reg, (uint ## size ## _t)TEST_WRITE_VALUE); \
       res = reg ## size ## _comp_content(reg, (uint ## size ## _t)TEST_WRITE_VALUE); \
       reg->board.read = res; \
       return res; \
    } else { \
        reg->board.read = NONE; \
        return NONE; \
    } \
}
#define DEFINE_READ_TEST(size) __DEFINE_READ_TEST(size)

// -------------------------------------------------------------------------------------------------------------------------

#define __DECLARE_WRITE_TEST(size) test_res_t reg ## size ## _write_test(reg ## size ## _t *reg);
#define DECLARE_WRITE_TEST(size) __DECLARE_WRITE_TEST(size)

#define __DEFINE_WRITE_TEST(size) test_res_t reg ## size ## _write_test(reg ## size ## _t *reg) { \
    if (reg->access == RW) { \
        test_res_t res; \
        uint ## size ## _t data = ~(reg ## size ## _read(reg)); \
        reg ## size ## _write(reg, data); \
        res = reg ## size ## _comp_content(reg, data); \
        reg->board.write = res; \
        return res; \
    } else { \
        reg->board.write = NONE; \
        return NONE; \
    } \
}
#define DEFINE_WRITE_TEST(size) __DEFINE_WRITE_TEST(size)

// -------------------------------------------------------------------------------------------------------------------------

#define __DECLARE_NEG_TEST(size) test_res_t reg ## size ## _neg_test(reg ## size ## _t *reg);
#define DECLARE_NEG_TEST(size) __DECLARE_NEG_TEST(size)

#define __DEFINE_NEG_TEST(size) test_res_t reg ## size ## _neg_test(reg ## size ## _t *reg) { \
    if (reg->access == R) { \
        uint ## size ## _t prev_value = reg ## size ## _read(reg); \
        uint ## size ## _t next_value = ~prev_value; \
        reg ## size ## _write(reg, next_value); \
        test_res_t res; \
        res = reg ## size ## _comp_content(reg, prev_value); \
        reg->board.neg = res; \
        return res; \
    } else if (reg->access == W) { \
        uint ## size ## _t prev_value = reg ## size ## _read(reg); \
        reg ## size ## _write(reg, (uint ## size ## _t)TEST_WRITE_VALUE); \
        test_res_t res; \
        res = reg ## size ## _comp_content(reg, prev_value); \
        reg->board.neg = res; \
        return res; \
    } else { \
        reg->board.neg = NONE; \
        return NONE; \
    } \
}
#define DEFINE_NEG_TEST(size) __DEFINE_NEG_TEST(size)

// -------------------------------------------------------------------------------------------------------------------------

#define __DECLARE_AUTO_TEST(size) int reg ## size ## _auto_test(reg ## size ## _t reg[], int num, test ## size ## _fn test);
#define DECLARE_AUTO_TEST(size) __DECLARE_AUTO_TEST(size)

#define __DEFINE_AUTO_TEST(size) int reg ## size ## _auto_test(reg ## size ## _t regs[], int num, test ## size ## _fn test) { \
    int errors = 0; \
    for (; num ; --num) { \
        test_res_t res = test(regs++); \
        if (res != NONE) errors += res; \
    } \
    return errors; \
}
#define DEFINE_AUTO_TEST(size) __DEFINE_AUTO_TEST(size)

// -------------------------------------------------------------------------------------------------------------------------

#define __DECLARE_AUTO_TEST_PIPLINE(size) int reg ## size ## _auto_test_pipline(reg ## size ## _t reg[], int num);
#define DECLARE_AUTO_TEST_PIPLINE(size) __DECLARE_AUTO_TEST_PIPLINE(size)

#define __DEFINE_AUTO_TEST_PIPLINE(size) int reg ## size ## _auto_test_pipline(reg ## size ## _t regs[], int num) { \
    int errors = 0; \
    errors += reg ## size ## _auto_test(regs, num, reg ## size ## _reset_test); \
    errors += reg ## size ## _auto_test(regs, num, reg ## size ## _neg_test); \
    errors += reg ## size ## _auto_test(regs, num, reg ## size ## _read_test); \
    errors += reg ## size ## _auto_test(regs, num, reg ## size ## _write_test); \
    return errors; \
}
#define DEFINE_AUTO_TEST_PIPLINE(size) __DEFINE_AUTO_TEST_PIPLINE(size)
  
//////////////////////////////////    C O D E    G E N E R A T I O N    ///////////////////////////////////////////////////

#define GENERATOR(size) TYPEDEF_TEST_FN(size)      \
                        DECLARE_COMP_CONTENT(size) \
                        DECLARE_RESET_TEST(size)   \
                        DECLARE_READ_TEST(size)    \
                        DECLARE_WRITE_TEST(size)   \
                        DECLARE_NEG_TEST(size)     \
                        DECLARE_AUTO_TEST(size)    \
                        DECLARE_AUTO_TEST_PIPLINE(size)

GENERATE(GENERATOR)

#undef GENERATOR

////////////////////////////////////    ___ G E N E R I C S    ////////////////////////////////////////////////////////////

#define comp_content(reg, value) _Generic(reg, GENERIC_REGPTR_X(comp_content))(reg, value)
#define reset_test(reg) _Generic(reg, GENERIC_REGPTR_X(reset_test))(reg)
#define read_test(reg) _Generic(reg, GENERIC_REGPTR_X(read_test))(reg)
#define write_test(reg) _Generic(reg, GENERIC_REGPTR_X(write_test))(reg)
#define neg_test(reg) _Generic(reg, GENERIC_REGPTR_X(neg_test))(reg)
// #define auto_test(reg, num, func) _Generic(reg, GENERIC_REGPTR_X(auto_test))(reg, num, func)
#define auto_test_pipline(regs, num) _Generic(regs, GENERIC_REGPTR_X(auto_test_pipline))(regs, num)

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#endif