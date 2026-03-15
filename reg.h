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

#define _REG(size) struct reg##size { \
    side_effect_fn read_handler; \
    side_effect_fn write_handler; \
    test_board board; \
    volatile uint ## size ## _t *const address; \
    const uint ## size ## _t reset; \
    const uint ## size ## _t mask; \
    const reg_access_t access; \
}
#define REG(size) _REG(size)

#define _TYPEDEF_REG_T(size) typedef REG(size) reg ## size ## _t
#define TYPEDEF_REG_T(size)   _TYPEDEF_REG_T(size);

// Template example: reg_t(32) my_reg;

#define _reg_t(size) reg ## size ## _t
#define reg_t(size)   _reg_t(size)

// ------------------------------------------------------------------------------------------------------------------------

/*
    Read register value (taking into account side effects)
*/

#define _DECLARE_REG_READ(size) uint ## size ## _t reg ## size ## _read(const reg ## size ## _t *reg);
#define DECLARE_REG_READ(size) _DECLARE_REG_READ(size)

#define _DEFINE_REG_READ(size) uint ## size ## _t reg ## size ## _read(const reg ## size ## _t *reg) { \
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
#define DEFINE_REG_READ(size) _DEFINE_REG_READ(size)

// ------------------------------------------------------------------------------------------------------------------------

/*
    Write to register (taking into account side effects)
*/

#define _DECLARE_REG_WRITE(size) void reg ## size ## _write(reg ## size ## _t *reg, uint ## size ## _t value);
#define DECLARE_REG_WRITE(size) _DECLARE_REG_WRITE(size)

#define _DEFINE_REG_WRITE(size) void reg ## size ## _write(reg ## size ## _t *reg, uint ## size ## _t value) { \
    if (reg->write_handler == 0) { \
        *reg->address = value; \
    } else { \
        reg->write_handler(APPLY); \
        *reg->address = value; \
        reg->write_handler(RESTORE); \
    } \
}
#define DEFINE_REG_WRITE(size) _DEFINE_REG_WRITE(size)

//////////////////////////////////    C O D E    G E N E R A T I O N    ///////////////////////////////////////////////////

#define DECLARES(size) TYPEDEF_REG_T(size)     \
                       DECLARE_REG_READ(size)  \
                       DECLARE_REG_WRITE(size) 

GENERATOR(DECLARES)

#undef DECLARES

////////////////////////////////////    __ G E N E R I C S    ////////////////////////////////////////////////////////////

#define reg_read(reg) _Generic(reg, X_GENERIC_REGPTR(read))(reg)
#define reg_write(reg, value) _Generic(reg, X_GENERIC_REGPTR(write))(reg, value)

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#endif