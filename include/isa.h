#ifndef ISA_H
#define ISA_H

enum ISA
{
    MOV     = 0x1000,
    MOV_REG = 0x2000,
    MOV_MEM = 0x3000,
    ADD     = 0x4000,
    SUB     = 0x5000,
    LOAD_IR = 0xA000,

    HALT    = 0x0000
};

#endif