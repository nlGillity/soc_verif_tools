#include "reg.h"

#define GENERATOR(size) DEFINE_REG_READ(size)  \
                        DEFINE_REG_WRITE(size) 

GENERATE(GENERATOR)

#undef GENERATOR