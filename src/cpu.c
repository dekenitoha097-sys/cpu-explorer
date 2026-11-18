#include "../include/cpu.h"
#include <string.h>
#include <stdio.h>
#include "../include/isa.h"
#include "../include/instructions.h"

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

    if (opcode == HALT)
    {
        cpu->running = false;
        return;
    }

    switch (opcode & 0xF000)
    {
    case MOV:
        mov(cpu, opcode);
        break;
    
    case ADD:
        add(cpu, opcode);
        break;
    
    case SUB:
        sub(cpu, opcode);
        break;
    
    case MUL:
        mul(cpu, opcode);
        break;
    case DIV:
        div(cpu, opcode);
        break;

    case LOAD_IR:
        load_ir(cpu, opcode);
        break;

    default:
        printf("UNKNOWN OPCODE: 0x%04X\n", opcode);
        cpu->running = false;
        break;
    }
}
