
#include "../include/instructions.h"
#include <stdio.h>

void mov(CPU *cpu, uint16_t opcode)
{
    uint8_t X  = (opcode & 0x0F00) >> 8;
    uint8_t NN = (opcode & 0x00FF);

    /*
        0-3   : MOV registre, immédiat
        4-7   : MOV registre, registre
        8-11  : MOV registre, mémoire
    */

    if (X < 0x4)
    {
        // MOV Vx, NN
        printf("Mov reg immediat \n");
        cpu->V[X] = NN;
    }
    else if ( X >= 0x4 && X < 0x8)
    {
        // MOV registre, registre
        printf("Mov reg reg \n");
        uint8_t dest = X - 0x4;
        uint8_t src  = NN & 0x03;
        printf("X : %d | Dest : %d | Src : %d \n",X ,dest, src);

        cpu->V[dest] = cpu->V[src];
    }
    else if (X >= 0x8 && X < 0xC)
    {
        // MOV registre, mémoire
        printf("Mov reg mem \n");
        uint8_t dest = X - 0x8;

        cpu->V[dest] = cpu->ram[NN];
    }else{
        printf("Mov instruction invalide \n");
    }

    cpu->PC += 2;
}