#include "reg.h"

#define DEFINES(size) DEFINE_REG_READ(size)  \
                      DEFINE_REG_WRITE(size) 

GENERATOR(DEFINES)

#undef DEFINES