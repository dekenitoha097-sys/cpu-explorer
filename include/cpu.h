#ifndef CPU_H
#define CPU_H

#define MAX_RAM 4096
#define MAX_REGISTER 8

#include <stdint.h>

typedef struct 
{
    uint16_t PC;
    uint16_t SP;
    uint8_t IR;

    uint8_t V[MAX_REGISTER];

    uint8_t ram[MAX_RAM];
    uint8_t ZF; 
    uint8_t CF; 

} CPU;

void init_cpu(CPU *cpu);
void cycle(CPU *cpu);

#endif