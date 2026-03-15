#ifndef _REG_TYPES_H_
#define _REG_TYPES_H_  

///////////////////////////////////////////////////////////////////////////////////////////

/*
    Code generation for registers of a given size.
    To generate the code for the new register size MAKE CHANGES HERE.
*/

#define _GENERATOR(generate) \ 
    generate(8)  \
    generate(16) \
    generate(32) \
    generate(64) 
#define GENERATOR(generate) _GENERATOR(generate)

#define _GENERATOR_ARG(generate, arg) \ 
    generate( 8, arg) \
    generate(16, arg) \
    generate(32, arg) \
    generate(64, arg) 
#define GENERATOR_ARG(generate, arg) _GENERATOR_ARG(generate, arg)

////////////////////////////////   ___G E N E R I C S    //////////////////////////////////


#define X_REGPTR_FUNC(size, func) reg ## size ## _t* : reg ## size ## _ ##func,
#define X_REG_FUNC(size, func)    reg ## size ## _t  : reg ## size ## _ ##func,

#define X_GENERIC_REGPTR(func) GENERATOR_ARG(X_REGPTR_FUNC, func) \
                               default : reg8_t ## func

#define X_GENERIC_REG(func) GENERATOR_ARG(X_REGPTR_FUNC, func) \
                            default : reg8_t ## func

///////////////////////////////////////////////////////////////////////////////////////////

#endif