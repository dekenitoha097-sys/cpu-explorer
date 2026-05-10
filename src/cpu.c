#include "../include/cpu.h"
#include <string.h>
#include <stdio.h>
#include "../include/isa.h"

void init_cpu(CPU *cpu)
{
    memset(cpu, 0, sizeof(CPU));
    cpu->PC = CODE_START;
    cpu->SP = STACK_START;
    
    cpu->running = true;
}

void cycle(CPU *cpu)
{
    uint16_t opcode = (cpu->ram[cpu->PC] << 8) | cpu->ram[cpu->PC + 1];

    switch ((opcode & 0xF000))
    {
    case MOV:
    {
        uint8_t X = (opcode & 0x0F00) >> 8;
        uint8_t NN = (opcode & 0x00FF);
        if (X >= MAX_REGISTER)
        {
            printf("ERROR: invalid register V%d\n", X);
            break;
        }
        cpu->V[X] = NN;
        cpu->PC += 2;
        break;
    }
    case MOV_REG:
    {
        uint8_t X = (opcode & 0x0F00) >> 8;
        uint8_t Y = (opcode & 0x00F0) >> 4;
        if (X >= MAX_REGISTER || Y >= MAX_REGISTER)
        {
            printf("ERROR: invalid register V%d or V%d\n", X, Y);
            break;
        }
        cpu->V[X] = cpu->V[Y];
        cpu->PC += 2;
        break;
    }

    case MOV_MEM:
    {
        uint8_t X = (opcode & 0x0F00) >> 8;
        if (X >= MAX_REGISTER)
            break;
        cpu->V[X] = cpu->ram[cpu->IR];
        cpu->PC += 2;
        break;
    }

    case ADD:
    {
        uint8_t X = (opcode & 0x0F00) >> 8;
        uint8_t NN = (opcode & 0x00FF);
        if (X >= MAX_REGISTER)
        {
            printf("ERROR: invalid register V%d\n", X);
            break;
        }
        cpu->V[X] += NN;
        cpu->PC += 2;
        break;
    }

    case ADD_REG:
    {
        uint8_t X = (opcode & 0x0F00) >> 8;
        uint8_t Y = (opcode & 0x00F0) >> 4;
        if (X >= MAX_REGISTER || Y >= MAX_REGISTER)
        {
            printf("ERROR: invalid register V%d or V%d\n", X, Y);
            break;
        }
        cpu->V[X] += cpu->V[Y];
        cpu->PC += 2;
        break;
    }

    case ADD_MEM:
    {
        uint8_t X = (opcode & 0x0F00) >> 8;
        if (X >= MAX_REGISTER)
            break;
        cpu->V[X] += cpu->ram[cpu->IR];
        cpu->PC += 2;
        break;
    }

    case LOAD_IR:
    {
        cpu->IR = (opcode & 0x0FFF);
        cpu->PC += 2;
        break;
    }

    case HALT:
    {
        printf("[HALT] CPU stopped at PC=0x%04X\n", cpu->PC);
        cpu->running = false;
        break;
    }
    default:
        printf("UNKNOWN opcode: 0x%04X at PC=0x%04X\n", opcode, cpu->PC);
        cpu->running = false;
        break;
    }
}


