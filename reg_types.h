#ifndef _REG_TYPES_H_
#define _REG_TYPES_H_  

///////////////////////////////////////////////////////////////////////////////////////////

#define __GENERATE(gen) \
    gen(8)  \
    gen(16) \
    gen(32) \
    gen(64) 
#define GENERATE(gen) __GENERATE(gen)    

///////////////////////////////////////////////////////////////////////////////////////////

#define REGPTR_X(size, func) reg ## size ## _t* : reg ## size ## _ ##func,

#define GENERIC_REGPTR_X(func) \
    REGPTR_X(8, func)  \
    REGPTR_X(16, func) \
    REGPTR_X(32, func) \
    REGPTR_X(64, func) \
    default : reg8_ ##func

#endif