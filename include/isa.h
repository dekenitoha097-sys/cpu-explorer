#ifndef ISA_H
#define ISA_H

enum ISA
{
    HALT    = 0x0000,
    MOV     = 0x1000,

    ADD     = 0x2000,
    SUB     = 0x3000,
    DIV     = 0x4000,
    MUL     = 0x5000,

    LOAD_IR = 0xA000,
};

#endif
