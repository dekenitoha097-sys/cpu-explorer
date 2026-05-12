
#include "../include/instructions.h"
#include <stdio.h>

void mov(CPU *cpu, uint16_t opcode)
{
    uint8_t X  = (opcode & 0x0F00) >> 8;
    uint8_t NN = (opcode & 0x00FF);

    if (X < 0x4)
    {
        // MOV Vx, NN
        cpu->V[X] = NN;
    }
    else if ( X >= 0x4 && X < 0x8)
    {
        // MOV registre, registre
        uint8_t dest = X - 0x4;
        uint8_t src  = NN & 0x03;
    
        cpu->V[dest] = cpu->V[src];
    }
    else if (X >= 0x8 && X < 0xC)
    {
        // MOV registre, mémoire
        uint8_t dest = X - 0x8;

        cpu->V[dest] = cpu->ram[NN];
    }else{
        printf("Mov instruction invalide \n");
    }

    cpu->PC += 2;
}


void add(CPU *cpu, uint16_t opcode){
    uint8_t X  = (opcode & 0x0F00) >> 8;
    uint8_t NN = (opcode & 0x00FF);

    if (X < 0x4)
    {
        // MOV Vx, NN
        cpu->V[X] += NN;
    }else if ( X >= 0x4 && X < 0x8)
    {
        // MOV registre, registre
        uint8_t dest = X - 0x4;
        uint8_t src  = NN & 0x03;
    
        cpu->V[dest] += cpu->V[src];
    }
    else if (X >= 0x8 && X < 0xC)
    {
        // MOV registre, mémoire
        uint8_t dest = X - 0x8;

        cpu->V[dest] += cpu->ram[NN];
    }else{
        printf("Mov instruction invalide \n");
    }
    cpu->PC += 2;
}