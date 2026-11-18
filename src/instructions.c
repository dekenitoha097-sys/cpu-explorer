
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
    }
    else
    {
        // MOV memoire, registre
        uint8_t dest = X - 0xC;
        cpu->ram[NN] = cpu->V[dest];
    }

    cpu->PC += 2;
}


void add(CPU *cpu, uint16_t opcode){
    uint8_t X  = (opcode & 0x0F00) >> 8;
    uint8_t NN = (opcode & 0x00FF);

    if (X < 0x4)
    {
        // ADD Vx, NN
        cpu->V[X] += NN;
    }else if ( X >= 0x4 && X < 0x8)
    {
        // ADD registre, registre
        uint8_t dest = X - 0x4;
        uint8_t src  = NN & 0x03;
    
        cpu->V[dest] += cpu->V[src];
    }
    else if (X >= 0x8 && X < 0xC)
    {
        // ADD registre, mémoire
        uint8_t dest = X - 0x8;

        cpu->V[dest] += cpu->ram[NN];
    }
    else
    {
        printf("Invalid ADD instruction\n");
        cpu->running = false;
        return;
    }
    cpu->PC += 2;
}

void sub(CPU *cpu, uint16_t opcode)
{
    uint8_t X  = (opcode & 0x0F00) >> 8;
    uint8_t NN = (opcode & 0x00FF);

    if (X < 0x4)
    {
        // SUB Vx, NN
        cpu->V[X] -= NN;
    }
    else if (X >= 0x4 && X < 0x8)
    {
        // SUB registre, registre
        uint8_t dest = X - 0x4;
        uint8_t src  = NN & 0x03;

        cpu->V[dest] -= cpu->V[src];
    }
    else if (X >= 0x8 && X < 0xC)
    {
        // SUB registre, mémoire
        uint8_t dest = X - 0x8;

        cpu->V[dest] -= cpu->ram[NN];
    }
    else
    {
        printf("Invalid SUB instruction\n");
        cpu->running = false;
        return;
    }

    cpu->PC += 2;
}

void mul(CPU *cpu, uint16_t opcode)
{
    uint8_t X  = (opcode & 0x0F00) >> 8;
    uint8_t NN = (opcode & 0x00FF);

    if (X < 0x4)
    {
        // MUL Vx, NN
        cpu->V[X] *= NN;
    }
    else if (X >= 0x4 && X < 0x8)
    {
        // MUL registre, registre
        uint8_t dest = X - 0x4;
        uint8_t src  = NN & 0x03;

        cpu->V[dest] *= cpu->V[src];
    }
    else if (X >= 0x8 && X < 0xC)
    {
        // MUL registre, mémoire
        uint8_t dest = X - 0x8;

        cpu->V[dest] *= cpu->ram[NN];
    }
    else
    {
        printf("Invalid MUL instruction\n");
        cpu->running = false;
        return;
    }

    cpu->PC += 2;
}

void div(CPU *cpu, uint16_t opcode)
{
    uint8_t X  = (opcode & 0x0F00) >> 8;
    uint8_t NN = (opcode & 0x00FF);

    if (X < 0x4)
    {
        // DIV Vx, NN

        if (NN == 0)
        {
            printf("Division by zero\n");
            cpu->running = false;
            return;
        }

        cpu->V[X] /= NN;
    }
    else if (X >= 0x4 && X < 0x8)
    {
        // DIV registre, registre

        uint8_t dest = X - 0x4;
        uint8_t src  = NN & 0x03;

        if (cpu->V[src] == 0)
        {
            printf("Division by zero\n");
            cpu->running = false;
            return;
        }

        cpu->V[dest] /= cpu->V[src];
    }
    else if (X >= 0x8 && X < 0xC)
    {
        // DIV registre, mémoire

        uint8_t dest = X - 0x8;

        if (cpu->ram[NN] == 0)
        {
            printf("Division by zero\n");
            cpu->running = false;
            return;
        }

        cpu->V[dest] /= cpu->ram[NN];
    }
    else
    {
        printf("Invalid DIV instruction\n");
        cpu->running = false;
        return;
    }

    cpu->PC += 2;
}

void load_ir(CPU *cpu, uint16_t opcode)
{
    cpu->IR = opcode & 0x0FFF;
    cpu->PC += 2;
}
