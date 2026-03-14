#ifndef _REG_H_
#define _REG_H_

#include <inttypes.h>
#include "reg_types.h"

typedef enum : uint8_t { APPLY, RESTORE } side_effect_t;
typedef void (*side_effect_fn)(side_effect_t action);

typedef enum : int8_t { NONE = -1, PASS, FAIL } test_res_t;
typedef struct {
    test_res_t reset;
    test_res_t read;
    test_res_t write;
    test_res_t neg; 
} test_board;

typedef enum : uint8_t { W, R, RW } reg_access_t;

// ------------------------------------------------------------------------------------------------------------------------

#define __REG(size) struct reg##size { \
    side_effect_fn read_handler; \
    side_effect_fn write_handler; \
    test_board board; \
    volatile uint ## size ## _t *const address; \
    const uint ## size ## _t reset; \
    const uint ## size ## _t mask; \
    const reg_access_t access; \
}
#define REG(size) __REG(size)

#define __TYPEDEF_REG_T(size) typedef REG(size) reg ## size ## _t
#define TYPEDEF_REG_T(size)   __TYPEDEF_REG_T(size);

// Template example: reg_t(32) my_reg;

#define __reg_t(size) reg ## size ## _t
#define reg_t(size)   __reg_t(size)

// ------------------------------------------------------------------------------------------------------------------------

/*
    Read register value (taking into account side effects)
*/

#define __DECLARE_REG_READ(size) uint ## size ## _t reg ## size ## _read(const reg ## size ## _t *reg);
#define DECLARE_REG_READ(size) __DECLARE_REG_READ(size)

#define __DEFINE_REG_READ(size) uint ## size ## _t reg ## size ## _read(const reg ## size ## _t *reg) { \
    uint ## size ## _t value; \
    if (reg->read_handler == 0) { \
        value = *reg->address; \
    } else { \
        reg->read_handler(APPLY); \
        value = *reg->address; \
        reg->read_handler(RESTORE); \
    } \
    return value; \
}
#define DEFINE_REG_READ(size) __DEFINE_REG_READ(size)

// ------------------------------------------------------------------------------------------------------------------------

/*
    Write to register (taking into account side effects)
*/

#define __DECLARE_REG_WRITE(size) void reg ## size ## _write(reg ## size ## _t *reg, uint ## size ## _t value);
#define DECLARE_REG_WRITE(size) __DECLARE_REG_WRITE(size)

#define __DEFINE_REG_WRITE(size) void reg ## size ## _write(reg ## size ## _t *reg, uint ## size ## _t value) { \
    if (reg->write_handler == 0) { \
        *reg->address = value; \
    } else { \
        reg->write_handler(APPLY); \
        *reg->address = value; \
        reg->write_handler(RESTORE); \
    } \
}
#define DEFINE_REG_WRITE(size) __DEFINE_REG_WRITE(size)

//////////////////////////////////    C O D E    G E N E R A T I O N    ///////////////////////////////////////////////////

#define GENERATOR(size) TYPEDEF_REG_T(size)     \
                        DECLARE_REG_READ(size)  \
                        DECLARE_REG_WRITE(size) 

GENERATE(GENERATOR)

#undef GENERATOR

////////////////////////////////////    ___ G E N E R I C S    ////////////////////////////////////////////////////////////

#define reg_read(reg) _Generic(reg, GENERIC_REGPTR_X(read))(reg)
#define reg_write(reg, value) _Generic(reg, GENERIC_REGPTR_X(write) )(reg, value)

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#endif