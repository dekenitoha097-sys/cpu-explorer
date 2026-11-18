#ifndef INSTRUCTIONS_H
#define INSTRUCTIONS_H

#include <stdint.h>
#include "../include/cpu.h"


void mov(CPU *cpu, uint16_t opcode);
void add(CPU *cpu, uint16_t opcode);
void sub(CPU *cpu, uint16_t opcode);
void mul(CPU *cpu, uint16_t opcode);
void div(CPU *cpu, uint16_t opcode);
void load_ir(CPU *cpu, uint16_t opcode);

#endif