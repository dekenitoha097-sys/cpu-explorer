#ifndef ISA_H
#define ISA_H

enum ISA
{
    HALT    = 0x0000,
    MOV     = 0x1000,
    MOV_REG = 0x2000,
    MOV_MEM = 0x3000,
    ADD     = 0x4000,
    ADD_REG = 0x5000,
    ADD_MEM = 0x6000,
    SUB     = 0x7000,

    LOAD_IR = 0xA000,
};

#endif

/*
git commit -m "ISA continue : ADD instruction" -m "add ADD instrucctions "
*/